"use strict";
// Pages serves docs/ only. Keep repository links relative for an offline checkout.
const published=location.hostname==="sun-yuliang.github.io";
const repoFile=path=>published ? "https://github.com/sun-yuliang/soccer-bot/blob/main/"+path : "../"+path;
if(published) document.querySelectorAll('a[href^="../"]').forEach(a=>{
  a.href=repoFile(a.getAttribute("href").slice(3));
});
const en=document.documentElement.lang==="en";
const notes=JSON.parse(document.getElementById("examples").textContent);
const clips=matches.map((match,i)=>({
  ...match, ...notes[i],
  seat:match.side==="A" ? (en?"First kickoff":"先手") : (en?"Defending first":"后手")
}));
const el=id=>document.getElementById(id);
const stages=en ? {
  0:"Waiting for the shot",1:"Kickoff",2:"Pass or self-pass",3:"Shot",5:"Intercepting",
  7:"Contested kick",8:"Following the route",9:"Coordinated defense",11:"Keeping possession",
  13:"Chasing",23:"Blocking a wall trap",25:"Adjusting the run",29:"Moving before kicking",46:"Wall interception"
} : {0:"等候射门结算",1:"开球路线",2:"常规传球或自传",3:"射门",5:"拦截球路",7:"同时争球",8:"沿原路线接应",9:"两人协同防守",11:"控球传递",13:"追抢",23:"封堵墙边夹球",25:"修正接应",29:"先移动调整角度",46:"靠近墙边拦截"};
const palette=["#74c7ff","#74c7ff","#ff967e","#ff967e"];
let active=0, index=0, timer=null;
const node=(name,attrs,text)=>{
  const n=document.createElementNS("http://www.w3.org/2000/svg",name);
  for(const [key,value] of Object.entries(attrs)) n.setAttribute(key,value);
  if(text!==undefined)n.textContent=text;
  return n;
};
const button=(label,action)=>{
  const b=document.createElement("button");
  b.textContent=label;b.addEventListener("click",action);return b;
};
function stop(){
  clearInterval(timer);timer=null;
  el("play").textContent=index===clips[active].frames.length-1?(en?"Replay":"重播"):(en?"Play":"播放");
}
function rememberSection(hash){
  if(location.hash!==hash)history.replaceState(null,"",hash);
}
function jump(t){
  stop();
  const c=clips[active];index=Math.min(c.end,Math.max(t,c.start))-c.start;
  render();stop();
}
function seekTo(t){
  jump(t);
  rememberSection("#film-"+active+"-"+(clips[active].start+index));
}
function selectCase(n){
  stop();active=n;index=0;
  const c=clips[n];
  Array.from(el("cases").children).forEach((b,i)=>b.setAttribute("aria-pressed",String(i===n)));
  el("caseMeta").textContent=(en?"RANKED  /  0":"正式排位　/　0")+(n+1)+"　·　"+c.seat;
  el("playTitle").textContent=c.title;el("intro").textContent=c.intro;
  el("opp").textContent=c.opp;
  el("beats").replaceChildren(...c.beats.map(([t,title])=>{
    const b=button(t,()=>seekTo(t));b.title=title;b.setAttribute("aria-label",en?"Step "+t+", "+title:"第 "+t+" 步，"+title);return b;
  }));
  el("record").replaceChildren(document.createTextNode(c.mid+" · "+(en?"Steps ":"")+c.start+"–"+c.end+(en?"":" 步")),document.createElement("br"));
  const match=document.createElement("a");
  match.href=repoFile("replays/"+c.mid+".txt");
  match.textContent=en?"Full replay ↗":"整场回放 ↗";
  el("record").append(match,document.createTextNode("　"));
  c.links.forEach(([file,name],idx)=>{
    const link=document.createElement("a");
    link.href=repoFile("src/"+file+".inc");
    link.textContent=name+" ↗";
    el("record").append(idx?"　":"",link);
  });
  el("lo").textContent=el("scrub").min=c.start;el("hi").textContent=el("scrub").max=c.end;
  render();stop();
}
function draw(c,f,i){
  const dots=el("dots"), paths=el("paths"), goal=el("goal");
  paths.replaceChildren();dots.replaceChildren();goal.replaceChildren();
  const trail=(list,j,color,width,dash,alpha)=>{
    if(list.length<2)return;
    paths.append(node("polyline",{points:list.map(r=>r[j]+","+r[j+1]).join(" "),stroke:color,
      "stroke-width":width,"stroke-dasharray":dash,opacity:alpha}));
  };
  const recent=c.frames.slice(Math.max(0,i-10),i+1);
  trail(recent,0,"#ffdf86",55,"none",.85);
  for(let k=0;k<4;k++)trail(recent,2+3*k,palette[k],39,"none",.46);
  if(el("trail").checked && i<c.frames.length-1){
    let j=i+1;
    while(j<c.frames.length-1 && c.frames[j].length===15)j++;
    const future=c.frames.slice(i,j+1);
    trail(future,0,"#ffdf86",54,"110 115",.85);
    const end=future.at(-1);
    paths.append(node("circle",{cx:end[0],cy:end[1],r:110,stroke:"#ffdf86","stroke-width":36}));
  }
  const distance=[];
  for(let k=0;k<4;k++){
    const j=2+3*k, x=f[j],y=f[j+1],cd=f[j+2];
    const d=Math.hypot(x-f[0],y-f[1]),free=d<=500 && !cd;
    const span=document.createElement("span");span.textContent=(k<2?(en?"Blue ":"蓝 "):(en?"Red ":"红 "))+k%2+" · "+Math.round(d);
    span.className=(k<2?"blue":"red")+(free?" eligible":"");
    span.title=en?(cd?"Cooldown · "+cd+" remaining":free?"Can kick":"Out of range"):cd?"还需冷却 "+cd+" 步":free?"可以踢球":"距离太远";
    distance.push(span);
    if(free)dots.append(node("circle",{cx:x,cy:y,r:374,stroke:"#afffec","stroke-width":43,fill:"none"}));
    dots.append(node("circle",{cx:x,cy:y,r:300,fill:palette[k],stroke:"#09232b","stroke-width":30}));
    dots.append(node("text",{x,y:y+132,"text-anchor":"middle","font-size":380,"font-weight":800,fill:"#09232b"},k%2));
  }
  el("dist").replaceChildren(...distance);
  dots.append(node("circle",{cx:f[0],cy:f[1],r:156,fill:"#ffdf86",stroke:"#3c3012","stroke-width":42}));
  dots.append(node("circle",{cx:f[0]-39,cy:f[1]-48,r:48,fill:"#fff9ce"}));
  if(i===c.frames.length-1){
    const ours=c.after[0]>c.before[0];
    goal.append(node("rect",{x:ours?12000:-340,y:3000,width:340,height:2000,fill:"#ffdf86",opacity:.78}));
    goal.append(node("rect",{x:4330,y:440,width:3340,height:720,rx:220,fill:"#071421",opacity:.93}));
    goal.append(node("text",{x:6000,y:952,"text-anchor":"middle","font-size":en?360:405,"font-weight":700,fill:ours?"#91eed1":"#ff967e"},en?(ours?"We score!":"They score!"):ours?"本步我方进球":"本步对方进球"));
  }
}
function render(){
  const c=clips[active], f=c.frames[index], t=c.start+index;
  el("scrub").value=t;
  el("step").textContent=en?"Step "+t:"第 "+t+" 步";
  el("score").textContent=(t===c.end?c.after:c.before).join(" ∶ ");
  const b=c.beats.findLastIndex(([step])=>step<=t),beat=c.beats[b];
  el("beatTitle").textContent=beat[0]+"　"+beat[1];
  el("beatInfo").textContent=beat[2];
  Array.from(el("beats").children).forEach((item,i)=>item.setAttribute("aria-current",String(b===i)));
  el("prev").disabled=index===0;el("next").disabled=t===c.end;
  el("kick").textContent=en ?
    (t===c.end?"Goal! The score has been updated.":f.length>15?
      f.slice(15).map(([j,x,y])=>(j<2?"Our":"Their")+" player "+j%2+" kicks ("+x+", "+y+")").join(" · "):"No kick this step")
    :t===c.end?"本步结算进球，比分已更新":f.length>15?
    f.slice(15).map(([j,x,y])=>(j<2?"我方":"对方")+" "+j%2+" 号出脚 ("+x+", "+y+")").join(" · "):"本步无人出脚";
  el("trace").textContent=en ?
    (f[14]===-1?"The local decision differs. The replay follows the recorded play.":"Local decision · "+stages[f[14]]+" · Commands match")
    :f[14]===-1?"重算指令不同，以实战为准":"本地重算 · "+stages[f[14]]+" · 指令相同";
  el("trace").className=f[14]===-1?"red":"teal";
  draw(c,f,index);
}
function toggle(){
  if(timer!==null){stop();return}
  if(index===clips[active].frames.length-1){index=0;render()}
  rememberSection("#film-"+active);
  el("play").textContent=en?"Pause":"暂停";
  timer=setInterval(()=>{
    index++;render();
    if(index>=clips[active].frames.length-1)stop();
  },1000/Number(el("speed").value));
}
function route(){
  const m=location.hash.match(/^#film-([0-5])(?:-([0-9]+))?$/);
  if(m){selectCase(Number(m[1]));if(m[2])jump(Number(m[2]));el("cases").scrollIntoView()}
}
clips.forEach((item,n)=>{
  const b=button(item.label,()=>{selectCase(n);rememberSection("#film-"+n);el("cases").scrollIntoView({block:"start"})});
  const number=document.createElement("small");number.textContent="0"+(n+1);b.prepend(number);el("cases").append(b);
});
el("play").onclick=toggle;
el("prev").onclick=()=>seekTo(clips[active].start+index-1);
el("next").onclick=()=>seekTo(clips[active].start+index+1);
el("scrub").oninput=()=>seekTo(Number(el("scrub").value));
el("speed").onchange=()=>{if(timer!==null){stop();toggle()}};
el("trail").onchange=render;
document.addEventListener("keydown",ev=>{
  if(ev.ctrlKey||ev.altKey||ev.metaKey||ev.target.closest("input,select"))return;
  const r=el("pitch").getBoundingClientRect();
  if(r.bottom<0||r.top>innerHeight)return;
  if(ev.key==="ArrowLeft"||ev.key==="ArrowRight"){
    ev.preventDefault();seekTo(clips[active].start+index+(ev.key==="ArrowRight"?1:-1));
  }else if(ev.key===" "&&!ev.target.closest("button,a,summary")){ev.preventDefault();toggle()}
});
document.addEventListener("visibilitychange",()=>{if(document.hidden)stop()});
window.addEventListener("hashchange",route);
document.querySelectorAll('a[href^="#film-"]').forEach(a=>{
  a.addEventListener("click",ev=>{if(a.hash===location.hash){ev.preventDefault();route()}});
});
selectCase(0);route();
const params=new URLSearchParams(location.search);
let diff=["-1","0","1"].includes(params.get("diff"))?Number(params.get("diff")):-1;
if(params.has("left"))el("remaining").value=params.get("left");
function clock(){
  const n=Number(el("remaining").value),sprint=n>=15&&n<=31&&diff<=0;
  el("seconds").textContent=n;
  el("timeTitle").textContent=en ?
    (diff>0?(n<=42?"Keep the ball safe":"How many attacks can they fit in?"):sprint?"Consider a short kickoff":n<15?"Find a shot in time":"Allow time for the next pass")
    :diff>0?(n<=42?"领先时先看丢球风险":"留意对方还有几次进攻"):sprint?"考虑短开球":n<15?"尽快找到能赶上的射门":"留出下一次接应";
  const options=en ? [
    sprint?"The short kickoff network can compare 20 routines.":diff>0?"A lead rules out the 20 short kickoff routines.":"This restart falls outside the 15–31 step window for short kickoffs.",
    n>=13&&n<=21?"Fast kickoffs are also eligible. An earlier branch may choose a move or disable them.":n>26?"A regular banked kickoff has enough time. The current tactic determines whether to try it.":"The standard banked kickoff needs more time.",
    diff<=0&&n>=38&&n<=590?
      "At the first reception, decisionNet can change the plan. "+(n>=86&&n<=478?"If it stays unchanged, tempoNet can reconsider.":"This falls outside the default tempoNet window."):
      "Neither first-reception network is eligible on this restart.",
    n<=40?"The late-game network can help score passes during a deeper search.":"The late-game passing network becomes eligible with 40 steps left."
  ] : [
    sprint?"短开球网络可以比较 20 套方案。":diff>0?"领先时跳过这组 20 套短开球方案。":"时间不在 15 至 31 步之间，跳过这组短开球方案。",
    n>=13&&n<=21?"默认快开时间窗也已打开。前面的方案可能先返回动作或关闭快开。":n>26?"常规反弹开球有时间完成，是否采用还要看当前打法。":"常规反弹开球的默认时间条件尚未满足。",
    diff<=0&&n>=38&&n<=590?
      "首次接应有机会用 decisionNet 换计划。"+(n>=86&&n<=478?"若还没切换，也可尝试 tempoNet。":"此时不在 tempoNet 的默认窗口。"):
      "这次开球不会触发两套首次接应节奏网络。",
    n<=40?"若进入普通传球的深入比较，终场估值网络可以参与打分。":"现在还早。剩 40 步时，终场传球估值才有机会介入。"
  ];
  el("gates").replaceChildren(...options.map(text=>{const li=document.createElement("li");li.textContent=text;return li}));
  document.querySelectorAll("[data-diff]").forEach(b=>b.setAttribute("aria-pressed",String(Number(b.dataset.diff)===diff)));
}
document.querySelectorAll("[data-diff]").forEach(b=>b.onclick=()=>{diff=Number(b.dataset.diff);adjustClock()});
document.querySelectorAll("[data-left]").forEach(b=>b.onclick=()=>{el("remaining").value=b.dataset.left;adjustClock()});
function adjustClock(){
  rememberSection("#clock");
  clock();
}
el("remaining").oninput=adjustClock;
clock();

// Carry the current play or clock experiment across languages, including on file URLs.
const language=el("language");
const alternate=language.href;
function syncLanguageLink(){
  const url=new URL(alternate);
  url.search="";
  // Use the navigation target even if focusing the sticky header scrolls the page.
  const anchor=location.hash.slice(1);
  const section=anchor ? anchor.split("-")[0] :
    Array.from(document.querySelectorAll("main section")).find(item=>{
      const box=item.getBoundingClientRect();
      return box.top<=innerHeight/2 && box.bottom>innerHeight/2;
    })?.id;
  if(section==="clock"){
    url.hash="clock";
    url.searchParams.set("diff",diff);
    url.searchParams.set("left",el("remaining").value);
  }else if(!section || section==="film"){
    url.hash=active || index || anchor.startsWith("film-") ?
      "film-"+active+"-"+(clips[active].start+index) : "";
  }else if(el(section)?.tagName==="SECTION"){
    url.hash=section;
  }
  language.href=url.href;
}
language.addEventListener("click",syncLanguageLink);
language.addEventListener("focus",syncLanguageLink);
language.addEventListener("pointerenter",syncLanguageLink);
