"""Recreate the exact C++ network definitions from the ten training checkpoints."""

from collections import Counter
from hashlib import sha256
import heapq
from pathlib import Path

import numpy as np


def quantize(path: Path) -> tuple[bytes, list[str]]:
    """Store each layer as scales, biases and row-major signed bytes."""
    raw = bytearray()
    layers = []
    with np.load(path, allow_pickle=False) as net:
        for key in net.files:
            if not key.endswith("weight"):
                continue
            weight = net[key].astype("<f4")
            bias = net[key.removesuffix("weight") + "bias"].astype("<f4")
            outputs, inputs = weight.shape
            layers.append(f"{inputs},{outputs}")
            scale = np.maximum(1e-8, np.abs(weight).max(axis=1)) / 127
            quantized = np.rint(weight / scale[:, None]).astype(np.int8)
            raw.extend(scale.astype("<f4").tobytes())
            raw.extend(bias.tobytes())
            raw.extend(quantized.tobytes())
    return bytes(raw), layers


def encode(data: bytes) -> str:
    """Canonical Huffman codes, in the exact tie order expected by the release."""
    counts = Counter(data)
    heap = [(max(1, counts[value]), [value]) for value in range(256)]
    heapq.heapify(heap)
    lengths = [0] * 256
    while len(heap) > 1:
        a, left = heapq.heappop(heap)
        b, right = heapq.heappop(heap)
        values = left + right
        for value in values:
            lengths[value] += 1
        heapq.heappush(heap, (a + b, values))
    if max(lengths) > 30:
        raise ValueError("Huffman codes exceed the decoder limit")
    word = previous = 0
    codes = {}
    for size, value in sorted((n, v) for v, n in enumerate(lengths)):
        word <<= size - previous
        codes[value] = format(word, f"0{size}b")
        word += 1
        previous = size
    bits = "".join(f"{n:05b}" for n in lengths) + "".join(codes[x] for x in data)
    # Preserve the original 15-bit block padding before grouping 19 bits per scalar.
    bits += "0" * (-len(bits) % 15)
    bits += "0" * (-len(bits) % 19)
    chars = []
    for start in range(0, len(bits), 19):
        plane, offset = divmod(int(bits[start:start + 19], 2), 65534)
        chars.append(chr(0x40000 + (plane << 16) + offset))
    return "\n".join('U"' + "".join(chars[i:i + 480]) + '"' for i in range(0, len(chars), 480))


def module(root: Path, name: str, spec: dict, *, check: bool) -> str:
    path = root / spec["file"]
    if check and sha256(path.read_bytes()).hexdigest() != spec["sha256"]:
        raise ValueError(f"Checkpoint mismatch: {name}")
    raw, layers = quantize(path)
    if layers != spec["layers"]:
        raise ValueError(f"Layer shape mismatch: {name}")
    declarations, loaders, operations = [], [], []
    source = "x"
    for i, dims in enumerate(layers):
        declarations.append(f"    Linear<{dims}> l{i};")
        loaders.append(f"        l{i}.read(b);")
        last = i == len(layers) - 1
        target = "y" if last else f"z{i}"
        if not last:
            operations.append(f"        float {target}[{dims.split(',')[1]}];")
        activation = "false" if last else "true"
        operations.append(f"        l{i}.apply({source},{target},{activation});")
        source = target
    lines = [
        "namespace tl {", f"struct {name}Model {{", *declarations,
        f"    {name}Model(){{", "        Unpack b(", f"{encode(raw)}, {len(raw)});",
        *loaders, "    }", "    void run(const float*x,float*y)const{",
        *operations, "    }", "};", f"const {name}Model {name};", "}",
    ]
    result = "\n".join(lines)
    if check and sha256(result.encode()).hexdigest() != spec["packed_sha256"]:
        raise ValueError(f"Packed network mismatch: {name}")
    return result
