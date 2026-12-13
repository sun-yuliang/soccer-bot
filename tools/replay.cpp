// Feed recorded actions to the original referee. Optional traces only observe the
// archived game, so a disagreement never changes the input for the next step.
#include "soccer.hpp"
#include <bits/stdc++.h>
#ifdef TRACE_POLICY
#define LOCAL_MATCH
#include "../player.cpp"
#endif

using namespace std;
using namespace soccer;

long long integer(const char *&cursor) {
    while (*cursor == ' ' || *cursor == '|')
        ++cursor;
    long long value = 0;
    const bool negative = *cursor == '-';
    if (negative)
        ++cursor;
    if (!isdigit(static_cast<unsigned char>(*cursor)))
        throw runtime_error("Expected an integer");
    while (isdigit(static_cast<unsigned char>(*cursor)))
        value = value * 10 + *cursor++ - '0';
    return negative ? -value : value;
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    uint64_t seed = 0;
    unique_ptr<Game> game;
    int states = 0, first = 0;
#ifdef TRACE_POLICY
    if (argc != 2)
        return 2;
    int side = stoi(argv[1]);
    if (side != 0 && side != 1)
        return 2;
    tl::Team observer;
    cout << "step,tag,match,receiver,flight,margin,body,recipe,ax0,ay0,kx0,ky0,msg0,ax1,ay1,kx1,ky1,msg1\n";
#endif
    while (getline(cin, line)) {
        if (line.rfind("SEED ", 0) == 0)
            seed = stoull(line.substr(5));
        if (line.rfind("FIRST_KICK ", 0) == 0) {
            if (game)
                throw runtime_error("Missing END");
            first = stoi(line.substr(11));
            game = make_unique<Game>(Config(), seed, first, false);
            states = 0;
        }
        if (!game || line.empty())
            continue;
        auto &g = *game;
        if (line.rfind("S ", 0) == 0) {
            const char *p = line.c_str() + 2;
            auto check = [&](long long n) {
                if (integer(p) != n)
                    throw runtime_error("State mismatch at seed " + to_string(seed) + " step " +
                                        to_string(g.t));
            };
            if (states++ != g.t)
                throw runtime_error("Missing or repeated state");
            check(g.t);
            check(g.score[0]);
            check(g.score[1]);
            check(g.bx);
            check(g.by);
            check(g.bvx);
            check(g.bvy);
            for (int j = 0; j < 4; ++j) {
                check(g.px[j]);
                check(g.py[j]);
                check(g.pvx[j]);
                check(g.pvy[j]);
                check(g.cd[j]);
            }
        } else if (isdigit(static_cast<unsigned char>(line[0])) && line.find('|') != string::npos) {
            const char *p = line.c_str();
            if (integer(p) != g.t || states != g.t + 1)
                throw runtime_error("Unexpected action");
            Action actions[4]{};
            for (auto &a : actions) {
                a.ax = integer(p);
                a.ay = integer(p);
                a.kx = integer(p);
                a.ky = integer(p);
                a.msg = integer(p);
            }
#ifdef TRACE_POLICY
            auto decision = observer.act(g.observe(side * 2));
            bool same = true;
            for (int i = 0; i < 2; ++i) {
                auto a = tl::output(decision.u[i]);
                auto b = actions[side * 2 + i];
                same &= tie(a.ax, a.ay, a.kx, a.ky, a.msg) == tie(b.ax, b.ay, b.kx, b.ky, b.msg);
            }
            cout << g.t << ',' << observer.tag << ',' << same << ',';
            if (observer.launch == g.t)
                cout << observer.route.target << ',' << observer.route.n << ',' << observer.route.sure
                     << ',' << observer.route.body;
            else
                cout << ",,,";
            cout << ',' << observer.recipe;
            for (const auto &command : decision.u) {
                const auto a = tl::output(command);
                cout << ',' << a.ax << ',' << a.ay << ',' << a.kx << ',' << a.ky << ',' << a.msg;
            }
            cout << '\n';
#endif
            g.step(actions);
        } else if (line.rfind("END ", 0) == 0) {
            int a, b;
            string digest;
            istringstream summary(line.substr(4));
            if (!(summary >> a >> b >> digest) || digest != g.digest() || a != g.score[0] ||
                b != g.score[1] || g.t != 1200 || states != 1201)
                throw runtime_error("Terminal mismatch");
#ifndef TRACE_POLICY
            cout << seed << " " << first << " " << a << " " << b << " " << digest << "\n";
#endif
            game.reset();
        }
    }
    return game ? 1 : 0;
}
