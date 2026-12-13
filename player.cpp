#define SCALAR19
#define PREFIX_BYTES
#define EXTRA_ARGS ARG(trapCost) ARG(trapWidth) ARG(trapSpeed) ARG(trapViews) ARG(trapRoom) ARG(trapHits) ARG(cornerGuard) ARG(cornerStart) ARG(cornerStop) ARG(cornerX) ARG(cornerAngle) ARG(cornerAge) ARG(cornerWait) ARG(readAhead) ARG(readDisc) ARG(readMove) ARG(readBefore) ARG(shadeSpare) ARG(shadeAlways) ARG(shadeStyle) ARG(shadeEnd) ARG(shadeX) ARG(shadeBank) ARG(shadePad) ARG(shadeHigh) ARG(shadePrior) ARG(shadeGate) ARG(enterAt) ARG(enterSpan) ARG(enterMode) ARG(enterGate) ARG(earlyFinish) ARG(farSafe) ARG(deepSafe) ARG(finishTime) ARG(finishSpan) ARG(wideOpen) ARG(blockPass) ARG(exitValue) ARG(holdMarginTime) ARG(preferSafe) ARG(preferBody) ARG(softExit) ARG(pickTempo) ARG(pickPad) ARG(pickMin) ARG(pickMax) ARG(pickEven) ARG(pickMode) ARG(pickFilter) ARG(clearClock) ARG(recoverRisk) ARG(recoverTry) ARG(escapeFloor) ARG(assist) ARG(recoverGap) ARG(recoverBody) ARG(recoverFloor) ARG(sideProof)
#define RECEPTION_CHECK
#define USE_TRACKER
#define TIME_DEFENSE
#define USE_PRESS
#define USE_WALL
#define TIMING_EXT
#define USE_HUNT
#define PRESS_PAIR
#define SEAM
#define EXACT_FOOT
#define MATCH_OPT
#define DOOR
#define ENDGAME
#define OPEN_PIN
#define ESCORT
#define CHANNEL
#define HEIGHT
#define RESERVE
#define FINAL_CLOCK
#define TWO_ZONES
#define EARLY_ESCAPE
#define POST_CUT
#define LINK_ZONE
#define GOAL_LINE
#define BOARD_SHOT
#define RELAY_SCORE
#define RECOVERY
#define SHOT_COVER
#define ACTIVE_REST
#define GATE_SWITCH
#define LATE_HARD
#define PACE_ADAPT
#define ORBIT_PASS
#define CONTINUE_PLAY
#define USE_VALUE
#define CLUTCH_MODEL
#define MATCH_RELEASE
#define QUICK_KICK
#define RAPID_MODEL
#include <bits/stdc++.h>
#include "soccer.hpp"
using namespace std;
namespace tl {
constexpr int W=12000,H=8000,C=4000, BIG=1000000;
using ll=long long;
int sq(int x){return x*x;}
int ir(double x){return (int)nearbyint(x);}
int clip(int x,int lo,int hi){return max(lo,min(x,hi));}
int sign(int a){return (a>0)-(a<0);}
struct Deadline {
static inline thread_local long long start=0;
static long long clockNs(){
#ifdef _WIN32
return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();
#else
timespec z{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&z);
return z.tv_sec*1000000000LL+z.tv_nsec;
#endif
}
static void begin(){
#if !defined(LOCAL_MATCH) || defined(WATCH_CLOCK)
start=clockNs();
#endif
}
static bool late(int microseconds){
#if !defined(LOCAL_MATCH) || defined(WATCH_CLOCK)
return clockNs()-start>1000LL*microseconds;
#else
return false;
#endif
}
};
struct V {
int x=0,y=0;
V operator+(V q)const{return {x+q.x,y+q.y};}
V operator-(V q)const{return {x-q.x,y-q.y};}
V operator-()const{return {-x,-y};}
V operator*(int k)const{return {x*k,y*k};}
V operator/(int k)const{return {x/k,y/k};}
V scale(double k)const{return {ir(x*k),ir(y*k)};}
V scale(int k,int d)const{return {x*k/d,y*k/d};}
bool operator==(V q)const{return x==q.x&&y==q.y;}
bool operator!=(V q)const{return !(*this==q);}
int dot(V q)const{return x*q.x+y*q.y;}
int size()const{return dot(*this);}
double len()const{return sqrt((double)size());}
V unit(double n=40)const{return size()?scale(n/len()):V{};}
V cap(int m)const{int d=size();return d>m*m?scale(m,int(sqrt(double(d)))):*this;}
V flip()const{return {W-x,y};}
};
int dist(V a,V b){return (int)(a-b).len();}
bool mouth(int y){return y>=3000 && y<=5000;}
struct Body {V p,v;int cd=0;};
struct Cmd {V a,k;};
struct Duo {Cmd u[2];};
struct Field {
Body p[4],b;
bool ready(int i)const{return p[i].cd==0 && (p[i].p-b.p).size()<=250000;}
Field mirror()const{
Field r=*this;
for(int i=0;i<4;++i){r.p[i]=p[i^2]; r.p[i].p.x=W-r.p[i].p.x;r.p[i].v.x*=-1;}
r.b.p.x=W-b.p.x;r.b.v.x*=-1;return r;
}
static Field read(const soccer::Obs&o){
Field r;
for(int i=0;i<4;i++){
auto &q=o.pl[i<2?o.idx^i:i];r.p[i]={{int(q.x),int(q.y)},{int(q.vx),int(q.vy)},int(q.cd)};
}
r.b={{int(o.bx),int(o.by)},{int(o.bvx),int(o.bvy)}};return r;
}
};
template<bool ball> inline void bounds(Body &u){
constexpr int r=ball?150:300;
auto &p=u.p;auto &v=u.v;
if(!ball||!mouth(p.y)){
if(p.x<r){p.x=r;if(v.x<0)v.x-=ball?9*v.x/5:v.x;}
if(p.x>W-r){p.x=W-r;if(v.x>0)v.x-=ball?9*v.x/5:v.x;}
}
if(p.y<r){p.y=r;if(v.y<0)v.y-=ball?9*v.y/5:v.y;}
if(p.y>H-r){p.y=H-r;if(v.y>0)v.y-=ball?9*v.y/5:v.y;}
int pen=(ball?1212:1424)-min(p.x,W-p.x)-min(p.y,H-p.y);
if(pen>0){
V n{p.x<6000?1:-1,p.y<4000?1:-1};
p=p+n*((pen+1)/2);int vn=v.dot(n);if(vn<0)v=v-n*(ball?9*vn/10:vn/2);
}
}
inline void travel(Body &u,V a){
u.v=u.v+a;u.p=u.p+u.v;
bounds<false>(u);u.v=u.v.scale(9,10);if(u.cd)--u.cd;
}
inline bool bump(const Body &a,const Body &b,Body &outa,Body &outb,bool same){
V d=b.p-a.p;int d2=d.size();if(d2>=360000)return false;
int len=(int)sqrt(double(d2)),pen=601-len;
if(!d2){d=a.v-b.v;if(!d.size())d=same?V{0,1}:V{1,0};d2=d.size();len=(int)sqrt(double(d2));}
V delta=d.scale(pen,2*len);
outa.p=outa.p-delta;outb.p=outb.p+delta;
int dot=(b.v-a.v).dot(d);
if(dot<0){
auto comp=[&](int w){return int(3LL*dot*w/(4*d2));};
V dv{comp(d.x),comp(d.y)};outa.v=outa.v+dv;outb.v=outb.v-dv;
}
return true;
}
inline bool touch(const Body &b,const Body &p,Body &out){
V d=b.p-p.p;int s=d.size();if(s>=202500)return false;
if(!s)d={0,1},s=1;
int n=(int)sqrt(double(s));
out.p=out.p+d.scale(451-n,n);
int dot=(b.v-p.v).dot(d);
if(dot<0){
auto comp=[&](int w){return int(3LL*dot*w/(2*s));};
out.v=out.v-V{comp(d.x),comp(d.y)};
}
return true;
}
inline int finish(Body &b){
int goal=mouth(b.p.y)?(b.p.x>W)-(b.p.x<0):0;
if(!goal)bounds<true>(b);
b.v=b.v.scale(97,100);return goal;
}
inline int step(Field &f,const Cmd *c){
V kick;bool hit=false;Body raw[4];
for(int i=0;i<4;i++){
auto &p=f.p[i];
if(c[i].k!=V{}&&f.ready(i)){kick=kick+c[i].k.cap(800);p.cd=6;hit=true;}
p.v=p.v+c[i].a.cap(40);p.p=p.p+p.v;raw[i]=p;
}
for(int i=0;i<3;i++)for(int j=i+1;j<4;j++)bump(raw[i],raw[j],f.p[i],f.p[j],i/2==j/2);
Body &b=f.b;
if(hit)b.v=kick.cap(800);
b.p=b.p+b.v;Body before=b;
for(auto &p:f.p){
bounds<false>(p);touch(before,p,b);p.v=p.v.scale(9,10);if(p.cd)--p.cd;
}
return finish(b);
}
constexpr int M=36;
struct Tables {
double inertia[M+1],thrust[M+1],friction[M+1];
int advance[M+1][801],radius[M+1];
V dirs[48];
Tables(){
inertia[0]=thrust[0]=friction[0]=radius[0]=0;
for(int k=0;k<=800;k++){
int v=k,dx=0;
for(int t=1;t<=M;t++){dx+=v;advance[t][k]=dx;v=v*97/100;}
}
for(int t=1;t<=M;t++){
inertia[t]=1+.9*inertia[t-1];thrust[t]=inertia[t]+thrust[t-1];
friction[t]=1+.97*friction[t-1];radius[t]=ir(thrust[t]*40.5);
}
for(int i=0;i<48;i++){
double r=2*acos(-1.0)*i/48;V a{ir(40*cos(r)),ir(40*sin(r))};
double best=-1000;
for(int x=a.x-2;x<=a.x+2;x++)for(int y=a.y-2;y<=a.y+2;y++)
if(x*x+y*y<1681 && x*cos(r)+y*sin(r)>best){best=x*cos(r)+y*sin(r);dirs[i]={x,y};}
}
}
int inverse(int t,int z)const{
int d=abs(z),v=min(800,int(d/friction[t]+t*.23+.5));
while(v>0&&advance[t][v-1]+advance[t][v]>2*d)--v;
while(v<800&&advance[t][v]+advance[t][v+1]<2*d)++v;
return z>=0?v:-v;
}
V pass(int t,V delta)const{return {inverse(t,delta.x),inverse(t,delta.y)};}
} const tab;
V accel(V d){return d.unit(40.27).cap(40);}
V aim(const Body &p,V dst,int t){
return ((dst-p.p)-p.v.scale(tab.inertia[t])).scale(1/tab.thrust[t]).cap(40);
}
V arrive(const Body &p,V dst,double factor=1){
V d=dst-p.p;double n=d.len();
V target=d.unit(min(352.,min(n*.48,sqrt(48*n)+.054*n))*factor);
return (target-p.v).cap(40);
}
V drift(const Body &p,int t){return p.p+p.v.scale(tab.inertia[t]);}
V project(V q){return {clip(q.x,300,W-300),clip(q.y,300,H-300)};}
}
namespace tl {
struct LineBounds {
int dy[452]{};
LineBounds(){
for(int dx=300;dx<450;dx++)
for(int y=0;y*y+dx*dx<450*450;y++){
int d=int(sqrt(double(dx*dx+y*y)));
dy[dx]=max(dy[dx],(451-d)*y/d);
}
}
int shift(int x) const {return x>=12150?0:dy[max(300,x-11700)];}
} const lineBound;
}
namespace tl {
constexpr int DEPTH=24;
struct Track {
Body q[DEPTH+1]; V a[DEPTH+1];
void start(const Body &p){q[0]=p;}
void add(int t,V d){q[t]=q[t-1];a[t]=d;travel(q[t],d);}
};
struct Opp {
V free[DEPTH+1],next[DEPTH+1],guess[DEPTH+1];
V v[DEPTH+1];int cd;
void build(Body p,V a,const V *future=nullptr){
cd=p.cd;
Body m=p;
free[0]=next[0]=guess[0]=p.p;v[0]=p.v;
for(int t=1;t<=DEPTH;t++){
travel(p,{});travel(m,t==1?a:V{});
free[t]=p.p; next[t]=m.p;v[t]=m.v;
guess[t]=future?future[t]:m.p;
}
}
int margin(V x,int t,bool last=false)const{
int r=last||cd>t?450:500;
return dist(x,next[t])-r-tab.radius[t-1];
}
int safety(V x,int t,bool last=false)const{
int r=last||cd>t?450:500;
return dist(x,free[t])-r-tab.radius[t];
}
};
struct Path {
Body b[M+1];
int n=0,goal=0;
void trace(Body ball,int max_t=M){
goal=0;n=0;b[0]=ball;
while(n<max_t&&!goal){
ball.p=ball.p+ball.v;
goal=finish(ball);b[++n]=ball;
}
}
};
struct Chase {
int t=100;V a,dst;int slack=-BIG;bool kick=false;
};
inline Chase race(Body p,const Path &ball,int limit=32,bool fine=false){
Chase ans;
Body driftp=p;
for(int t=1;t<=min(limit,ball.n);t++){
V b=ball.b[t].p;travel(driftp,{});
if((b-driftp.p).size()>sq(535+tab.radius[t]))continue;
int reach=t>=p.cd&&!(t==ball.n&&ball.goal)?500:449;
V delta=b-drift(p,t);
V base=delta.scale(1/tab.thrust[t]).cap(40);
V ao=accel(b-driftp.p);
int best=-BIG;V action;
for(int k=0;k<(fine?6:2);k++){
V a=k==0?base:k==1?ao:k==2?accel(delta):k==3?accel(b-p.p):k==4?V{ao.x+ao.y/5,ao.y-ao.x/5}.cap(40):V{ao.x-ao.y/5,ao.y+ao.x/5}.cap(40);
Body u=p;
for(int j=0;j<t;j++)travel(u,a);
int slack=reach-dist(u.p,b);
if(slack>best){best=slack;action=a;}
if(best>=100)break;
}
if(best>=0){ans={t,action,b,best,reach==500};break;}
}
return ans;
}
struct Finish {
int t=99;V k;int clear=-BIG,worst=-BIG;double value=-1e9;
};
struct Relay {
struct Reach {
V origin{},lo{},hi{};int r=0;bool extended=false;
void start(V p,int t){origin=p;r=tab.radius[t];lo=p-V{r,r};hi=p+V{r,r};}
void add(V p,int pad){
if((p-origin).size()<=sq(max(0,r-pad)))return;
extended=true;
lo.x=min(lo.x,p.x-pad);lo.y=min(lo.y,p.y-pad);
hi.x=max(hi.x,p.x+pad);hi.y=max(hi.y,p.y+pad);
}
int gap(V p)const{
V q{clip(p.x,lo.x,hi.x),clip(p.y,lo.y,hi.y)};
return dist(p,q);
}
};
void rebounding(const Field &s,const Opp *o,int horizon,int style){
if(!style||horizon<2)return;
int n=min(horizon,9),limit=min(style==1?2:style==2?4:6,n-1);
for(int j=0;j<2;j++){
auto &def=s.p[j+2];
bool threat=false;
for(int i=0;i<2;i++)for(int t=1;t<=limit;t++){
if(dist(o[j].free[t],project(drift(s.p[i],t)))<610+tab.radius[t])threat=true;
}
if(!threat)continue;
if(!active)for(int i=0;i<2;i++)for(int t=1;t<=n;t++)zone[i][t].start(o[i].free[t],t);
active=true;
int paths=style>=3?16:8;
for(int k=-2;k<paths;k++){
V a=k==-2?(o[j].next[1]-def.p-def.v).cap(40):k==-1?V{}:tab.dirs[k*(48/paths)];
Body u=def,r[2]={s.p[0],s.p[1]};
for(int t=1;t<=limit;t++){
u.v=u.v+a;u.p=u.p+u.v;
Body start=u;
bool touch=false;
for(int i=0;i<2;i++){
auto &p=r[i];p.p=p.p+p.v;
Body tmp=p;
touch|=bump(tmp,start,p,u,false);
bounds<false>(p);p.v=p.v.scale(9,10);
}
bounds<false>(u);u.v=u.v.scale(9,10);
if(!touch)continue;
for(int h=t;h<=n;h++){
zone[j][h].add(u.p,tab.radius[h-t]+(style>1?9:3));
travel(u,{});
}
break;
}
}
}
}
Reach zone[2][19]{};
bool active=false;
void generate(const Field &s,const Opp *opp,int limit,int detail){
if(dist(s.p[2].p,s.p[3].p)>2460)return;
active=true;limit=min(detail>2?18:9,limit);
for(int i=0;i<2;i++)for(int j=1;j<=limit;j++)zone[i][j].start(opp[i].free[j],j);
int n=detail==2||detail==4?16:detail==5?12:8;
for(int k=0;k<=n;k++)for(int u=0;u<=n;u++){
Body f[2]={s.p[2],s.p[3]};
V a[2]={k==n?V{}:tab.dirs[k*(48/n)],u==n?V{}:tab.dirs[u*(48/n)]};
int first=0;
for(int j=1;j<=limit;j++){
for(int i=0;i<2;i++){
f[i].v=f[i].v+a[i];f[i].p=f[i].p+f[i].v;
}
Body x=f[0],y=f[1];
if(bump(x,y,f[0],f[1],true)&&!first)first=j;
for(int i=0;i<2;i++){
bounds<false>(f[i]);f[i].v=f[i].v.scale(9,10);
if(!first)continue;
zone[i][j].add(f[i].p,3);
if(first==j){
Body p=f[i];
for(int h=j+1;h<=limit;h++){
travel(p,{});
zone[i][h].add(p.p,tab.radius[h-j]+4);
}
}
}
}
}
}
};
struct GoalSearch {
const Field &s;
const Opp *opp;
int left;
Track ours[2];
Finish best;
int crossGuard=0;
int timing;int finishStyle=0;Relay relay;
int clockMode=0,clockPad=0,window=8;
void tryshot(V k,int t){
if(k.size()>=641601 || k.x<=0)return;
V x=s.b.p,v=k;
int safe=2000,expected=2000;
for(int j=1;j<=t;j++){
x=x+v;v=v.scale(97,100);
if(j==t){
if(x.x<=W||!mouth(x.y))return;
if(finishStyle){
int total=0,cap=lineBound.shift(x.x);
if(cap){
for(int i=0;i<2;i++){
if((x-ours[i].q[j].p).size()<sq(450))total+=cap;
if(opp[i].safety(x,j,true)<4||
(relay.active&&j<=18&&relay.zone[i][j].extended&&relay.zone[i][j].gap(x)<454))
total+=cap;
}
}
if(min(x.y-3000,5000-x.y)>=total)break;
}
}else if(x.x>W||(x.x>W-150&&!mouth(x.y)))return;
for(int i=0;i<2;i++){
if((x-ours[i].q[j].p).size()<sq(451))return;
int r=t==j||opp[i].cd>j?450:500;
int d2=(x-opp[i].next[j]).size();
if(d2<sq(max(0,r+tab.radius[j-1]-110)) && best.clear>=0)return;
expected=min(expected,int(sqrt(double(d2)))-r-tab.radius[j-1]);
safe=min(safe,opp[i].safety(x,j,j==t));
if(relay.active&&j<=18&&relay.zone[i][j].extended){
int extra=relay.zone[i][j].gap(x)-r;
safe=min(safe,extra);expected=min(expected,extra+18);
}
}
}
double val=.62*min(170,expected)+.38*min(130,safe)+.035*min(140,min(x.y-3000,5000-x.y))+
(timing?1.5:-2.2)*t+.003*k.x;
if(safe>=1)val+=55;
if(finishStyle&&safe>=6)val+=6;
if(clockMode&&safe>=clockPad){
int spare=left-t;
if(spare<=window)val+=240+min(3,spare)*3.;
else if(clockMode>=4)val+=30+min(t,18)*9;
}
if(val>best.value)best={t,k,expected,safe,val};
}
Finish run(bool late=false,int effort=1,int cover=0,int style=0){
finishStyle=style;
timing=late;
const V b=s.b.p;
int d=W-b.x;
int lo=1;while(lo<=18&&tab.advance[lo][800]<=d)++lo;
if(lo>min(left,18))return best;
int hi=min({left,lo+4+(abs(b.y-C)>1600?4:0),18});
if(clockMode&&left-lo>window)hi=max(hi,min({left,18,left-window+2}));
if(cover&&!Deadline::late(3390))relay.generate(s,opp,hi,cover);
if(crossGuard&&cover)relay.rebounding(s,opp,hi,crossGuard);
for(int i=0;i<2;i++){
ours[i].start(s.p[i]);for(int j=1;j<=hi;j++)ours[i].add(j,{});
}
for(int t=lo;t<=hi;t++){
if(effort&&t>lo&&Deadline::late(3400))break;
int mn=tab.inverse(t,d);
while(mn<=800&&tab.advance[t][mn]<=d)++mn;
int mx=t==1?800:tab.inverse(t-1,d);
if(mx<mn||mn>800)continue;
int low=tab.inverse(t,3000-b.y),high=tab.inverse(t,5000-b.y);
while(low<800&&b.y+sign(low)*tab.advance[t][abs(low)]<3000)low++;
while(high> -800&&b.y+sign(high)*tab.advance[t][abs(high)]>5000)high--;
if(high<low)continue;
int samples=effort==0?8:finishStyle>=2&&s.b.p.x>6500?54:24;
for(int i=0;i<=samples;i++){
int y=low+(high-low)*i/samples;
int m=min(mx,int(sqrt(double(641600-y*y))));
if(m<mn)continue;
tryshot({m,y},t);
if(mn<m&&effort){
tryshot({mn,y},t);
if(m-mn>10)tryshot({(mn+m)/2,y},t);
if(finishStyle>=2&&m-mn>32&&s.b.p.x>6500){
tryshot({(3*mn+m)/4,y},t);
tryshot({(mn+3*m)/4,y},t);
}
}
}
if(finishStyle>=2&&best.t==t&&best.worst<28&&s.b.p.x>6500){
auto origin=best.k;
for(int j=-4;j<=4;j++)for(int i=-6;i<=6;i++)tryshot(origin+V{i,j},t);
}
if(best.worst>40&&!timing&&(!clockMode||left-t<=window))break;
}
return best;
}
};
}
namespace tl {
constexpr int K=19;
struct Route {
V kick;
int n=0,target=-1;
V a[2][K+1],ball[K+1],men[2][K+1];
int safe=-BIG,sure=-BIG;
double merit=-1e9; int body=0; V at;
bool valid(const Field &s,int j)const{
if(j<1||j>=n||s.b.p!=ball[j])return false;
if(target>=0&&men[target][j]!=s.p[target].p)return false;
return true;
}
Duo cmd(int j,int shooter)const{
Duo d;for(int i=0;i<2;i++)d.u[i].a=a[i][j+1];
if(!j)d.u[shooter].k=kick;
return d;
}
};
struct Bank {
short v[K+1][2][121];
void build(int y,int hi,int limit=H){
memset(v,0,sizeof(v));
for(int sign=0;sign<2;sign++){
for(int k=800;k>=125;k-=3){
int p=y,s=sign?k:-k;bool hit=false;
for(int t=1;t<=hi;t++){
p+=s;
if(p<150||p>limit-150){
if(hit)break;
hit=true;p=clip(p,150,limit-150);s-=9*s/5;
}
s=s*97/100;
if(hit)v[t][sign][(p+50)/100]=sign?k:-k;
}
}
}
}
};
struct Options {
int trapCost=11800,trapWidth=1580,trapSpeed=140,trapViews=3,trapRoom=0,trapHits=1;
int cornerGuard=2,cornerStart=1880,cornerStop=3560,cornerX=690,cornerAngle=155,cornerAge=18,cornerWait=0;
int readAhead=5,readDisc=85,readMove=115,readBefore=1;
int shadeSpare=4,shadeAlways=7;
int shadeStyle=2,shadeEnd=14,shadeX=5150,shadeBank=18,shadePad=82,shadeHigh=6,shadePrior=3,shadeGate=16;
int enterAt=155,enterSpan=238,enterMode=1,enterGate=0;
int earlyFinish=2,farSafe=105,deepSafe=74,finishTime=191,finishSpan=1230,wideOpen=3000;
int blockPass=3,exitValue=-7800;
int holdMarginTime=42,preferSafe=-20,preferBody=-100,softExit=1;
int clearClock=25;
int pickTempo=1,pickMin=38,pickMax=590,pickPad=42,pickMode=0,pickFilter=0,pickEven=0;
int goalDeficit=0;
int wideCue=8,postCue=0,sideProof=0;
int sweepAt=35,sweepBegin=1,sweepPull=35,sweepHeight=894,sweepSpeed=41,sweepWide=22,sweepNear=22,sweepMemory=1,sweepLean=-11,sweepLate=35,sweepX=-102,sweepOffset=-166,sweepRemain=66,sweepActive=0,sweepCheck=7;
int curve=3,curveSplit=0,curveLo=126,curveHi=193,curvePower=685,curveStart=188,curveRotate=0;
int recoverPlan=1,recoverSteps=10,recoverRisk=80,recoverTry=2220,recoverGap=-30,recoverBody=-380,recoverFloor=120,recoverClock=28;
int slideTime=1200,slideMin=126,slidePower=9;
int vacant=1,verifiedMargin=178,netGuard=2160,netTime=12,netStart=3850,netFloor=0,netEnd=1199;
int joinLimit=244,joinProtect=1,duoMinimum=8,defendEarly=0,wallLead=0;
int gapPlay=3,gapFront=1770,gapBack=8400,gapAim=833,gapWait=9,gapSlow=38,gapReturn=69,gapX=-25,gapDepth=6880,gapPair=618,gapLean=-71,gapWide=9,gapNear=25,gapShift=0;
int sleeping=1,securePost=1070,secureTime=0,secureGain=109,secureSlow=5,secureMin=1980,keepWide=10;
int landing=2,checkFirst=2,firstReach=560,wallPrice=4,wallFront=8400,wallCorner=1190,wallBand=1370,wallTight=0,delayMark=0;
int assist=2,reclaim=1,scramblePad=12,skipRace=0,bumpCost=2400,scrambleAge=16;
int endLine=1,endRange=1060,endWeight=8,endPair=870;
int readWall=5,readDepth=643,readFrom=1540,readSide=1460,readSpeed=83,readLength=1150,readGames=3,drawClock=155;
int learnDrop=0,dropAttempts=2,dropReset=4,dropLines=0,dropStop=0,dropLast=0;
int pushSave=1,drop=1,dropStart=130,dropLow=125,dropHigh=305,dropWide=670,dropEnd=14,dropLimit=25,dropSwap=6;
int approach=1,workLeft=191,workAge=21,workTime=7,workReach=9400,workGap=1300,workHeight=1720,workFloor=4900,stageStart=160,stageArea=8720,stageSpread=1870,stagePos=3,stageSkip=0,rough=0,finishLimit=0,workSide=0,stagePress=0;
int abandon=3,openMin=95,openMax=1199,freeRisk=178,farPost=2160,instant=8,offSide=0,checkRelay=1,contactCut=10,avoidShot=14,forceEscape=360;
int launchKind=3;
int bendStyle=3,bendX=1008,bendY=1450,bendAt=4910,bendOff=1520,bendSlow=1,bendReact=1;
int contactLine=1,contactEnd=0,contactShot=0,risky=2,riskLimit=20,turnLimit=9,bodyLimit=300;
int closeHunt=1,closeStop=55,closeBegin=0,closeRange=0;
int fight=2,clashDepth=7,clashRisk=0,clashWall=1,clashNear=750,clashFar=790,clashSide=1;
int sprint=1,dashLo=15,dashHi=31,dashBias=0,nudge=0,lean=0,nudgeStart=10,nudgeEnd=34,nudgeAngle=0,swerve=0,nudgeGuard=25;
int coachGate=0,coachBegin=86,coachEnd=478,coachOverride=0,coachPolicy=1;
int freeClock=20;
int trapped=5,escapeFloor=0;
int repair=1,bodyGate=48,contactPad=45,downside=28,repairGain=380;
int pairPath=2,layoff=1;
int temperature=100;
int tapIn=1,tapRoom=115;
int flightClock=1,closing=30,closingPad=26,protectFlight=1,boundary=8;
int secure=1,protectTime=53,releasePad=280,bankGap=765;
int judgeCost=100,minEval=9;
int evade=1,dodgeCost=80,ricochet=0,panic=4;
int keepAngle=5,backStep=850,freeLine=56;
int patrol=5,patrolSpeed=45,patrolAge=28;
int wallGuard=1,wallScreen=1,wallEarly=2,wallExit=1800,wallRunner=2,wallDepth=0,wallOffset=0,wallStop=0;
int direct=0;
int caution=0,cushion=20,runout=0;
int fast=2,beginAt=13,until=21,least=-4000,fastBias=0;
int through=0,carryMin=73,carryMax=570,retry=7,insurance=130,backline=9800;
int settleMark=0,secondWave=0;
int stamp=0,tight=32,cling=1160,braking=100,followRate=90,gapMark=512,squeezeMin=82,squeezeMax=480,bail=24;
int loop=0,cycleMin=72,cycleMax=500,anchor=95,orbit=1,ring=0,runway=720,passBias=360,relax=0;
int homePad=1200,rotation=0;
int challenge=0,contactTime=10,contactGain=120;
int earlyPress=1,rushMin=79,rushMax=126,rushAt=14,defendUntil=72;
int swapAction=0,swapTime=36,swapBias=0,swapCycle=0;
int renew=1,hardStop=1,futureAim=0,moveClock=0;
int cross=0,meet=3470,collisionGap=802,shiftY=77,sideY=0,twist=175;
int extraTime=0,rush=195,tail=237,driveY=0,steer=92,pretend=-16,snap=15;
int urgencyPress=100,limitTime=410,endingStyle=2;
int keepDist=1380,restartAt=63,limitPark=25,shallow=2950,deep=9100,settle=0;
int shape=0,loyalty=130,reachLine=4900,reaction=8;
int clutch=2,clutchUntil=40,clutchPower=565,clutchMax=32;
int targetClock=12,penalty=50;
int flightGuard=1,rescue=1;
int cycle=2,cost=75,circle=7,standby=0,beat=0,orientate=0;
int releaseAt=77,look=9,slowShot=0,follow=0;
int banks=1,guardGoal=1,boxExit=3;
int mix=0;
int lineStyle=3;
int carry=0,moveOut=0,lock=0,drive=0;
int nearPost=0,pocketX=11050,pocketY=1940,trade=0,earlySet=0,earlyCut=0;
int buffer=365,shelter=0,reset=24;
int squeeze=4,launch=44,lastGap=2,tap=0,border=72;
double chance=1;
int retain=2,goal=47,pursue=0;
int range=2,zone=7230,wallSide=2210,pressAge=54,minimum=64,volley=26;
int channel=5,centerX=9830,align=0,force=0;
int hybrid=0,advisor=1,advLimit=325,prefer=0;
int escort=8,bait=0,retreat=7300,nearby=1280,brake=0,loose=0;
int delay=0,pause=220,fire=21,sweep=54,unlock=5;
int gate=0,span=695,line=328;
int slow=125,opening=0,draw=390,loops=80,early=1200;
int exact=1,repress=0,coverFirst=0;
int cover=3,strict=0,slot=0,lockshot=0,shortplay=0;
float quality=1.1,turnover=1.75,deliver=1,urgency=1;
int hunt=3,trigger=25,track=245,offset=620,stick=800;
int pad=40,protect=220,lane=3550,wide=2160,decay=0,dwell=0;
int wall=1,attack=0,defense=4,hold=8,budget=1,style=3,window=190,finalTicks=38;
float guard=1.6328,staging=1.1214,escape=0.8227,finish=1.2339,volatileRisk=1.5106,orient=0.5957;
float depth=0.5358,side=1.1024,space=1.4472,risk=1.2616,tempo=1.6002,shot=45.5133,feed=-29.6279;
};
struct PlanSearch {
const Field &s;
const Opp *opp;
const Options &opt;
int owner,left;
int mode=0;
int extend=0;
Route best;
Track tr[2];V ball[K+1];
int target,other,nmax;
double uncertainty=1.;
int scored=0;
bool box=false;
bool tracked=false; int seamX=0,seamY=0;
static constexpr int SLOTS=144;
array<Route,SLOTS> pool;
void select();
bool finishMode()const{return !mode&&opt.attack!=4;}
V support(Body man,Body recv,int h,int wing)const{
int ax=clip(recv.p.x+1800,5500,10800-int(1260*opt.staging));
int ay=C+wing*int(1610*opt.side);
if(mode){
ax=clip(recv.p.x+800,3300,6400);ay=C+wing*2320;
if(opt.hold>=8){
ax=clip((recv.p.x+opt.lane)/2+590,opt.lane-550,opt.lane+1200);
ay=C+wing*opt.wide;
}
}else if(recv.p.x<7100){
ax=9200;ay=C+wing*int(1890*opt.side);
}
if(mode==2){
ax=clip(opt.zone-370+clip(opt.border-left,0,50)*opt.launch,6700,10050);
ay=C+wing*opt.wallSide;
}
if(mode==2&&opt.circle&&left>opt.releaseAt){
if(opt.circle==1)ax=clip(recv.p.x+300,4400,8100);
if(opt.circle==2)ax=clip(recv.p.x,4000,9000);
if(opt.circle==3)ax=clip(opt.zone+(opt.zone-recv.p.x)/2,3650,9000);
if(opt.circle==4)ax=clip(recv.p.x-1200,3400,8200);
if(opt.circle==5)ax=clip(recv.p.x+1350,4450,9130);
if(opt.circle>=6){
int close=dist(man.p,s.p[2].p)<dist(man.p,s.p[3].p)?2:3;
V at=drift(s.p[close],min(h+4,15));
int dir=man.p.x<at.x?-1:1;
if(abs(man.p.x-at.x)<400)dir=man.v.x>=0?1:-1;
int goal=clip(at.x+dir*2260,3200,9500);
double push=clamp((4050-dist(man.p,at))*.0005,0.,1.);
if(opt.circle==7)goal=clip(recv.p.x+(recv.p.x-at.x),3000,9100);
ax=ir(ax*(1.-push)+goal*push);
}
}
if(!mode&&tracked&&opt.escort>0){
int x=recv.p.x,y=recv.p.y;
int goal=opt.retreat;
switch(opt.escort){
case 1:ax=goal;ay=C+wing*2100;break;
case 2:ax=clip(x-1250,4000,goal);ay=C+wing*2050;break;
case 3:ax=11100;ay=C+wing*550;break;
case 4:ax=goal;ay=C-wing*450;break;
case 5:ax=clip(x+550,5700,goal);ay=C+wing*2750;break;
case 6:ax=clip(x-2200,4300,7100);ay=C+wing*450;break;
case 7:ax=x<8200?10400:goal;ay=C+wing*(x<8200?2220:920);break;
case 8:ax=clip(x+1750,6200,8800);ay=C+(y>C?-1000:1000);break;
}
}
if(!mode&&seamX){
ax=seamX;
ay=seamY;
if(opt.channel==2)ay+=wing*195;
if(opt.channel>=3 && target!=owner){
ax=10250;ay=C+wing*1990;
}
if(opt.channel==4&&target!=owner&&abs(recv.p.y-C)>840){ax=seamX;ay=seamY;}
}
int tx=clip((ax-man.p.x)*2/5,-280,355),ty=clip(ir((ay-man.p.y)*.22),-312,312);
if(abs(man.p.y-ay)<240)ty=(ay-man.p.y)/5;
if(man.p.x<ax-1700&&abs(ty)>205)ty=sign(ty)*205;
V dv=V{tx,ty}.cap(363)-man.v;
return dv.cap(40);
}
bool linked=false;
void connect(int h){
Body out[2];
for(int j=0;j<2;j++){
out[j]=tr[j].q[h-1];
out[j].v=out[j].v+tr[j].a[h].cap(40);
out[j].p=out[j].p+out[j].v;
}
Body a=out[0],b=out[1];
if(!bump(a,b,out[0],out[1],true))return;
for(int j=0;j<2;j++){
auto &p=out[j];bounds<false>(p);p.v=p.v.scale(9,10);
if(p.cd>0)--p.cd;
tr[j].q[h]=p;
}
}
void paths(V a,int polarity,int type){
for(int i=0;i<2;i++)tr[i].start(s.p[i]);
int r=target,o=other;
for(int t=1;t<=nmax;t++){
V mv=a;
if(type && t>=5){
Body q=tr[r].q[t-1];
int y=type==1?C+polarity*1440:C-polarity*840;
mv=arrive(q,{10900,y});
}
tr[r].add(t,mv);
tr[o].add(t,support(tr[o].q[t-1],tr[r].q[t],t,-polarity));
if(linked)connect(t);
}
}
double value(int t,V x,int danger,int sure,int gap,int conflict)const {
auto &r=tr[target].q[t];auto &o=tr[other].q[t];
double quality=0;
int y=abs(x.y-C),spread=abs(o.p.y-r.p.y);
int pad=min(dist(x,opp[0].guess[t]),dist(x,opp[1].guess[t]));
int forward=x.x-s.b.p.x;
double v=0;
if(mode){
v=-.48*abs(x.x-4350)-.42*abs(y-2200)+.18*min(spread,4400)+.06*min(pad,3800)+53*t;
v-=max(0,abs(r.v.y)-150)*.9;
v-=r.v.len()*3.7;
if(r.v.size()<sq(40)&&pad>2950)v+=1400;
if(opt.hold>=8){
int lane=opt.lane;
if(opt.sweep&&left<=82)lane+=clip(82-left,0,55)*opt.sweep;
v=-.58*abs(x.x-lane)-.63*abs(y-opt.wide)+.18*min(spread,4800);
v+=.34*min(3500,pad)-r.v.len()*(opt.dwell==1?2.7:1.2)+34*t;
v+=.56*min(1300,sure)-.32*max(0,1400-conflict);
v-=max(0,abs(r.v.y)-115)*3;
v-=.8*max(0,2200-x.x)+1.1*max(0,abs(x.y-C)-2850);
if(opt.dwell==1&&r.v.size()<sq(40)&&pad>3000)v+=1700;
if(target!=owner)v+=160;
}
}else{
int over=max(0,x.x-10760);
v=forward*opt.depth-2.25*over-.27*abs(y-1810)*opt.side-
.24*max(0,y-2300)+.24*(min(o.p.x,10000)-s.p[other].p.x)-
.25*max(0,o.p.x-10700)+.12*min(spread,3300);
v+=clip(9500-x.x,0,2000)*.00094*r.v.x+.54*o.v.x;
v-=max(0,abs(r.v.y)-180)*.68;
v+=.18*min(2000,pad)*opt.space;
v-=opt.tempo*(left<50?214:93)*t;
if(x.x>9700)v+=max(0.,660.-.74*abs(y-1820));
v-=min(1150,max(0,1600-pad))*.65;
v+=.16*min(2000,dist(x,o.p));
if(seamX){
int center=abs(x.y-seamY);
int err=abs(x.x-seamX-325);
int rem=dist(o.p,{seamX,seamY});
v+=max(0.,4150.-center*3.4-err*1.75);
v-=.68*min(2200,min(rem,dist(r.p,{seamX,seamY})));
if(opt.force&&owner!=target&&center<690)v+=1300;
}
if(tracked&&opt.brake>0){
double danger=max(0,x.x-8750)+.5*max(0,y-2020)+max(0,1200-pad);
v-=danger*.01*opt.brake;
v-=max(0,r.v.x-175)*clamp((x.x-7000)*.001,0.,1.)*opt.brake*.03;
if(owner!=target)v+=80;
}
if(owner!=target)v+=opt.feed;
if(opt.slot&&min(s.p[2].p.x,s.p[3].p.x)>10700 && x.x>=7600){
int door=(s.p[2].p.y+s.p[3].p.y)/2;
double central=max(0.,1-abs(x.y-door)/1740.);
double depth=clamp((x.x-8550)/1630.,0.,1.);
v+=opt.slot*central*(1710+610*depth)+depth*550;
}
double deep=clamp((x.x-8200)*.0005,0.,1.);
double edge=clamp((y-1770)*.001,0.,1.);
v-=deep*edge*(1250+1.8*max(0,x.x-9900)+1.1*max(0,y-2450))*opt.guard;
v-=opt.guard*max(0,x.x-10600)*1.15;
v-=opt.staging*(.38*max(0,o.p.x-9000)+1.6*max(0,o.p.x+o.v.x*4-10400));
v-=opt.guard*deep*max(0,r.v.x-120)*2.6;
}
if(mode==2){
int goal=opt.zone;
if(opt.goal)goal+=clip(opt.border-left,0,50)*opt.goal;
double progress=clamp((goal-x.x)/2500.,0.,1.);
v=-.83*abs(x.x-goal)-.66*abs(y-opt.wallSide);
v+=.27*min(spread,4500)+.5*min(pad,2000)-.22*abs(r.v.y);
v+=.6*min(850,sure)+.35*min(900,conflict);
v-=.45*max(0,abs(o.p.y-C)-2600)+.2*max(0,dist(o.p,x)-4800);
v-=.84*max(0,y-2650)+.57*max(0,x.x-9900);
v+=progress*r.v.x*2.-(1.-progress)*max(0.,r.v.len()-142.)*2.;
if(owner!=target)v+=620;
if(opt.settle&&left>opt.restartAt+10&&pad>3030){
v-=r.v.len()*opt.settle*.6;
if(r.v.size()<1681)v+=opt.settle*360.;
}
v+=(1.-progress)*t*22-progress*t*62;
}
int e=min(360,danger);
int cert=min(300,sure);
quality+=.54*e+.57*cert;
quality+=min(0,e-60)*5.8+min(0,cert-10)*1.45;
quality-=max(0,-e)*3.0;
if(e<15)quality-=5000;
if(cert<5)quality-=4600;
if(conflict<0)quality-=2200;

if(conflict< -200)quality-=2300;
if(sure< -30)quality-=3600;
if(cert<0)quality-=420;
quality+=.28*min(160,conflict)+.92*min(0,conflict);
quality+=.15*min(gap,400)+.42*min(0,gap);
if(left<=42 && x.x+max(left-t,0)*780<=W)v-=4000;
if(opt.lastGap>0&&left<22){
int lo=1;while(lo<17&&tab.advance[lo][800]<=W-x.x)lo++;
if(t+lo>left)v-=17000;
if(opt.tap&&t+lo<=left)v+=min(900,3*max(0,gap));
}
if(opt.landing&&left>opt.delayMark&&x.x>opt.wallFront&&y>C-opt.wallBand){
double edge=clip(y-(C-opt.wallBand),0,opt.wallBand);
double high=clip(x.x-opt.wallFront,0,2800);
double corner=max(0,opt.wallCorner-(W-x.x)-C+y);
double loss=.34*edge+high*.16+1.9*corner;
int tight=clip(2200-pad,0,1550);
if(opt.landing>=2)loss+=tight*.37+.22*clip(dist(o.p,x)-4750,0,2250);
if(opt.wallTight&&pad>opt.wallTight)loss*=.14;
v-=opt.wallPrice*loss;
}
return v+quality*opt.risk;
}
inline void probe(V k,int t){
if(k.size()>=641601||!k.size())return;
V p=s.b.p,v=k;
int safe=3200,sure=3200,conflict=2400,gap=2400;
int r=target,o=other;
for(int j=1;j<=t;j++){
p=p+v;
const auto &b=tr[r].q[j];const auto &a=tr[o].q[j];
if(!linked&&(a.p-b.p).size()<360000)return;
if((p-a.p).size()<202500)return;
bool final=j==t;
if(!final&&(b.p-p).size()<202500)return;
if(final&&opt.exact&&(p-b.p).size()<202500){
Body moved{p,v},at=b;
at.v=tr[r].q[j-1].v+tr[r].a[j];
Body before=moved;
touch(before,at,moved);
p=moved.p;v=moved.v;
}
if(p.x<150||p.x>11850||p.y<150||p.y>7850||min(p.x,W-p.x)+min(p.y,H-p.y)<1212){
Body q{p,v};if(finish(q))return;p=q.p;v=q.v;
}else v=v.scale(97,100);
if(final&&(b.p-p).size()>250000)return;
if(opt.guardGoal&&p.x<410&&abs(p.y-C)<1380&&
(v.x<0||p.x<150||t-j>=2||s.b.p.x>550))return;
if(opt.guardGoal>=2&&p.x<760&&abs(p.y-C)<1200&&v.x<65)return;
ball[j]=p;
for(int i=0;i<2;i++){
int collision=dist(b.p,opp[i].next[j])-600-tab.radius[j-1];
conflict=min(conflict,collision);
int e=opp[i].margin(p,j);
int u=opp[i].safety(p,j);
safe=min(safe,e);sure=min(sure,u);
gap=min(gap,dist(p,opp[i].guess[j])-515);
if(safe< -280 && gap< -140)return;
}
}
auto &q=tr[r].q[t];
if(!opt.exact&&(q.p-p).size()<202500){
V d=p-q.p;
p=q.p+d.unit(451);
}
if(mode==2&&opt.retain){
int need=opt.minimum;
if(left<55)need+=20;
if(sure<need||conflict<need||t+7>=left)return;
if(opt.beat&&left>opt.releaseAt&&sure>need&&conflict>need){
for(int i=0;i<2;i++){
int closing=dist(opp[i].free[min(t+3,DEPTH)],p+tr[r].q[t].v*3)-tab.radius[t];
if(closing<opt.beat)return;
}
}
if(opt.buffer){
int band=opt.buffer;
if(min(p.y,H-p.y)<1450)band+=opt.buffer;
if(min(p.x,W-p.x)<3000)band+=160;
for(int i=0;i<2;i++){
if(opp[i].safety(p,t)<band)return;
if(dist(opp[i].guess[t],p)<1350+band/2)return;
}
}
if(p.x<=(opt.retain==1?3700:opt.retain==2?2650:1300))return;
if(p.x<3000&&p.x<s.b.p.x&&sure<need+250)return;
if(s.b.p.x<4550&&p.x<5000&&t>11&&left<125)return;
}
if(opt.guardGoal&&p.x<530&&abs(p.y-C)<1660)return;
if(opt.hardStop&&left<=34&&left-t<=18&&!mode){
int f=left-t;
int dy=max(0,abs(p.y-C)-998);
int dx=W-p.x+1;
if(f<=0||sq(dx)+sq(dy)>sq(tab.advance[f][800]+3))return;
if(opt.hardStop>=2&&f<=9){
int vx=tab.inverse(f,dx),vy=tab.inverse(f,dy);
while(vx<=800&&tab.advance[f][vx]<dx)vx++;
while(vy<=800&&tab.advance[f][vy]<dy)vy++;
if(vx*vx+vy*vy>641600)return;
}
}
++scored;
double score=value(t,p,safe,sure,gap,conflict);
if(opt.hardStop>=3&&left<22&&!mode){
score+=max(0,left-t-3)*60.-max(0,abs(p.y-C)-1450)*.55;
}
int idx=(target*72+(clip((p.x-5100)/840,0,7)*9+clip(p.y/890,0,8)));
Route &best=pool[idx];
if(opt.boxExit&&p.x<min(2700,s.b.p.x+400)){
score-=min(2800,2700-p.x)*.64*opt.boxExit;
if(abs(p.y-C)<1700)score-=1.75*max(0,2200-p.x);
}

if(opt.panic>0&&!mode&&conflict<0&&left>30){
int e=1200;
for(int j=1;j<=min(t,6);j++)for(int i=0;i<2;i++)
e=min(e,dist(tr[r].q[j].p,opp[i].free[j])-600-tab.radius[j]);
if(e<0)score-=opt.panic*(650.-min(e,0)*1.85);
}
if(score<=best.merit)return;
best.at=p;best.body=conflict;
best.merit=score;best.kick=k;best.target=target;best.n=t;best.safe=safe;best.sure=sure;
for(int h=1;h<=t;h++){
best.ball[h]=ball[h];
for(int i=0;i<2;i++){best.a[i][h]=tr[i].a[h];best.men[i][h]=tr[i].q[h].p;}
}
}
Route run(){
if(opt.pairPath){
V d=s.p[0].p-s.p[1].p+s.p[0].v-s.p[1].v;
linked=d.size()<sq(opt.pairPath==1?600:opt.pairPath==2?705:950);
if(opt.pairPath>=3){
int length=opt.pairPath==3?4:8;
for(int j=2;j<=length;j++)if(dist(drift(s.p[0],j),drift(s.p[1],j))<780)linked=true;
}
if(opt.pairPath==5)linked=true;
}
nmax=min(left-1,opt.budget?14:11);
if(opt.squeeze&&mode==2){
int release=opt.volley+max(0,9650-s.b.p.x)/240;
nmax=min(nmax,left-release+opt.squeeze);
}
if(nmax<1)return best;
box=!mode&&min(s.p[2].p.x,s.p[3].p.x)>10000&&s.b.p.x>7150;
if(!mode&&(!box||opt.nearPost==0||opt.nearPost==1)&&opt.channel&&min(s.p[2].p.x,s.p[3].p.x)>10750&&s.b.p.x>7850){
int spread=abs(s.p[2].p.y-s.p[3].p.y);
if(spread>=opt.align){
seamX=opt.centerX;
seamY=clip((s.p[2].p.y+s.p[3].p.y)/2,3750,4250);
if(opt.channel==5&&spread<1270)seamY=C+(s.b.p.y<C?1810:-1810);
}
}
auto mate=s.p[owner^1];
tracked=opt.loose||min(dist(mate.p,s.p[2].p),dist(mate.p,s.p[3].p))<opt.nearby;
Bank bank;bank.build(s.b.p.y,nmax);
V base=s.b.p;
int effort=opt.budget;
for(int which=0;which<2;which++){
target=which^owner;other=target^1;
const Body &r=s.p[target];int start=which?max(1,r.cd):6;
int sz=effort?24:12;
int wing=r.p.y>=s.p[other].p.y?1:-1;
if(abs(r.p.y-s.p[other].p.y)<460)wing=r.v.y>=0?1:-1;
for(int m=0;m<sz+6;m++){
if(Deadline::late(3560))break;
V a=m<sz?tab.dirs[m*(48/sz)]:m==sz?V{}:m==sz+1?arrive(r,{10100,C+wing*1600}):
m==sz+2?arrive(r,{9500,C}):m==sz+3?(-r.v).cap(40):m==sz+4?V{40,0}:V{27,-wing*30};
paths(a,wing,m>=sz+4?m-(sz+3):0);
for(int t=start;t<=nmax;t++){
if(t>8 && !effort && t%2==0)continue;
V dest=tr[target].q[t].p;
V d=dest-base;
if(d.size()>sq(tab.advance[t][800]+520))continue;
V center=tab.pass(t,d);
for(int j=-1;j<(effort?10:5);j++){
V offset=j<0?V{}:j==8?V{487,0}:j==9?V{0,-wing*478}:tab.dirs[(j*(effort?6:10))%48].scale(11.69);
V k=j<0?center:tab.pass(t,d+offset);
if(k.size()>641600 && k.size()<729000)k=k.cap(800);
probe(k,t);
}
if(t<4)continue;
for(int wall=0;wall<2;wall++){
for(int z=-1;z<=1;z++){
int iy=clip((dest.y+50+z*300)/100,0,80);
int ky=bank.v[t][wall][iy];if(!ky)continue;
probe({center.x,ky},t);
if(effort)probe({tab.inverse(t,d.x+340),ky},t);
}
}
}
}
}
select();
return best;
}
};
}
namespace tl {
struct Unpack{
vector<unsigned char> bytes;size_t at=0;
Unpack(const char32_t*s,size_t n){
unsigned cache=0;int bits=0;
auto readBit=[&](){
if(!bits){
unsigned u=unsigned(*s++)-0x40000;
cache=u-2*(u>>16);bits=19;
}
return int(cache>>(--bits)&1U);
};
int lengths[256]{},edges[512][2]{},nodes=1;
for(int &len:lengths)for(int k=0;k<5;k++)len=len*2+readBit();
unsigned word=0;
for(int len=1;len<=30;len++){
word<<=1;
for(int value=0;value<256;value++)if(lengths[value]==len){
int at=0;
for(int pos=len-1;pos>=0;pos--){
int &next=edges[at][(word>>pos)&1U];
if(!pos)next=~value;
else if(!next)next=nodes++;
at=next;
}
++word;
}
}
bytes.reserve(n);
while(bytes.size()<n){
int k=0;
do{k=edges[k][readBit()];}while(k>0);
bytes.push_back((unsigned char)~k);
}
}
void get(void *v,size_t n){memcpy(v,bytes.data()+at,n);at+=n;}
};
template<int N,int H>struct Linear {
alignas(32) float w[N][H],b[H];
void read(Unpack &raw){
float s[H];raw.get(s,sizeof(s));raw.get(b,sizeof(b));
for(int j=0;j<H;j++)for(int i=0;i<N;i++){
signed char k;raw.get(&k,1);w[i][j]=s[j]*k;
}
}
void apply(const float *__restrict x,float *__restrict y,bool relu)const{
copy_n(b,H,y);
for(int i=0;i<N;i++){
if(x[i]==0)continue;
for(int j=0;j<H;j++)y[j]+=w[i][j]*x[i];
}
if(relu)for(int j=0;j<H;j++)y[j]=max(y[j],0.f);
}
};
}
namespace tl {
struct trackingModel {
    Linear<68,128> l0;
    Linear<128,128> l1;
    Linear<128,128> l2;
    Linear<128,16> l3;
    trackingModel(){
        Unpack b(
U"񔩔򊘹򆌠򣇚񹳭񜹵򐡌񈐡񄈐򂄑񡊘򒥔񩒩񔩔򊥑񩉸񐥔򊔱񥪚򚥴񩚹򖭤򫖹񵫜򚶕񭛊񖱜򬘽򅬢򣆘񱢼񚵥񌚱񶈞񺵱񭚹򖭤򫖵񵫜򒥴񩚩򔩜򊖱񥊘򒥔񩒩񔩔򊔱񥊖򒤳񥊩񒥌񩒩񔩔򊔱񥊘򒥔񨐥񄈐򂄐񡂈񐜻򧎨򳧜񹣌񘱥񌘩񥮢򵸪򧜋򕹞򤒹򽭁򲴛򊘊򂕔򪿒򯩳򻿷򽾧򸎱򴹯򟔧򌰥򏠀񞋎򿝚򢐦򤳅򳅧򍚇񏿬򧳫񩽂񳈅񇿽񙿻򾬍񼲝񣸐򧢋񫰽򏸁򯭟񐫱򲩴񇒽񦃿񏯽򺘿򞝻񙢁񽿙񙿟򣑘񒖾򿭚򧵛񣌚򹧮񦍂򧿛񃱏򝶈񇪞򧢿񟧷򌲡󀀏򣤿񎧿񚙺񋫢򰜝򨀃򦟳򿋼򓏲򿎍򂚁򗿹񦕳񇽳񃷟򬀀񦞁򸸍񹧺񴎻򌻻򱝳񙵞򕽖򝝩񶰥򇪆񚙹񞴤񰠃񿌅񆙉򗼄񳻻񏍦񙾕򻭁򲽣򡓐򼼃񓅚񯶗񝶀򷣡񝛩򺭁򾐅񞝎򾨀񞵎򵊥򵓝򗿕򕓙򃧺򘐅񬟸񦜿򵋭񃺷򼰍񳐄򿷍򺦪񷽵򱓙򏘅򆚅񞻰񳏮򿺊񼴃򰿾򌿧񃶩򀔷񻍄򮝸򳍿򚙦򧫫񉽾񳴅򼾋񙽵򻟍򌶌񯺠񎽇񛌾򯝌򠻽򵧮򷵱򚓙񤇶񳎥򽰄򳏜򵟗򌽷򵫤񳮵񏾂񳫣򲇚򺘋񏬳񝺁򽋴񻀀񎇌򣽚򯍋򼲭񽍄񟖦򠾉򨽯񙉼񎾦񾉼򍓨򻧦񶜹򅒽񜄙񮐴񸆴򼾧񑾤񖙿񿲄񾚀񱿣򌾗򔿚򌸆򯽂񳜘񞩎򡑻񓌥񺝻񙪱񙬫򏽶򧂼񿽡񎫦񙷙򰳝򥿭򝓙򿿵񿽶񿻷򟷝񚏿򿸁񟸚򅌏򘚵񺦥򃹷򑦨񳫥񹌢򎾗񙳰򱻚򧁈񦳪񵍩򠓙򣕊򪚂񮌁򞄥򀿺򮬛򵐍񛶳񳟽򬜊񈖺񯼾򟟉򽼐򭰋񻴅򾻹򏺟򃰧񸽑򯯮񽳪򷭜򙟧񇶺򝶅񉷽򝵽򋾙򷞅򩿦򯿽򢟤򯜣񳾑򝛵򽀄񷷜򾄍򳟧򯤉򳃊񗎀񻞥񻵒򶄊򽣡򡑛򚼙񽼁񬥿򯴻򐗅񏄻򾰅򙷽񒭿򻷃򱾉򿈋񌗝񾭽򽓽񞫷򾩽򟂈򔗌򙋈񓃁򥾿򬳖򟣢񽵔򾌊񽾅񿱥򃷷򷰿򷑽򸚔񋖊򭾇򮣞򼀈񿭾򝺆񗭟񿟑򷷆򯙃򔻕񽿣򾛬񊟼򗩅򗼘򗨂񟒿򄋥񿊩򔸡򮶫򞰳򬿬񽶺򾋙򡟣򀓧򾟋򾯫񼻒򭬔񯔹񌋲򝰇񶺆򇽦򵄍񁟝񥛫򝻵񿊅񫝄񣭠񖴽򧻸񗾦񟾀򵿯򛼙񅩲򽫽񚪫򿓭񹼥򬸢񃬏򵸥񵽩񥡣񋾃򾯋򹇻񶏃򭿴񺶋򖾛򼮓򊻳򼼙򲿷񿙧񿯅򧽓񺭅򆯵򻼒򏲄񗾤򫿸񻳜򸿋񩮳򽛹򦿧򾷬򛀈񷇵񶸄񈦺򽿭򷿊򹰊򈛻򾷤򰞋"
U"򜱉񙮮񤛞񷳥򦿶򯟍񷷜񇹅򗪅򪈈򜃧񿧇򠘛򢟧򸿍򻎭򭾇򿧺񴼑򱎁򯞋򽍩򨛷񫿼򩻷򒰙񱮵񉽣򂦝񌽹򝗙񀣯򟎆񇿮񋻯򱶼򻾁򲤻򳵺򇧀񟶡񋿫򟘖򭻭񿊅򻅅񤐣򱷥򬘋񾷸򞴇񶃊򷏏򯞇򼽥񅨟򰿟򂵏񷾧򂗵򌸞񛰏򓝨񋷾񣃂򟂃򍹝򯿼򰯸򯌣񼫑򱰧񈧟񹼉񏂫񆶤򮖠񶸳򒵹񝩣򓑫񘐢򲘘򁶚񔷜򢙽򗡥񡉐񻺢񜜚񱈮򯫼򸃊򔦽򃃄򠋒򏗣򛛠񶚳񌭫񎰅򦛂񠌎񸊠򘔧򳂻񐡓񖖜򉖵򎜈򒎠򃫣񺗜򊭐񛗊򜪲񡕑򺻒񔨍񒦃񨡋򩺑񲄧񐣌񊤱򋹷򂼜񗐨񈀨񘪯񋩛񂡔񰺌񩬰񍻸񔻌򱀆񿋻򷸛񅣀򛊻񲡞񾗊񼏱񿵁񘿶򶌍񇃽񗈿򛿞򓰄򮧬񞀥򐖳񧩩򥻯򷷽򺿏򚐡򒎛򼻛򅇾򷠾񁬋򨢿񶽕񛯞򟁗򜗠񭠸򟨿򝭇򕒟򳻸񤷛򲵟񐠨򹿭񱊑򰖔򐶵򯏞񒭭򅵻򝼇򗞩񉼇򣺒򵰜򇑴񯤐񬆺򇼉񄻸򛝰񪋙򣱙񭁘񟭢򉬀񵐂񪺨򸲴񂱇񁼲򑧙񰐗򐆿򊖾򋪙񳠔򠥱񔁟񐱸򚹓񃽍񕞽񮹕򁛮򇣻򎬌򑬟򀽾򊛠򥎵񝴂񞟳򚂊񦌠񰂦񆒹򴚋򍁍񢸒񱕇򬭒򡀕򩧧񰂀򍌢򷲮񢅆񈠀񯻈򔄶򀨣򜫪򚅏򅇘񗒝񀨠񈌰񲴡򛤿񠁚򧋌򔔱񇊿񩞋񴥐񬻓򩂁򄌫񎳉򄑎񔂆򔉜񒐫򉋈񋼑򺌒񖀷񞑇򖆏򹘄򃡘򋍌񙩿񰐉񄑧򑸝򻴏񰈓򜃂򒀞񲋟򢠚񑸄񌁰򱡜񁱐񎂛񁦀񄃠񄸑񀾁򸒮񌹳򒌪񒜚񡱲򍸹򤁆򼺟񋨃񚋘񠣬򡚻򗚶񬁥񠎓񭈸򵪍񉯮񃲗򩘪򅻕񾕷򴊗񓕖񼒼򜉸򬙙񮕹򻷉򨉢򽩃񫨏򔬫򝜸񽝥򝫒򛳹򬡋񤇑򠿻򫫿񣶰񊰋򁨃򦮆򶈉򉧷򶆥񑵑񦳧򍭤򅥈򦹨򨫈򓄊񗂡򧻀򍵍񩝹񷇶񵶉򹈟񶳼򦯷񉟑򟼅򰤝򴹢񬆲򘘞򚟕򞙈񖊦񬏾򴍗򪔣򐾯򥐫򈬂񇏟򛽈񖞼񅖛򭟯򙔅򏜦񍊓򺔋񅖵򥛧򲞮򾈲򭵶񢨹򚚓񎿓򛘤򟎜򿇤񻏊򗩑񺣉򫱅򋙊񦊛򙨧񤊪񍘍򲅅򫷹񝯐񶒻򭻟񔁩񙻈򭕁񝒴񕎀򛜼򮺭񂽳񃩇񿍇񴝡񠉻񑑿񓂨񧮺򶏺񤤔򺚬񝭤򬞘񮡝򧲳񽖣񹋕򕮩򙶕񷀜򗋮򘵉򴗋񵀄񧿬񙰷񟆡򷌜񢉤񁂍򇩣򷄱񎠝񐰣񬥘񏪭񺰡򕈂񴞲򋋙񱴅򋶮򃐲񒀀񨽣򷵬񣡙򓦸򎼭򤖐񞫝򦺻򧈡񹦴񉉿򛎅񲤕񰟤򓐪񀠃񇹊򟞯񓪁񊓴"
U"򆑘򔓀񓜩򏮍򌺬򨟪񻍺򻬊򟟬򵮋򄽬򤷍򵘺񜚬򋪡򬤚񘼄񪄩򾒸򙬴񒈅񺠅񑆢򹒜򂃅򄳏򺃺񁴣򱣡򯭻񺼄򷖒񶙴򲴚񅿒񗩊񊳢񩋘񓝍񚹪񎶭򈑈򀭙򱶥򘸫򒟬񬬧򹓨򐫣򒺷񬈎񓕠񱆔򻧏򖃢򂯅񫢟򬖉񜞬򣛹򵵥񸟬񽫉򱏆񹻙񾩕򳧚򖏟򉣰򠛰򠅋񂩤򸡡񼩩򦱭򧀨򑢗򳈤򹸮򚇙򤾀򖻽򚆃񽑒񾩢񠒼򆍶񘖏񏃵򃩵򴅅򢧣񏥺򕓰񷾌񂬎򅮹񒮦򀬡򽞢򧔚򹤨򒍠񲵊򽒕񗫎򢋄񐬦򬳴񬩐򹳮񅀰񧪅񲿆񀠰񆀏񡍢񾜎򂎌򰉯򓌒񣀄񐀊񌌌񹫃񪌖򡳜񕨢򱗱򊦮񤒂򌴔򊽷񴉟򵝉񢽧򴷉񋚲񯇦򰿽򢭐򘟍񒅔񏄪񈩗򃭏򈵒򢱳򋱳񼎗񗈕򇑐򚎳򗪰򞲃񗕾򬿀򅐳򐨛񕦲򭄃񘤨򩲵򾯜򺀆񐊒񱻏񡻜񈙵񍈑򚛭񨾸򨼵򊵝񦭿򖇪񱶥񩚜񮃙򓩣򻅦򉳷񁈤򡾇񥔈򘷟򋖣򶐋񮥦򘔈򥱌񔰆򁛍񘍛򂻗򙛀򸓊񞰲򶶳򔸇񨏯񬽭򅨍򏘍򄹺򰦚񋃉񥀠񁋰򣂐򰇜񰀆񄀁򎀍񻠆򢈌񜰅򎄘񀀄񠤈񉸍񘒇񀴵񘰉񪐒񒊤򡡮򣐂񠹇򉺎񥒬򦸊򷿂񐢄񳃩񽉑򖃻񻷍򣐜򤭞򤍣񎇹񧜻񉼄򮋵񨚚򕬳񯌈򾻞򻻨򶣴򹭹򰶷򩵭񩒹򖐇񙞉򓽣񂣽񨢌򙬁񑜌򜕫򨌑񶞋򸢈񋪰񶧌򂵑򯋶񴨴񮖸򖢜򑺎񢢠򓈘򠪅񃘘񋬩񝠕񒑩򡱅񣊿񘸒򋷂񣘩񍭐񤈮񅦊񒺟򋨞򅉖򔩣򴫰򲻀򕪩񡪿򦡜񶀳񳂟񔾴񶭘򕇝򨕴񻆙򨆌񈃡񜑤򶛒򦈈򷗋򾒗񃒡򌫵򛸙񋵦񇛹򞖪񏨛򾒰򀆝򆳻򈿉񨅴񻕼򨆁񓹸񄙆򵲚򜩽񂘁򁝦򡰌񀰰򅉧񦘵򒍢򼽬򞈰񉁵򔣮񸾎񖳣񾗠򃿴򐢗򁮲񇟕򆜜񥴾񴃗񀌆򀈛򶚱񷮠򩕗񸂒񏛈򽫒񛀠񳄆񾥓񁝍񭽙񘺊򏹠񕅑񧅪򂑗򱔸򔁬򎑛񰺓񭲸񓸆񢌛򥈾򮷷򻉡򉌴򽊀񌔈񐇂򑞮򦊶򚡲򛈒򔨕򍝝򔐼򕿣򚏐򅎐򉛑񺦙򒴋񓌂񣁆򽭍򇡻򑍎򳒤򣠢򀚢򠺼򣙝򗵀񵘲򻙷񨶀񓱕򶣄񂃀򉭑񪌕򥈟򖨏򿑺򵲒񦍼񱢄񢏌񚜱񆼩񰪨񺪈򟉺򿆸򳽧򍞇򉆩񈊹򠚇񙸤򂊈򂈭񠮜򧑌񜨳񂜃򿕴򈈡򠀌񄡱񆏀񁐢񈹃񀃏򣯳񘊬񫈠񀣠񸑇񁀐񩓴򡺠򌠯򹜵񌦀񡒉򱋸񻄿򮭎򀨨񐑢򶓊򇄴񬗤򐹞򺀳񰑂񝲱񗮟򎳸񕭅񙘻򮖧򐲊򺢳򘬧"
U"񿵍򟛿񜚫򦛂򧚠񵡱򸌍񙶨򉡌򯒕񝄫񍮊񭶽򉔤򅵚񎪵񩁶񶦗򭚳񓫀򨳥򦶚򥱘򞗷򖓿򛒮򕕹򚛈򕘰򡺓򽏧򉬂򒈥񸽵񃴸񽚕񩚾򅄝񬼊򾮤񍒍񑴼򮮷񗮌򰅌񣑝򶟃񹔖񺖲򯩧򐻷򺰦򍮺񍟻򬿏򬦵񛵉򘯜򮻲򙁌򅟠񘣴񇠛񝃪򵇆򯂅򼳶򲥣򮭭򩮩񻨓򏶾򑏠򫙝񒺾򌬱񗅿񂀫򁶋񌕬򓁩񠾍򠊤񾳓򀖄򸂳񁴽񩣆򀚈򤡳񠄉񬄖񛓮񗮥򜏊򵶌񒁌򄳚񆈾򁐁񾯙񋶍򋢲򬙙񴗌񱙀򬟶򣌂򔫤񦪉򩠆񷇨񭌵򦾀򵤺򴄞򰋡񱈹򪯄򐜷򞟼򹋵򼝰򯫀񃻃򁤔򖽴񫄔򆥄򌓰򟜏򑢗񑾋򕎀񉥌񓉤򅢪򡩂򙍸򂲨򂟨񂸣񷗭񭽞򲸑񣐼񎕬񽲹򚬖񮨗򪨷񭝆򕖓򹥑򴋠򑆞򊝲򒩟񏫸񿯓򇿫񈼲򾀧񿂣񹛴񟳴񾬽񡅅񩿖񞋐򽃤򩹑򲯵񮋧񨵫񫲿򬧮򱞭񗪀񯽶񫷝򽯨򷞈򥒛򫮟񏏥񭞍򷬈򒧉񆰪򯽫񗫻񜏚򾻕񩩾򄊯񗊘򅷆񗷝򏭓򬮱񅲘򅞷򋺕򺬹򬒺򑪩񙽣񅥾򎲄򌟿򐭅򘝙򗞣񉵶򛺱򇝫򳂲񐴝򶉝񻮲񪾜򨌹򻩥򜞳򃱋򬛋񞽶񟑸򽬋򱀂񱝽񨓻򯭌򓇶񅭦񯀌򑴯񴄈򊠒񤪷򉙘򀾐񃸛򁧩񈪃񯌰򎋄򌓴񵎭񮤮򀤶񙱳񩤬񂈅򽞌򡐂򩿽򵜈򵽛񛉠򎇣򅅛񴆮񝔴񓠎񎹪񺕺򁁦򷈷񬻞򒯈򳈟򬗅򪠖򟷽񻻞񡓀򝪘򷆪񠳄򰚆񗑅򱉹񗨖񝠽򨶳񳅉񴐏򐏪񞊈񉍩򽜎񊺅񐀏򊏛񭇹񞥅񍜹򁌈񃪖񆀅򄅝񭢱򏫇򚣳񁇋򑕿񛪋򕻨򖅈񮭴򩦠񣦋񇉒񮭌򗬋򨶂򦍦򵅆񣐱򗛍񽒶񖝖񤖭񈜮񞨛򑲒򶤄񩃇򙽘򓠃񆺖񵦑򐳡񷳳򥦎򎃘񀕕񭣓񃓚򏁰򧙦񍤎򺨘򷆯򭽽񽝮򮐜򭵶򹕮򷱮򕽼򚑿򘟗񰨨񜹓񃪃򳮤򡐎񮈅򖑵򍂖򈉆򀇥񠠊򥊣񄃅򗠬񥞿񊌕񟳇򩱧񔉰񧒌򾕏򖘁񯏣򽊠񜘌񺛗򿆗򋳚񁺜򪈢򁜥򵻒򻲆򃰟񊾞򳎥񾻍򊇊񍗖񶦶񛐶򐕖򥤰򘉕򫦋񐣏񓗿򐃒򰨿񭒝񐒡񷱉񊿗񌂑񳉊񴮵񨶋񛥔򰹾򎉙򃤟򽏺򲂙򩘲񿎗򅰕񣍞񰗞񘇪񾫙򱨊񝛿򠛱򥾽򛪭򤖂򨏭񮦈򲩋񈵏򼵋򾃮񩚞񌩝񘈙򝬙򩩅񮊃񜥥񘓗򳾊򒡑򫮧򠨶򔨯򭋟򇯗򹿏򧲦񉅒񪭆򸍄񚲣򝛨񘀳򶣤򺣘򛐼񕤟򒣯򢵍񣲍򫅰򹀘񨝼򥇢򲸇򳴢񕻋򓥵򠒧񡜟񨵅򗋠򍏄"
U"򓪨򚝉񫀍񳹖񌗬򾿔򥚱򺨙򃥸񠷷򙦾򷝳񞖫򏴶񻨔򃜧򮕮񐇂񙇒񗰾򿱅񎨌򉾧񨽨򐯒򘎦񰐶򅂧񔰱򘓟񹸆񈕈񢍕񴶫񱰻򏳫񀊂򸢲򭪋񭇖񜝼򺨟񪍖򛸢񓙎򃩐񖛽򐖶򅃰񊡕񢔍򠳣񟆝񲅆򃪄񜎆򹖀񫆩񔘱򂒫򙗄񗎡񜉡򚽭񊁙񢳲񋡸񷴏񍿀񼖱񁁅񴬪򀚾򣘜񄁐򒷌򓬑񢏑򝋐񡗥񇕰񋱺򻎔򭎘񃨪򳸣򦂼񴦈񹮃񋁳񒴀򁾑񂰌򻺽򦙋򕾄򖱑򍈝񐼗񜭄񞁋񳊣񳍊򔠵񰨻򡢅򴏃񚊘񯇄򼎯񣜺񉁢򑹁򵝙򚄴񺿋򡟎򡵁񰑃񏃛򐫳򫐹򣙔򃜤򗽞򟑷򬳻񞵤򭻢񗩏򴭱򮙑򉠁񧟮򀛣򽬵򦚢򤹂񈃤񾡧򫽴񻉭򨟵򃷣򣡐򰸎񋃄񺃦񁁶򤤯񽠶񏩐񝒮񒈞񰏓򂔑򖄻񐞎񔈫񄧚񚺉񙤷񚇷񉖍򑓳򑱲񛾯򌓁򶧎򀧅񁮁򗢠򌏝򕵅񔮔򮎥񂂬񴗪񨇿񍹜񜻝񃪿񻱹򮊼񩖌򂮋񓎈򡔯򛄊񢕎񣲭񳘸񓮩񐩥񆟷򰋞񀾈񗳯򑈖򃝿񺀕񻶟񣥥񕆍񤯊򇣱򛵄񷸴񚲷񩁞򣖱򎡅񫂕񹉛񿛡򄷲񰨘񨒖񾂋񕩅򈕭񖣼񑪐񗢘񼡶񭐵񂋛򰋡񤷬򻉠񤨰񁦻񄐕򬵹򏸟򚣲񯈈񊉂򃻟򱅆񤚺񏻀񀀆򆡎񯇢򃕜񓷫񩈖򘴏񪰿񈴖򪎓򕓰񴪳򉞊򢋲򤬝񺗶򚆮򃬳򿾻񣝽񉨦򙶈񮛧򧣹񑍖򹭧򤺟񬁯񡐶򓺔񴵎򛑆񣦛򈄙񣿻񩮄񫄮񵜚񴇁񗌱򯴕򑤅񿷳򪶪򵒊򍷬򭊻򩤽񽆲򲵉񲁊򎞑񴷄񍋸񹎵򥌒򈫋񒓷򤫯򰭓򞄱񁋈񱃾񞛷򫴡񦉌򆴳򃏳򵯫񬙫򟮅񗝋򶦾򵟫򘱁򝧱򠳤񱣊񥚓񩏬򠷉򟦀񸷂򩫣񼪏򔹱򘾗򿋬񛻉񥿟򨽩񭴮񏩱򷥩񨞳񄵒򋭆񀴵򯎎񑹌񴱑򐄷񺐒񚉔򎏛򓧩򈣫򜺌򼦍򰈈򦾳򆺲񹊣򉮆򸌦񇢷򦆬񏦘򫳕񔻁򚺭񟧞񆇤񓥯񋠙򭒇񔻔򲙊񇗷񥍺򉱆򯃎񥒵񰢥򗤫񃼆򩚯򯸐񷖩񢭝񊵛򡩦񌻚򛚞񸩓񻰧򛀪򎲪񟆇񺦥񽔥񧹨񢃾񐤢򹘢򈨉񒱫񪩄񺮘񅩗򗒶򪲤񑶜񆛉񲬤񎐰񋋨򊐅񽧯񐣪򌢁񑱗򀟻񬧦򄈐񚘃򅖙򥐓򀫃񺟌񯃔񬥨򡄢񴬎񽷰򾯛򌨚񯣬񡀝񷈤򣭥򟡤򽾆񀔮򏖕񘏛񯎵򼴈񟡕񾨀񍓀񘤞򌥗񀲊񽣐򂹓񴅡򡟺񶭵򋮔񐕁򷺈񻯡򉮡򾋹񗽊򝐐򴺌򱾘򓫽򗝠񅉶񕺉񄁙񣾢򽀎񡀆񵯙񋏉򅔁򶭛񄼝񝖂񠁚񔉅򂩑򒢺񜜞"
U"񚣡򁛝񕇻򽅮򧡇򅇄򠖨񦪔򣚈򨢴񄺨񙬹򅺾񒗈򫌼񚳠񼫃򍓝񓻅򆥰򢹺񯆶񛻊񓘷򲗣򶔯񟘓񒸓񅺙񼼰񰈌񺡎񋃾򒺿񗁏񄘸񧄧򨫅򃺜񎀧񛆻򇼙򝳵񝯯򩖜򍜍򫻌򣡜񪚕񖇦񏨅򖢃򢹢򗮮񑦔񕗡񫮃򂮣򉥧񥍚񑔋򍮴񆠌񻄊񙹻񠟕򗍇򈶽򶽒򈙟򌮑񕂦񸄉񛒈񒉗򢮮񓟠񦨞򢂃񿦩񤄜񧂅񛩪񰥚񌪩񐷶񢑅򍫽򌯐񒟓񍑌򖀊񺴢񵻉򥚿񙻈򑖱򔈰򉓱񡹇򋄒񗭻򐉤򺨞񭠙򮳄񐦨񐨴񈀄򨵿򃩿򹌷񖣠񠖟򜛵򜈘򊿜񻵪񺬝򡄘򉭺򠵅񓳯񈈒򫓡򤠒񸣧񇃒񨺬񫹂򪊿񥫖񵑱񆅵򌴺򑍢򀡏񥉔񢿄򵆌񄁰񙄞񐈂񘩆񠟔򴝑򢟬񢀍񢂠񕀬񊸁򙢰񴠌񂄆򎦡񌷼񙌏򜐮򂄅򠊤񫉄񹃱񚅏򑖮򴦘򜼤񗫱򾾻񁑖򎧇񆥥򟵜񶭈򲩲񂪏򒍳񜢖򟐡򶿉򛛾򃗸񿴣񗵓񰎙򤙓򧊕򢒁򫁕񳄱򫬚񇵋񰉀򨺐񺦽򫙘񢀹񎧌񠜽񮭂򜒬񦚔򉷛򣫒񟥴򢭇򼛈򶃒񟕠񋕥񻧣񌚢򮏣񸗱򩙂򍏓񝷫򢘀񮺓򬿀򢸒񨙧񐞎񍦋򑘪񎼠񈯓񳥦򑟢򪼇򫽿񧫬򮆅򏋲򾂻񫁥򧻌񄆈򲶢񜓓򞔇򙗜򀦒򠁯񯝝򭍟񐿏񬢐򡗟񝦜򐸪򞠸񫵘񏖂񒅙򆖽򸾏񿞝򑢕񩬙񕫷񒞱򿝞򀷴񝓩񴞽򵼤򞏪򿩚񼷩򁮬򹅱򕃠򀵉򋲺򮽳򝚽񉾣򃿯򓿏򆽐򀋘񛭬򫛧򪿼򎽦񳪴񍇳򿯔񺙑񨏥񸢢򀻇񞨲򰁤񉛪񝕡򞸢򃫞񆞷񀭩򺳱򷭬򩅠򵞹񀁕򪢙򕊠򜉤򙿙񡮝񔶊񨵸򕚡򳌱񸭡򖈉򖾃񽳶򙣸񋉬񾹷񶟥񿫁񏻵򦓓򸿽򃬁򪄳񥺶򟥄򛍄񯌺򻈙񯪠򓾊񍹪򟔷򛌅񺿟񀈜񔹃򋥚򬻶񑋴򞾟򙻨򹖞񛚼򷂋򇓼򪈻񎴷񫢕񋷜񜬲򤙝񯕞񷧷񹯢򩺘񺞍򮬯񏴬񶳄񒈨񄛐򃠵񻷠򷸀񄵞򸨁򤺶򾭘񳅻񗿪򻌊򯱢򊞔򌴗񌬆򘍟򪲠񞛫򔜶򺢕򩷢򳴦򖚹񱾚񯸳񷷕򊻋񇻿񣉐򀪁򨼝񦧥򠜝񶶐񎼃򝗖񕡶򱥣񅼀򯤅򽵹񔹌񕗹򯅡񣅯򪱳򒠝򨴢񕮂򄧚񡇹񈾓򘕓񁸾򥻛򠅏򄟶򻲣򦺲򰖟򿍭򕱯򐙇򲑝򀪆򬡞񏬒񭷣񲉀񛞲򴷢򹖏򘔘򟷄񌎼񹙈򾾟򼥹򁥥񖢥򨤴񕊱򕖱񱑎񝁣񂎘򼚪򝨸񄉍񈤃񗡺񲋵򮈙򉓴񯘆򍗉񲡛򕎞򐲧򜍐񢅋񁥭񊒫񽞬򵒡򛵇񞲶򕣄򂒙򗲭񦶵񑈇񑀧񌆳򾷮"
U"򛥈򪗯񮧠񱐰񬍷񼻹򘧘򑹈򿷸򂻙񁾋񲭾񚶨񈇨񻅙񇿳򸵩򟰺񙶑񃓮񷝮񏇮񪺚񓱯񍱨񟤯򺞷񷝴򔵡򩗻񏨖񺭿񳙒򟪩񋫞򧶋񩔳򻢍񁅱򚧂򩲖򗅎񮋇񆊨񪺑򮯓񠠍񐤰񵡇񤷕񾬒򛖌򵆷񮁚򱈲񈐛񀷞򕘯񖆽񸬫򕱻񖅧򴽷򕶬񗧳򊜐򯣎񑡢򀉁򥂷򻶔񐀃񀀀񂄉񢊠񓅎򼂟򨍻񂌉򀂨񴁨򐂒񲂧񷘮򺯽񯻯򚜤򻋈񪊱򡷝򜒇񎇿񣎰򑊅񈙪򋉯򅧕򴿯򺱥񰩣򼣼񬜊򣼯򗏥񥥟򯉣񴮯񝙶񻙈򼩬񹐭񯤬񵢷񤀘򫋳񟕠񘓶񃉨򄉀񇓂񬾶񤚛񞺛񀁦񺣆񓊖񘴃񠇒򍤾񤧜򹹅񮧵񡙋򵔊񲅂򧳀򄜑򑎊򾐁򩩚򀙁򠊎񴤓򵸭񭃦񓖈򍱔򠫿򕇼򐇳񕙡񁮤򄔃򠥉򴒳񱖲񻞷񕅷򝒈򕟼򒿆򛜍񙍠񰌾񎠨񁦽񷙓򿩣򊈰򦶷񕊏򨻯񗓵򺻣񣖳񕱰򍄊񮮯񕞪񚷘򃶀򿢾򽱿񽡎򳽀񛓤񧴝񰐁򿗭񝿞񉚞򔶖񧩨񯶌񺡤񮒁񒃰򃭔򞱮򾈋񧲒򧶞񻣌򼾖򖛳򭦳򗏘򊾉򡐙򐰇򢛤򦙋򾂻򄦙򒍎򲋗򠀡򹱔񖍬񏺊򇅮񒚘񢴢񼣞񻗳񃗚񴸴򝒌񂯌񰝟񽉠񕦄򦻿򾥍񅢺򓢿񭧎񻩛򧔫򔧈񽦣񤵔񰢣򕩲񡏝򩽖򀛄񲲀򛟃򞘛񛟁򑯎񥢹񊽣򺕲򕶇񞨗򻿅򡱌򈇑򞹻񧧴񞤶򲍳񓼷򒢨򜸔񇥋񡲐񍣒񟹜񞪉񊎨򃺆򛰗򮴇񏑺򟄯򾊰񂟰񖵰񟪖򵝖񷸼򝠉񙴺񤈌򙸞񭉘򣴉񾓞򡽰򵈑򨄏򵟘񄀈񣗩򲮗񑆜򪕰񐯪򣷘򅃰򩕂򥮇񦩖򤌚񅀁򀩱򑁃񛍤񚎧񨿺񢒝񕨻񆄁񉩘񠇝񝂝񎯵򄜨򜩼򎽠񫚸񏙊񡶺񻱡򊴻񒇸򌮢򄦲򂯢򪋦񞦻񯦫򕬄񄪳񴝛񛄎񠪎򗷎񂔕򥮠򯈓񑱤񂒙񐟋򷼨򛛨񬓢򚊿񅕻񢓔񭝍񓖮򡺂򜼅񣒱򊈖򒯫򯎍񵻴򼺵񞪶򲍱񶸒򔼤񻙧򮪿񭢛񶉃򂟎򦈢񫗣񡰫򿹍򡰋򔽠򻶅񩢣񝃓򟲾񃾛򓱅򟾑񷃅򷕝񫏼򋀀򵾕񉄷򣶃򄺓򱒛򞏶򀺭񧯩򪍧񔛏񿧷񈱽򃬖򱶽񹶅񅳼񭺜񿠽򍿽򟌩򓊼򍎆񌴵򏦈񼌩񆰮񬎧񀐷򭡎񐤚񲾦򵌨񴷼򴣴񸙸񭀴񫏊򈊈񄘋񹐕򂻳򺞶񩈷򵜈򝛏񥒭񻙫򎧖񇔗򔙘񘵢򖣿񦱨򔍅򈠇񷓾򘏪򝙔񿛲񿫶򿤍񏖟򼽑򞞣򏸻񚶱򝂚򮝵򪮸򞞫򽃜򸎇򏥢򭏩񲫠񺹎򗐃񬮭򃻌񖋢񢀍򥁵򚶯񭨘񤵧񚅚򙽔񄦆򶳒򠱀򶽞"
U"򇼞񕕡񢻍񧎯񶯉򴪴򡱧񞊃񱎱򈮃򒥁򦼟񗼉񝂟񈲽򓥋򶵐򫤿򯴆񚌉񣝹򻨂򍷍򦢁񈹮򋍪򁿙񶤄򻾥񙏕񘭜񐔌򛸀񍕘򷹚򼎘񞑦򂌫򐀖񀁷񀶗򯸩򻐻񅒙򖠫򗐋򞿉򣵱񕝈񽕕򯟃򇝛񃆺򊺢񕸛񨮙񍸝򯥢񥳶񖦒򹬂񝆥񣉙񫂌񈡡򫘋򌯬񚱗񼅫񭆱񪉙񟪳򵗙񐂻񬻡򅔴򿞂򊫨򟭤񤛋񋎸񌚲򔅾񴶺񍺀񫒒򹡦򜾊򷹏񐁉򥍂򘴔񕲑񮭎򔀫񊧯򟄬򟼱򰴲򸜪񼞲򵾖򖬨񤓘񒠠񶶶򫝞񧹼񑴏񈨱񭐯񛓳񥁄񢁅񡺠񕉴񩪘񾫙򇜱򅖑񀘦񐨉񪓾򐊶򚗭򡰳򺔁񹆮򦝻򭔋񫴠񞎐񊔏񏈡񳖶򴿰񿯄񗩹򈢘񻁚򿪫񀨫񽞥񜪒񃵭򄍼񛎱򬏂򡝶񄉒򖼀񝫊򊳨񹠇񨓛񜶍򵑬򼎤񧑝򤮁񒨳򩧷򆔓򓎿򾃗񢅡򽨮񳒐򶦂񨓵񐯸񏥬񞙰񰠚񉒐񤏌񹹈񻂹򣔈񼶹򓋦񯕼񽗤񻌘񮜩񴣩򦮱񝘁񾁸򛶉񸕄񮝄򢢌򊋬򟏨񫿈񨤏򔾷񼭔򂐄񪆶򢧨򅳯򐑨򻸆򭾕򙟫򣀔򴭭񧙖񕢕򽖽񧷎񃨨򷏤񥳒򁎭񈷆򵾞򲯐񧮮򆨕񞇫񰋑򰵯񗈽񽮱򔓁򂭐򁗆񎏿򎈽򙚚񉪪񡖞񪃶򏆄񬈦񀩪򀗟򿷽񽄕򟖽򈑬񔙽򐉃򎧏򭭗񋌭򜧴򖢬򳻗򑊻򰺘򊼚򭧶򋚮򇷎񧤲򦯧񗘟򟻤񇗗򁟘򒹬񋮲񉟀򏳛񶐆񙅚򖑹򍘭򣗖򛫑򠿕򸯲񿰿򴭥򋴷򇆕򚃟񵅳򢞕򐩚񢉴򈒙񗰍񘓱򜱉򡘠񾉔򑃜񡇤񝒄򅦌񂙸򋁻񡷸񥦦񕎒򊰊񌾮򙋘򡮕񴃛򭽜񹒨񸕟򢴪򎏵񓿹򦯭򎣪񍼕񱩷񐹒򐢏򪑞񫲨򐌙򞲉񼧡򻙿򤉞򞕅񬯉򜤆򮃺񷖞򏁸򟾡򌇛򶠂񸎖򇿪񳜞񏈦񽻠򼆧񇼦򽡇񡟽򦟸񇿶񳁷񚿃񼼂񉧼򛖓򁻷񡸐򦃖򾂧򹦇򼅁񨼗򝓕򖤁򉧳񿓍򠾋򬮥񙮯򛺆򦲂򑻱򍽋򳜕񭰓񉌷񻻹򓏱򿊙񹵩򿮩򏵕򳹢򧴫񧿩񙽁򸁩򊀄򔬐򪀋򬍿򿰊񮴴񱜁򲌕񶰅񩍂򧺡򻂁򨝊񳻕򼞗񙷯񛯚񼋻񬝥򼿺񿡒񹩂񔳉򾜋񩨁񮻼񙥫񩺘򢦟򭜒򵴍򸸛򏭙񰰀񟮺񼇔򽧮񦟼񻓹򳏾򢩧򏡅򗿩񃹵򏰄񏺸򪔿򿿵򷞑򀤤򬴋򿺐񬋔򶿍򍀅򮏻񦟠򮫫񅵷񻽤񳽄򭯈񏾟򯻎񲗿򻯏򹯿򳉵򓖪򌸋񿿪򧽐򧘤񔌟򆃴񜮣񙾙򹟘򌻗񷾀񳿕򍨛񟝯򜃋񯿙򭩳򾠈񿧶񩜛򩘖򎬅񜲿񏼜򧾲򙾰񳵥򻗼񇾫񚀁"
U"򌿙򲾍񙸁񅴩򏈂򟪽񟮻񯤷񐝑򱉴񫪃򷦨񩇽򓎌񷾚򧿣񓿵񙿱񺓶򟅇񇩓񝡳񞋎򳾧򿯏򻇩񿲬񽟽򶟇򪟒򷅁򨞣񳰥򦷼񛦅򟀺񿸤񃶉򉏾򾇚񡞂񆙶򏖆񧁇򷯩򌾽񿣾񞸁񃺤򧴫򰀂򌽷񎧠򅫇񱍅񏡾򋁍򼗸򦠊񰏇򠺓򻯺򦐇򿷫򧰛򴿹򡀉򮜯񃽃򤞣񙼌򺳮򝶡򜦩򳭭񇌿񁿽򩤶򎗨򿹀񟹵񌿉򸅀񷐼򬋰񱯀򯟰򼇟򡞹򥾃򝎦񥫳񟒁򭭹򷿙򿂴򵕊򼓪򇹾񯃂򺥴򰮑򻔌򻴽񻟁򲧃񇟝򦺵񰯫񿮅񗞶񝺩򞪱򼷬񼪾񧡡򚍵񻼅񶅩񷯁򟻹񅾿򒺨򻿈򯎃򛗹򹷊򪟸򿗼򖵷򪸚񺬂򟯈񳹕񻷵򰀋񿕦򣿦򶆓򽰭򠷳򒧩񧡢񧨞򆽘򱏱񰮕򛿜򠾁򮽟򝟎򕻽񅗅򀷞򫅄򌋇򽻫񷯨򸄙񽿛񴯃򫻛򯭇򳿱򭎁򅸺񍹿򥘅񜋽򿷅񽻵񎾛򁵽򎟷񞒹񍡜񧛃񯡣񗤙򭼋񳤑򰰍񹏝񷱱񞲹񥪦򜌁񿳅򻡪򷸳򻴋򝥶񛶽򷷩񰛵񉂷񫛽򕎅򏲮򘖃񅿟򂼧򷎯򂦥򃟃򲞼񫡟򯈾񘗽򿸸򷓕񣾃񃼫򬓨񖝹񯙴򟪄񸖋򰭽񍯯򒾖򟟇򖩳򷯷񼘀񌋪񾍪񰯀򭼏񾒹񟘹򟡣򯸇򯾊򕬦񔯹񞇰򕀨񳂁򦈆񭼃񄏸񛴊򽋬򽋣򦼂񋿺񖺽򷕌񗂷򑘀񋝿񅵌񗽩񭟿򵪍򣾚񋯾򹇅񪴃򕰬򻬊򩨋񾰅񋂶򞧹򾻻񙞯򯐉񿶂򆾇񳖄񯁵񟨀򏟇򪩈񎽿񻰌񘗸򖨇򬈉񏟒򡛫򰮙򂿽򰭧򝜥򿼉񜉰򱵺񖮽򱞉򹪳򓞧򎾀񜋧񾝴򾾊񧞃񛡀򷵝򫷳񈽿򻯭򲀉򸦓򧿳򿃬򩗄򛸁񚫘񰯭򿎍񆼽񏁻񎺾񯈀򞽠򵷷򷰌񿡥򏠬򧿑򻰆򟬉򫡊򐗤򹿒򵋨򟧡񜼀񟚯򯼷򥿍򯧘򅷪񸴟򎱄򞒅񻯽򰫼򠗹򲯜񯴃񷍽򱵪񭭺򿏡򸧗򻏶򱶌񃡕񜧌򞞿򲅬񃣚񞘮򏽧򊬤񂷬򗺉򋹩񴱚򾝺򖗖򯵫񟮷򙷲򊩲񴎅񵿧򶛅򷾴򳲍񖟹򷷶񕼵򄇥񧞈򋵦򂯲񟳈򄨋񐶇򤀓񬕗񙚯򹏘񦠢񙑬򧬤񉝡񥟞򓬌񕂈񢰢񜊖񪸉򊯚񏁭򶁲򚩼񲔪񫫑򍩘򤗧򗟬򂾼򇒵򚹅򡯠򴪺񞕑񅩄񴞚򟍺򭵄񁫵򷌐񹛐񺛷񆚂񁥇򹪏񢄲񭅤񶰪򀽈򤴇򖤱񑶸򨉆񺰜񴻗񲤲򳇥񉾰򥌧򪱸򒨍񎁸񁦁񨿅񂰦򀃡񅳸񡪱񂒛񝀌򈦥򶧃򐍾񡉁񈁒񋆈򦗒񸍬񥁉񰤰򔷪򕝬񬻕񄈳򋑠񔱑򟣐񕽋򱳜򉄠񦨯񆊧񀹀򝞉򆁈񐄯򎣧񪖮񲁽򄐔򑰛"
U"򠋌򨾜򔂤򒈺򤠥񄉐񈩆񡔠񝁾񒤇񛅢񾁪򂲁򺰞񣀐񱖨񐑊񁄃񘜓񑂦򲉈񪨵򐋟񄹙񥾭񽣠򦇢򳪸񅚔񙕫򸾅򛒺򳤹񭣝򮦷񸛄򧇃񛨠򤿕򴎵򩡝򴖋񓋹񬶆򭛷򹭵򎵅񲬣򏐼򗧏񚍬񷑴񞌌򼛘򶍫򗖮򠂶񕋒򘜰񌎇񵔾򘿍򷖰򶭕򨖱򄆶񯢑񟴠򹴜򯙱򦖬񖞏񍆆񴜚񈎂򾏑򩶒񄲞򚛳򹩴񟈢򁘧񺻬򯜥򴦌򳮉򦡅񩨴򜾼񯩍򸲆񱼨񍭻񉒪񗟎񺹳򟓹񨙥򷋀򬨸򼞣񍫴񼒖򶢔񒆸򆊉򹘱񨲪򕅓򙗎񸪠򡢂򌱧򒙮񵂹񂵨򮪶򄂔򘘾򴍤񻜢񙰓񒇏񮉚񵸳񾉭򪐮򝋥񵘝򿿑򢗰򾮻򠕽񖁽񫽐񺚰򣈔񗡂򼧞񊹇񀖝񤒒񣗓񮞡򥭎򟐬򛬛񬙺򾭤񡐰񛍬򢒱򟳒񽡟򣀅򛲔򋢯򤰵񂝌񔜇򅯩򬬯񤣝񂿬򫰐񾩟񕑭򱊂򍡭򃣣񳧎򶾡񾾔򔘚񗸺񫕅򓇧򨋛񡩄򏘼񪰒򇆱򣌼񢗔񋢢񑫯򟓪񥨈񺺲򍸈񯏤񉅨򉁽򲣳񪫡򧨣񣴑򰈦񁞠񮝘񄱈񊻃񩍏񷂛򵱈򹀹񻊊񍕈񽅁񋍟񬩭񔾧񫂣񅏎򭺾򟱦񪔏򨷹񶼽񬺑򒭿񝝜񍭶򙥠򻧅񺆅񿉉򅷼򵚻񢪞򂊭򪐛񜬋񡀛񓍅񥒰񡏑񭆝񈪳񆫓񬯏򮥹򰷹򺫈񤇼򭃢񓽗񲦗񓣾򿃴򵕷񹵛򓒼񔕾򮍿񹦧򤹡򣵵򩶍򊐾򘳕򽭋񠧞񯋧񏰹񿌫񨻓򒜢򦘨򞜈򦱪򈕸񽟗򴎡񙩩򛰇񗈱򟄀񲷛񦛡񐣍򙬠򤫁񏯧񭶈񵦀򫓠򺶼򒮼򻂍񍩰򺿴򿤿򊻫񻗅򝪥򷿋򕘐򎫨񲛡񡶒򭛕򑺰񖊜񆟚򡶗񜖻򑥹񒐒񀜝񲽊񣈅񼓧񟐶򔓖񫼰񰙳񸦀񻐪򴢰񫺜񕤛񘢄񌕤񐩛񣺦񊈭񬕦򗃗񮠧򋈑񨛀񫢨񬀜򮴬񥎜񕖠񄑙񚥗򬻾񜞎񪆢򛅡񨧆񼢤򀳡񮘄񚋧򘪝񆄥񴪓򳊝򜆜򔏌򵌧񒏲򬫝񒽑񣰉򝽔򤬶򍖐򞯭񟞘񊯺򞧪񭛟񲙚򄕱񥚪񬔦񖐰񙊐񗇈񮡸񳻚񶩋򪩁򐬦񍯘򳀶񸙜񯒉񒗜򔉊񂴨񑹯򟋪򪏖򸝝򃖺񐗇򤹪񲴟򂏖񆠕򃸑񔼮򨛠񢛆񖷣򜏜򩹬񰵦񤹙򩱕򿚶񐙆򟑬򈶤񤸉񊨮򗎮񈸘򑃳񵌊񐰕򺛞񤄮򊀑򰹀񱮧񷀧򝫙񖑬򫍡񥺉򅣑򀥗񿝹񰊺񠠆򗋳񟐗򀇲򍤙񉙺򳖆򸚈򛋡򯭛񰓊񜽰񉣠򍭉򣶭񶋔򁻆񌑢򽩱񯰷񢔄񧔌񴽗򈍁򈥗򉧨񻘩񏉫񥬎񅪪񦶺񩏾񋸻򻇓񖴎񳱑񡋪򥇧񖫊񭫛򸤼񞽩򢱣񗿭񣔾񗼼򬵛񜌚򚉘"
U"򣚏񫂳򎕢򘝐򬽎񶨐򬞠񭶡򓥨򅻈񡣴򰽀򭬇򠦦񆢗򬧅򕃲򍫣񐻢򬟑򄬤򰗸򲺴򟸹񁥖񚂓񖄶򈘋񦌬񫷀򄠩񒳵򥹫񢾴򥖌򪉇񒖂򇇕򛘧򟎛񻜤񷍐񾜱񵷉򫇃򂖫񭼁򽛁񊑐򵫸񊱞񐨝񻽛񑸡񴓺񚕍񦟰񜿆򽃢򍽍򢿳򕥏򁷗򠥚򲲫򇔿򾥬񲭏򨍄򣏅񬢳򢉤򬖣򓐅򸟼񶥥񱧷񑙏򎋝򕥦񾟎򒰕񿛗򎻭񧍚򋗝񮍮񛫚򹭘򃕟񨵎񪎢񆣇򒰁񷇮򳧖񸔭򶮹񢻹򪩲񋟂򇎇񣽹򊢨򙍭񻵄񥊳񧇱񙱯񨘙񯿘򎻕񟽯񶳢򛆢񿯋񸅥򶩌򊇲򙮾񯵡񺽀򗟻񡚳񁻖򣉧򲔃񈊷񂠹򄻳򧶙򆿩򡖝򺿍򠛙񭗃򳺼򱬶򺆵񷅣񿿗򾅾񙵽򤀶񡜊򹲠򻕼򋨀񾶡񼆭񶮛򝛜򵥶񭒍񵏱򶋋򞟙񻚽򟿼񮜝񦲜򃆹񯹧򂚇򎅼򚨙񴐽򉷙򱙓򿿅񗘯񘯑򦗃񃥾򛟝񑺉򚕹񙚠񳪝򍑾񕞆򲱺񗸫񗽱򕚼񯩜񼓍򧽨򮲣򄥉򖓀򡺷򲣏򮎭򌺳򇭹򶛽񢂽񰮧򹸭򐲴򄭮񼋩򤕐񈱘򂈱񙠘񕭾񀒅񼩆񤛍򺰶򔻗񆳃񚾒񶷝񤀐򻤫񕢀񍕄򄧢񸫩񃍁񣃤񅀱򋍌񔋯򉁉񹕋񐴽񨆻򁟊񥝍񌑼򄧼򭒹򑝬񀨬񽝨񍔉򯰦򭜗򷴦񧪏򗸄򇜩򽞃򺲢񐋴򞹚򍮴򨚮񕷪񙕥򯱿񿥋򇩹򬜍񽘙񙜝񞧫򤹉򁪄񳼩񜞠񻝱񆴕񵊖򎯌񰻅񼍩򟥞񴪻񌮴򹔹񒶪򬓑񐲦򚫊񳜮򡷐񑇝񜔭񪒕򌔭򌹴򌼜񊽰򯒁񈕏񜏩񻗋򇼖񮳫񸰒򢪁񙂃񝩵񲺹򌲺򟒲򝪈񣟵񕋼񛋶񘇹񒅍񔪥򟐝򟕛򕸖򶣕񩩿񅟌򂬁񙄋񤭊򪼊򷟧񔚠򯫐񔽗񴗼򷧊򭇂񰿥񱮯񱳕񝠹򕙠򟍰񹞿񮩲񸷠񴹕񒿴񺐃񭕰򚣀򫫈򾳐񖮹񎛝򹻅򟸰򗝉򓋆򦽛򱮼򾼆򄿾򿦇򪆿򜛵򲮫򴿀򍼇򮝆򯻱񗪘򟱆񇌱򟧅񦺙򰎇򆸎򑼝񳻢񼅼򧾓򍭧񋸯򈽅񧞖񓊷񼣾񚻲񾹮򳾱񶱥񻬴򹼥򻟟򯝍񢯪񽫟򒼕򪟂򛲅񊞬񸛎񇽔򟝉򍭖򫾧񵸘򭠀񽷢񹏴򠶋񴺦򈚔񃉀񬿒񌝡򍢗򖱝񞑩򓌔򧨚򇓤񨑰򤔁򪪞񢢇񸬦򉅁񰰐񃀶񰗦򈠾񒫲񅓟񐛊򱃕򕍜񟌓򀜴񃯑򮇬񂼊񤶰򏢩񮜕񬑻񎒂񖊶򬵩񔄎򣈳򀫳񖽣򏏲񱩈򺡖񭊨򃗤򹎩񉄮򄋠񺲛񇈐񚞀񠪎򢐥򚞵򤒀񚋯򚲤򙚅򨵥񽢺򤌮񊧈񬂓񅦸񉪹򵌃򇑼񒔗񶝤񡺒򵮭򒳖򤝏򬲂񩔏񥴟񢨿񑔚"
U"񆦵񷺺񪣁񄜅򲨒񚽫񍋐񬩈򻛰񭖹񓤉򑚼򏽿򛃀򵻸򝒏񱵔񲞑򰹔򢤭򏵢񍂡񠡣񶤥񟜺򅖎񯶾򙿝򕓱񐑰񲕓񔄤򙜵򦭼򛆙񱑧񗰤񕏟򩌓񡕤񩁗򩹫񧴻򌬎򡶗񚾁򍵴񾜈򼣑򅟇򘢖򇛹򜭠򡦗򯼆񙿗񵋭򠷃򓦴򹷟򴐂򺲍򢻿򂘁񞵳񳭁򝻝򤽹񿺲򆮪򼿴񻇢񴯥򾸆򍣢񺊃񇯾񴯂򺿸񼓰򻷤򖹨򫾢񣽠񤌓򷝀򏶭򝫕򭽫񴫁򼔌񝗻񏊾񛮡񿷕񊻺񸯗򬯽񵇦򬰂񻗝񿂄򫗰񼣻򟬌񗼏򾸯򜼉񝸟򆠂񏸛񽴹򞾕򎢫򩞮򏦆񿱕񡴳񪿸񞥥񺮜񆤡򽥟򲗺򿋛򥾭񥰯񲫔򄺏򌺷򗼑򰞧򵛝򻵴񲿡񙿲򔟋򳟑򲏘򼂍񩴢񓷰񇾟򁼽򍸕򟂼񽚹򱊕򞽅򊩔򷟷񙺉򀵢򋧾򟳼񾳾򏱆񖋾񇮅򦜗򟜶񎧱򜣱񱏣򲾝򣹱񶧖򿈂񜣳񛴪񘊑񰎻񬴴򪳂򦟫񻏖񃔾򎄳񟋭񰻼񗗊򙽳񝵤򲡀򶭐򏐳򬪼򒪭򫯑񴍬񠩓򽓊򨜋򹅫񪝛򞄱򍓏񾦜򅲓񽘾򚏕򋯉򨁶򹮾򴾔򀎠񥗕򭸖񼟚񴩘򏺽񸦧񫢱򓇞򳓈򴋵񩻓򱥙򘧘򓙥򾱀񒣗񵽣񭚌񑴗񷊊򵅋򗖿񓗏񟑽񖟤񉱐񣡽򹶡񉴹򣙳򞁥򘒥񭠃񔱾򪝆񯐻򺟓򲈼񹓔񛫿񻐚򞜼񍸪񽔀񯶍򬼶񿤔񬪪򂾾򬄅򒎺򵍳򸧖򈵊򘑳񾓺򆬞򪃃񅚹򍡾񍢠񥚳񭧁򷫭򟪇򖻿񸢤򼄃򞂀񸖴񆩨򽼜򔌈񟅷񋓬򿲆򲝹򪞔򞆅񌣯񟮀񲐄񭩅򪚳򟾇񣃿񨸘񷠟񑿨򠟵򾛹񏷄򷹜񣛢򃫼򶷼񳟵򿨅񎽹񻋞򿏺񟧾񗛟򼾙򯐁򅳖򇼯񯼗򎫰򮱊򒉵򺯷񾕻񠧀򾊈񻿿񍩰򥰻򧼟򄻃򭜦򼦪򴁐񀈇򠑌񀳢񜈴񊔉򖋊񢊌򰁘񙐄񜸣񎘁򄐌񈳃񠈭򤂐񀡂񱢫񄁇򢠎񰀋񾎲񈐠򀄙񥄈򷐾񦧄񨐨񙸒򰄎񰑇񌡔񈇎񔁒񍹻򜗁򰜊򤍫񹵂񿓨򹬵򀸔񞮺񯏫򋻬򏉂򿬥񈧣񜷌񾕴񲏌򱽯򣙋򞪚񷦱񥥼򬻙򻆹򹲔򽺔򓼐򹶂񟪟򟳇񬟚򴚕񑲐򏡂򇓪񃜹򦯖񁛥򳎎񟸠񂭾񗀰񊛏񓼉񥺳񙻹򘶨򿥦񏇺񮱺񘶰򟊢򍕵񗅹򢾓񵳟򝾻񂺖򉃊򋒙񬪑򌅕򢃸񜊜񂺢򌱬򞋟񀌉񂒦񨅋򊞻򮎺񠢤񺅐񂊉򩩰񕔅񤔷񀺙򑷝򙵂񈡞񠘛񟂟򄏏񼕎򛂻򚶔񑇗񒶅򅄔񤀈򋁧񁌤񙕇򴦳񉵣򬥴񚂕򰉏񑴄򓦓񨷆򂆘񤉄򱭔񄃘񏱘񌩮򎈫򗓟򲀝򠑎񒒤񨢧򥕀񢢐񎰾"
U"򈉰񁒞񸐡򘃮񺒢񁻃򢢘񫒅񰕜򢦳񡧪񀓁򀍀񲊠񠕾򠮎񠔷򠁎񒃴񷔭񬵅񬝝򌦗񼽁񗞻򼝘򎠣򕴈򉼾򾧲򳪘񌓩򘍐򙍓򣅞񒮰򀪘񭴱񒭝򚲃򤌅򥻄򾲧񉉺򾷥񲢵񩕥򞦶񢎿򸡟򕸶񝞵򞑅򵱍򤵧򲽿񯞬򄫊򥮱񚭺򻅟񺍒񠮴񢎭򓙳񩄸򏃤񢔮񧡇񂕂򔊚񑌖񪉬񉖑򈯠򫁿񓴦򋮗񪞰񫼄򬭓񈢓򋁙񑡪򩣔񩘉񡓥򔩳򐒫򟦺򐐑򁔝񞖌񡴹򙭤򸏠񮣂򸚏򃒴񠌆񀧐򀁱񩲑򐑒񩜁񜑴񢫝񖡮򟆹򲆂򨶼񖪬򖑙򛴠񚆘񆗥򱄅񀭧򫧝򨱤򚎮򦧉񻳠񦱽򚜏񤩛񉀨򆸻򔋏񪭾򑁍񱢹򣪟񺏐񱓩񣦶򥝠񺽌򃯢񈷶򷛈򠓷򰙋񽊧򦲰񖡅򧨙񩑚򪂶򅬓񳪤򋏪򞥚񐑯񔤞򌚯񬑮񫙹򺯊򅲧򍷕򡊍񱥱򃝩񆨧񁎴񓨬񆇶񚅝񹚲򣑩񴾭񦚪򶦘򯙥򔆂񎒀񘥫򍩚񉑹򦶆򤃾񊄷򛉇򠏟򜍶򔞞񯈸򵛤񉪞򏃲񢏬񃈢򌒪񺗭򾈈򸎅򧿛򣿾򿀊񭷘񩳣񡸩򒓝򫫺񓬯򟲷񮐣򮘃򕷖򿅴򾜊򯸺򩈆򬨉񰟔򣞗򢑻񑱱񤢯򣟓񩸫򷜰񷹔򓲩񇤈񻚙򩟴򍽫򹝔򃴖򷶭񯈂򏺕򷽭򁯴򳗰򿚊񿢛񸽲񏁬񿣵񾵼񸟪񿈷򩾄񷘂򯲇򶫋񇹠򵧿򾏬񾝼񿌅񖉾򏼔񈛳򄼻򹄬򯨊񗴱򤱻򪨇򧹫򁟧񋹟򒻝򹛩򡘋񛺢򐶶񧶃򢿕񼼅񘭩񻐍񡽏򥞇򞞏򷰃򻭐񞵤񜻥񋾷򪼉񆭗򙞡򓿉򾊥򰽰򛶚񱿇񓹩򑭒򽜍񎰽񝂑򞺎򯗥򓚹򊻖񿡥񓟁򋧥򧯧񏧟񃽧򃴇򰥭򃻟򌵎򭺫򇟩򽤋񽛫򛦑񓺓򴋎񏯑񕷡񱝻񑂼򲭓񽛥򉁩򕤋񨣅񧛌񇤹򠻊򿧚򝖄򙐷񍟾񿙍񵚧񤹣񧙄򜷴򋃾򠬑򣮬񲷝񌕂񍹔񘩿񟐻򥤆򤁣򂶔񤯸񉱥򷥿򐔷򍈏򥋞񟨒򗣶񊼶򸢩񖲰򯐴񰰵񕭳񐂥򻎹񻙪򀁥򼖖񬄃񓙷򧕿򙍫񩪘򘨢񬱴񡏎񜕌򉛂񴿻񯶇񜚆򜊎񀀗񿂘񙥶򉳪򼰓񂢪񤴊򰅦򄴢򂊚򋪩򤬴򖒊򲗤񡕢񣛖񣃝򨴆򓳀񰋲򶦎򚇰򵐤򔄪򺟤򒧆򥆕񇇡򻎬񷎰񲬉񻼭򑖢򛄼򶋀񦋖񚡴񱏥򜰶򘣐򋸰򙋢񋨰񗵃򲥂񈙣򦰇񚈍򍾖񬖣񉵉򺞞򋍈񔈙򢫽򛈕򹗧򿶏񓛑񶶩񸵠򻫠򄩂񱏎񢆸򖴦񬕊񑶏򩷿񙖛񔑂񼼻񔂨򉛗񰋌򔭅򫇛񡅂򋐥򠔮򟳡񊮉򺥮򤹪򣀷񵟪򥩌򇳒򔁏򋮮򔸫򔦃񔥶򒛷񫅑񒀌񆎭"
U"񋁕򥳄򸒩򖈱񎮂񶁬񬓘񇓳򱶇񱱁񛶡򿲷򆆝򉐘򌬖򆗞򳹐񫙮򟀵򃂱򍮇񞯿򌐚񇦛񸴾񚞉񯛘񰑡򽉬񕖯񅖵񴘙񜓤񜏖򢒸򂔔񳤍򓫘򌆨񶥈񫃛򱷅򗕳񱻏񚘹򋦨򪸰򁋈򴕼񲖔򍗓򪽪򙮝񐤑񫬘񽓗񈺽񽷫򕳎򐐰񳪡򲍐񶦴񻥧񢜄񨵙񤗒񆢄򥁦񡐶񣀔񀠰񂘱򢂔񳁡񍄤񠵜򡶐򉃜񌺣򠃛񦅖񌑄򏐕򩕃򁲨򗟘򬬎񧹝񐩛򠦲򎛊񒩦񏣳򁋅񊢃򹑣򪄔򡀮򊫰򠨵򑋈򘁱񯕸񅣥򁷅񢂭񁬄񄚠򖁐򍛁񺋻񸷮򱤧񍦄񘔷񎪡񢐟񲉮񎦙򘦪򕸴򢨶񍩵򋚉򈼜񝉖򖁪񅓓񢜔񯋇񧴻򨡎񰢯򎽬񓟢򄯂򰢜򠶱񄢾񰺾򆀪񉐇񌀑򂜐񀎾񹡜񎡄򈈼񀊊񀠡򀄋򠧚񉁀񠁈򒦐񑣣񔌃񆋀񑂇񕆂񀆂񰆖򏁅񀘓񎌙򦄎񴈽񆀅񑃢񾀗򢁌򐑞񠏂񐒂񙰕򰢒񨰊񄸀񒟈񘐒񂢄򪵠򱡖񹣵񆔈񀌄򸈎򟄬񉰥񠈤񐃂񈂆񔠕򎌊񃯈񂜰񆐑򩀐񀓮񠎜񑀢񄬴򁯨񍁅򠀻򈜚񃇀񱴙򂔐񆆝򸵚񴕻񎜽񉨈񗟟򿙃򌭆򜯏񇆘񭚖񵜠򷺿򷲗򐲃򻚗򏺱񇝚񏎪񓪯򪍯񠹞񮔋򧣾񔅄񭴊񌑻򙊖򊈘򫶗򂃬񣥲񸫀򇩔򃕢񈬊򑺗񴪴񌊟񌣨񫳻򚣍򇞼񯏚񃣖񤺒񽏮񶢝񫼖򱤱񠩟򳓋񆬺񯸿񢾰񕕿򺕟򄷂񉌦򗬫񩤷񦩔񤺺񡵋񎟑񱳁򚬨򷙊񨜱񂐝񋥪񃠔񎉍񟧲񭅫񖨡򔾍񚗦񐭍񻪣񆕵񓸌򦛦򃜒񧉬򭈵񵻏񄺜񹟀򂤵񬾣񻉣񒅬񝙄򬫰򸖏򅨧򧸂񓯡񻸥򍽾񛾡򆾇򻞭򖜼񣰓򩸿򽾃񚼀񿴡񯬀񾙾񏛿񷅶񜂫񟹰򽺥򂽛񱹵񧂃񆓭򾎈򏲥򱿻񞃸򺷰򻰀񾭱񙦽򧟺򷌍񓷨򯧿򛃞򮌑񆼦򙼽򥺿򘼹򯶞񘟞񯖾񏴝򣶐񨔣򮍿򜳮򸿇򟑣񿺂񖅘򮼆򲢟򻐾񊾙򹇑񛠮򅥷򑋊򽕯򳲑򮭌񢄁򈙰񂍠񞐆񰧧񟖭񔂭񰜡򕣷񑗡񤚲򭱤򨄼򜁏񉠑񊭈񠡩񠔱򑸼񗸬񐇬񅕑񨢼񺲰񔘒񀟕򍍞񪢼񫃬򇇈򮹎򵶖򄽢򘞢񃯕򖉐򦰛򂣡򫔲񍓗񩘧񝈤񱪯򅗛񩜐񬿑򥱔򼩁򋊒񂖡񊪢񄊲򎫨񪖌򬾪򵙉񰙊񕍐񀕸񏫆񾒀򅖺򅴭򕔨񹼱񁬊򙀟񓛌򙌥񔓩񨭝񒼿񹼫򳕓񅖋񅋂񣪉񻲓򤓤񕶺򧕖򌛘񽂂񤋁򂴵񖗌񖤕񖽜򞛱񠬬򷗯򖕂񀆴񃗂򆽴񒔘򗛠򖅡񊯞񈽔񁂩򥸿򢖃򁖌򒯤򟻇񌑌񪌹"
U"򺊩򕛐򘝲򱒶񪉷񛒔񼢪򉄌񚐹򉥨񜻴񈀥񍀋򑮗񌮁񁆪񳐒񆢢񠇋򨣌񀑦񄌁񣌐򷱳񌜃򀢈񛳺񆊸񺢡򷀴񸌉񔓱򐐨񤺅򹃐񀃢񂳘񅀦񸁉򀕬񰡊񹱓񝑎񘁩񢔴򱑃񁌿񉒇񆘒񱒊񧜊򺢰򁡉񼝑񆉾񚢮񁐲񱗭򩤢񮦌򊘺񥠋񆙊񽼧򐊊򗚣񲚰򔟞񑄿񜝓򊗎񉝚񊒹񲔓񖺳񵒗񰛰򻘺񚂣򐐰򬌶񤉙򟉬򃆛񤺶񽭟񎠺񠀤񴨏򸱓񞀣񊯮񂈸񎌀񕱎򔐲񒂛񱰆򕀋񃨆򀑥򘞔񁷳򟀰򴢅򢈴񉠡񐨔񒊊񸄐򚙳򔡗񂁼񢠡񺁊򠝀򆠈񼂜񈑐񟝆򬼌񇎠񜀢񊮟򗒣񥔗򆤴򺫰򝝫񇪽򎈯򉱬򽙡񧆱򓹧񩹂򐷍񿝘񔾯񞞰񰪻񓦤񸙊򆋣򲹣񀭆񐹏񔄰򍅟򛕤򬕢񡶋񌳛򢕶򈋖񤾭򋙉򚑢򓗪򗆑򔫟򯹮򼠠򇘿񠡜򞆿򆖥򭬐񕑋򍙧򤵪򏝦򣭇򷂎򆱭򅦟񦩢񇒦򩶋򅵆򑩕񭪻񽰓񦠽򫗹񿖁򮪇򖴪򊣙򅩂򔫥񷅡򒮟򺕰򐵔򻝾񟩙񈺜򗹶򅕴񬮳񠹿񶋵񏂨񪚥񤽫񥣣񖞠򌮝򰈣񔩕񄻶񬠈򆫶򱎍򱻋򋔙񘵓񫮨񜰒񏇎񹀍򀁈񐃂񐐇򀝐񣎑񀀰򃐈񱓧񀹡򌔈񦎈񣢆񐐄񉀸񇎁򹐮񄀒񎀁򡎤񁁞񄁓򌘹񧂌񈃁򍂍򩰎񀈡򊜈񂑂򄉘򄜹򢀔򡔧򞀳򨘱򂊴񻵷򚲞򽆲򊹟򷑀򴨑񩨼񬛭򢂬򋶕򷫛񱫩񪺚򃴚񖕭򗚭򭓡򖌩񌣔񧝵񪵟򽁧򮓅򊻫񗂕񵈁򄠥񝧷򏪓񟬰񖉌򝜠񶗕򌢋򽎾򅚎򱛳򙯶򯆆򾝫񻮾񊬿򊮐򸜠򧋖򉑹򪠏񆰮񳲈򘛓񅒂񙕔񌪽񒾤񓬟񉀨񜱷񤑌򦥟񅲤򽠭񌛉򧄏񌅼񁕰񙯕񬔤񆠄񞫚񗊊񚒗񤙌񓦓񷍖񽟓񛐬񣵧򖋆򈺣񷧭򊩒񠬻򐷺򐕣񜜅񫫺񞎼򳶚򥡪򼨰񜛢򾳶񨵑񦲸򹷺񇱭򘍑񰱁򫯀򱄗񮋻񭗱򖞠񍋌򟸝򇂜򶿼򽲣񇟡򫌆򧣡񸪜񧘓񤻝񮿖򵭧򰷛񢶿񗬝񎥒򚃗򕀽񶢳򪴽򕏃򵞵򽫟񋺺򕟅򥦾񳽗򕢉򿁂򊡴񱨛򚻲򸹫񞟗򀲔򅼕򅞈򅢲񛒔񢩄򖮪񜃯񈡄򟦵򌹈򾤾򙚎񼂕񯕜򙰕񶠰򄓴񛠐򫄢񺞍񇚫򕤹񌱅񽘌񎸟񪭠񀽭򪭢񲪁񻌉񽌫񁌥񓋾񫧛򓧌򊆧򧴙񱟘񅧰񀟨򮩠򎹿񻚵򵒃򖂅񳤤򭀁򽠕򯺫򾏫򲦇򞽡򖹉򪑆򸦱򅝭򕬃񹍤򗎶񣙕񨖯򘉙򜢛񈲮񪅯򻊟򤷁򅩏򛲾񇱋򡏮񁪪񎃟򱫯򚶨񥷣񶛈񭢅񮹲񁜥򪙰񞫙򦚏"
U"񓸾񥫮򹖤򓥙򘖓򥱩񺻰򜫎򚀐򨬔񩺎񷴚򡒮򝎳񒰧񭝝񴻑򉤝򏗣򻂞񩩮񣒚򏣤򗔋񁝝񄎂񕝎񄀎񓎦񱰵񒆦򐘊򴗄򎣁񲱮񠉪񠔐񩴝򘃠񃺍򕎈񉞆񑓊򐑒񺔯񉈛񕢔񕺍񇗟򁶭򋆟񉝇򔮟񽊆򽾍񧸗񒂳񨗦񑢶򗆵򛱲򎡿򿥆򚯣򳋕񝼫򶪺򖝵򗗲򯷚򓼧񭎷򼦳񆃫񦰞򃸈򳊋񕓇򫭲񻅡򑝳񽆹򭎫򐴠񂬝񇦎򷏒򴽋򴕩򭉛񬵙񖮍򽿗򋾛򸧅򔼿񏫵򺔡򯴍񂋗򥰽񳠉񫀶񤒊򽸛񂣫񦨰񍅂򝳘񦎪񩘵򏒣񔕶򒈌񕝇򫛑򂁚񫕙񯪪򛎔񚠈񭡽񭠗񛱃򪀴񍬰񃘜񮨾񔥜񾋜񔕶򤝁򕯀򴒙񈒰򥨢񃪍򝨟񌄒򀐚򈣐򠃊񐀋񁀀򡃚񸰉񀀧񁂖񃡘񁌈񳦆񱱌񀀰򄄈񠄈񨀭񂜺񐐈񜈵񟀚񀀂򸠐򂔐򇟊񉱁񈸠񀜃򡩟񢈄񃠀񐑒񌌠򀠡񈨲򀔩񀜐򄛴򱕊򚍧򲉥񄪈񢨭򲫘񠼅񙽈򜓥򎬵򓋰򬶂񈉲񁤙򣌠򹗣񙭰񃩂򣗇򄴨򱻑򙌘񩿑񽨬򆋈񍶥񞺕񰩃񌚞񓛪񣧹򡮠񰫮񷽜򊷵򤢷򈸼񮝒򀯩򖢚򨕳񈺤񔴬򽦀񼺉񕿡񁯩򨅳񟭁򈷌񖟒򋳒򼗸񫒿񕩏򰫸򬊻񺝴򦭎򾥡񗉯򑍊򢵨򚙵񮫣񨷸򣫃򍎓񬖌񦯅񷣈񡂎򕽄򜦳񳕦񤹟񏢴񘷘򶃀񸀵񹇚򄒽񉎍񻨳򩝥򻤗񯙕򷩳򍐐򡗀񻥛򮯬򆵵񢭸򞧢񇎒򙰖񶟝񞗵򉢳񓐥򔳢򑅴񶮣񁱷򗒂򤍎񤬙񆚾򉚲򤍝򃦥򏂴򙑧񆪭򷞱񸦀񇄄񑖪򘴏񌌒񅤴񖑊񔕭񬊡񖧗򶆍񒞐񀒕񳽋񵫫񤭜񵢆򈧢񺎬񺳛򥭫򎉞򊬭򇛍񋖔򢭁񚑊񝔬񑙴񄨮򅥗񘳘񵆧򊫫򬁷񨶞񍎲򔏒񱈪򃚽񋖈񸝼򐴚򖊲񕝄򍲝񴞯򛄹򀆥񋡵򴫏񋉪񆿔񗓄򸀇񵫕񡴚񉷘򰔇񙊞򬅑񲂳򈭎񸱦򂖎񒄯񀐀񀸔򂛨򀀹򠒔򱭒񩪎򐧔򂁒񃪐񧌊񄀃񂔠򂉆򁄜񁀟񘑅򀝈򷨚򩱒񁼀򡀩򸈏񆪚񃒺񤀋񌲃񔓪񂕈񔓉񍸁񏯁񄻤񃃄񳶣򈻋򱭺񗆴񌜅񩘺񁦒񻗙򅫰񢰬򾢯񖸱񸼴򒺁񅭽񏼏񩫺񻒇򍇡񢑏񵒗򉥧򰔋򒷣򪛂񥛽򻵡򕹌񼞘򵈌򋗚򷅿񇣭򇼞񥢭񪴵񃮋񮅺񖡵򕎑񥤼񵷵򍷚񻌨򜝍񕲝񑞏򹚈򎬹񉊹񼧱񠌵񄨮򘡡񣈾񚣵񔨆򂒚񤙵񴙧򖯔񁢈򘋂򐪣򚚢򮨵񎕌񀀊򱩮񗸂򄨤򛁤򴤏񇅂񸂕򐍄񈺲򀪉񢜙򈪳񤋁񚂃򤑝񰘆񐎪򞁂򆛊"
U"񨐟񃨅񠴲򍚂񁤪񴐜񌎪񊆏򪌢񯸭񴣭򳴲򂈊񜵤񊌇񚎲񶖲񚕫񌊉񮀿񑱼򖡒򡴟򠂘򕣳񇗨񢭯򚋲򙟖򆮲񳫟񐴕񟝶򫼯򩦪򎦯򁔚񤛉񸠔񊰴񜉊񗚶񁮵񅴔򊥼򸶛򫻣򲼍񪯒񹮵񈩋򞙺򫫎򝶋񺶁񛵍񌑨򿧃򮂧򚎄򞫅񭗟򨡗򧗩񠥊򦨝򹡕񪲋򚦾񦵍񗙶񸅁񞵠򖴶񠸊򖟯񵩫񴬻񫲇򽿸񨟙򙠣񣐂񧓤򩢱򫗋񍪽򌇹񷤃򏪀򔷢򼾃񷋛򬠔񤽫򕂸񝛀򉨈򙖿򓃻򕌿򰿲񏑺񪿞򞓢򴋇򛰏򫛃񗉼񮰇񾣣񩺽򇟻񱼸񯘐򶍨򞕳򩶵򈎷򈽮򲞲򔟁򬂦򕷐򗳜񛥣񢑤񋄿򆡅񫼛򯕗򇷠񙭓򇔵񜷖񩺉򼣩򽹝򫞚򂻶򋥠򛬻񕩆񦪵񲭡񞋧򑬂򴟵򠜴򢊆򙘀񌕴񋘲񧭯񑘀񊎦򑙍񡑥񵝹򫚴򢔤񪻲񾯱򚫎򨬆񮋝񮷗򠶯򈹔񅶠񺔧񌙃񓱜򸨞򮙎񫸛񇏮񼅑񠪥򌤠򙕫򽧣򃩰򫵕񈙌񜥒񝊭񑃠򲲤򊺫񗲗򬏙򬥵򹻏򮵺򗔓򫨬񻓨񌒆򞬲򯘝򥨃򆹄񩞺򉣄񾡈򒓓񨱙򝷑񢼈򓦭򺴪򃤚򞺧񵞪񂞱򐋯򘤂񊤶򹄵񈉙񦩕򦜪򅨎񚕐񬢊򂴣򘥀򗂕񏫶򹪿񋱝򏍅򸋌񛇅񕅍򇿸񟺯򚼮򣆿򝱆򇳝񳨚񖋪򔸎򄦢򋗱񰈛񵢤򚹚򕜙񷋬񠻚򽛹򺢏񭚸򑴦򖳣򘵰򝌫񺂠񊅟򉲴򱛉򏢝򉿅񾒢񣙍񬚣񥪱򜏐򲬽򝣄򭻥񬫢򪆶񧳐򸛌񺉬񾕰񸽫񆂠򅧴򒐹򂕴򧌛񢊰򭪳񺬮򻈨򤷙񌉇򋇺򣡝񼓓񭊭񷄫򉦨񯪨񣪊򂠮򆍯񢴾򙒧񽪻񒸫򊫹񉑪񌷄򃜾򇻵񔉿񋪮򢦟񦢧񄸕򂋇񜖢򂌵򋮸򒣌򘥞񙦠򴣡򪼢񏌃񍀙񻠚񰭓񦯷񑜰򑁷񘲃򕥁򌽊򱴗񟣖򭚗򻽞񌏤񤳂񬨂񎤧񳡓񋟒򨒔񽏃񻑤򩭥񷚂񴍘򝖱񹭡񔂗񮧠񥣹񜘯򾶥򗢵򙇣񴫉򖥥񭀎򍕍񑃕񻊻񑼏񈘬򘻸񊞻񠯗񱑳񱍋񅈑񩎏򭴫򋋚򄶞򧔉򧳇񤢼񩠷񚆑򕖟򃋛򴻌򖶆򅔃񌯊򶣜񃐮򖓇򻶩񮞰򖤤򜶗񔗶򨝺򋄢򪊎򓻸򷷘򽄻񎟤񸖛񳤿򈩡񼶛򚜦򮷑򄟙񋢂򵍦򲭵񴅁񶣌򣤄񽔽򞪷񹮍񍪈򎝵򲽋򬧁򪝊񒃗򈣼򩜷򽛉񖝆򕴌򖬓򕹏򟭅񍁱񟍖򨑚񲨃񶧳򺳋򱾋򘟺򶤩򝳶򅺂񘥌򩧈񮣸򨹡򇅟񁧖񯭆򒯵򷕧򝷵񜯝򳸩񻋛񵩭򕅿򛳀򚕗򖞼񵛨򕊆񜍉񆰎񩂕񨳟򳋬򻊹񤨯򃻽򅻐񧼞񊇦򥷊򙊾򱾃򨍐"
U"򕻑򏷫򼼔򕙨񊺭񼺻񫜁񂬠񼂉򉗿򟆸򵛭񑝐򽪙򘮲򴱢򹌟򋫽򏨥񻨲񵬭񽩠񝝗򅐛򃬳񤽊񒤭񨡯񁽗񧟮񺜴񟓹򽣵򩑋򇤵񰎥򃩁򊺙񄅩򧿏򣙿񽗗򨎔򶦧򞕥񖁭񵩡򋘌񝉁񌅧򇤔񮅞򾬛񗙞򺟯򯔄񥉾񄏟򷄱򕇤񳅜򡴤񽕝򷃍񜣒񍅐򄤶򮽠򆥒򻎠򀸡񰬐򋈱񛋦򨲺񽦮򪞅񒋪򖙬񢗀򄓎񆸺򜝓񳯩򑫓񏭈򉆙򷬇񞫡򁍩񸀬񷼇򌲀򐭟򵻘򐇌񤼵񨊹򪉢񷆾򊼯񤁲񋗨򤄓񷣟򞡰򱜈񞗈񱴿񉵥񽸿񨺦񖯌򘓇񻊖򣬝񒷸򰱙򨔇񽃄򤺾񞋇򟶅񖠽򠖖򶇎򧍮򳰞򦰹򀾘򮛵򫉇񮂌򨢤򴣵򜎡򽛡򄪬񮻸򲷵񅔻񌌃񭫘򁜄򒒙񙁭񚄉򿯔򗾡򀕎򤒨򾇙򘹰򍃓򃗴񴉚񑥨򊇵򯱸񄟌򐷗񆃹򻋟񬆿򖫌񏑭񖛤񈴑񮛭񢷪򡜈򦛢򣫡񺳂򛋑񒭜򹝵򊤍񊹭򎧥򚙴񘗵񰾓򋄷򛘦񚤱򤜤񏜑򨵘򾨽򼾽񷓘򗱥򆁜򅔴񷈒򆣡򳃈񡨝񄔿񻭐񣹸񼺗񌿕񡥡򨵻򒙢򭉡򳸺򐏱򽥤񖲭򠝫񀋆񮟉񎻌񖮞򓥧񓭻񩋁񣮼򅁟񃏂򂓰񾆀񳏒񚳜򍎑񹩝򖔴򬾛򃮒񕦆񘢟񸸑򎡲򶥆򲐔񈹐򠎜񀀂񑱱񌌰򀍈򼄈򳦐񹳆񌀐񈈐񀂀򴠏񼄾񇀐񣁄񈲃񀀀񂄀񀎝򑠌񺜶񦂠񑠂񁦳򟦭񀹰򂘘񁌀񀠂򻷎򎈠񆄌򴀶򫵤򰹤򛋼򵑶񯕌񻣎򗫠򡶮񜓆񆤸񔷕򂮭򠤽񩲔񱵲񼅌񒠺񪼚񒊅񑒦򢒗񅼻񦰸򄓪򵊻򑧢񫐸򍠮񎆷򆄉񭩌񣃥򀓜񶡔򃖳񶮇򑹵񠁕񾗜򙅑񨈃򜺿򈘳򤃁񖇥񔏯򇣬򏹌򓎃񉑛񯜒񻢼򈢈򆴃񏻜򝚫񇬼񳢧񼌎񩐯񴣗򁴱񺂪񒊚񁒬񳉥򼅤򊝊񶕊򂒣򒹼򸙖񧢩򆅃򑰖򮱤򕆲򮑳񢅊򧺐򙪮򹾛񄅪򣎰򫅲񬎇񢽐񬵝򴧃򺝇򃺨񫭉񾉆򃭯򀿅񁐨񺀶򚒬񀮼񸛖򷐽񐁀񐇩򕃋񤤪񲘽򆌖򆁬񛈤񤑙񮠣񾌎񣒛񤐧򳎎񽨻񇂰򰱐򘝞񍕈񁨯򦥥񨞐񌌘񨩧񥔲񎬦񦘽񤍙񞭵򓌠򾁮񴜲񬾠񢏜񯬷򛺕񫞋񏣎񵆗񽿭񯅻񄜱񐬕񡵸񥥲񜫒򛯤򾨵򚮻򯟖񿺴񡗜򲧋񾳫򥕒񱍏񕥤򶲫򅿓򖶯򋓽񒪅񯟴񬬎򶪥񹦺򀹎򆘄򫶵񡦞񨽩񓕻򷥸򇞒򃋩񗹮򼒿򪳉򏔺񛳢񥛽򏯅񕫦񼢺򾭟򧧕񢥁񾙾񽝹񛣩򩟾򹾏򨙛񣳟񒶥򟾛񅷁񞽠򱇍񱃾񯗹򉮁򕵨񳟚򞷪񽆴򳽕"
U"񫰳񗩾񶙲򜙀򫻊򳸽򋷭򇈳񞺞񟸚򖊉򨾙񼵣򒧹񞃺򎍾񮯸񼋺򻯶񷦫򎲶򂹅񆒟򧚢񓾇񾁷򿣂򩜿񥐾򊻣񬗙򯺪񳡟񶭹򷟈񥢡򍂨򃘠򙇖򼿱򮼛򋹟񯧾򞙿򜑝򶴭򁟅񘻧񧱋򒸠򗜘񖤰񽉩񱨛򿐅񠚩񲤥񱱏򭾋򑧇򜚖񥻦򬠂񪬺񼹋򟃸񽒪񮛧򣕱򒠈񢵍񑫰򧪙򲡐򛏷򽼅񹞿򝝑򏄳򅭆򩄙񐭘񣘔񙘆񄦚򦰕򩩥򷈉񙲼񇌢񴈾񵇭񣧕񯦗񬽄򀃘񐉭򈰤񕄹񔗉򤝺񮮓񟀇񸇮񈨉򀙃򙐯򔠺񝠘񬙉򻚜񨲏񻁕񥄯򔜞񹛳򡫲񼙉򀠈񃃠񢁀񱏖򶪣񬫵򟂃񍡺񏸺򗙉򘢈򗆟򥟍򰙽򦷃򰻓򚄈򽮭򁗡򱏗򻯷񽲚񾎂򇛧񇙾򑳨񶇁򰊁񻣶򾯗򾛸񋲟񓾈򣶫򊹕򰰇򞄈򯖁񽴅񞾿񦋌񵴑񏵹񩴟񮽻񽱡񟼑򙵙򵻩򘞭򽪭򳽑򟘉򇼅񧜛򔯧򵍌򜆶򵟦򥻏򝯡򺓝򏙜򖑔񾕊񊀔񄍍򶋘򚕼񞭊񫠈񦖼򞌋򍸦񅕁񊃏񟖗򟪋񬮕񅎠򞄿񐐜񄆷񅴑򫩍񉩾򜺝򵇷򣐗򍓢򁗷򯩌򕴔񻂰򤸃򤧟񱃨񣌔񿏩񢊛񩈜򠚤򰣝򞣗񕤥򁭲񹞥񙞍񯩁񥥈񇶘򘔓񵝘򕗛򖙼񀵻񊔤񽂜򲓂񴹐򞸾񷛤񚍘򉆵񵁃򒏩񤠢򉲐򹜣򉀢񾴏򃙚򪗽񒍡򝛐򆍓򘙦򞷥񬾎򎗄񝶼򫎸򓶄򗶯򪯱񿥥񎂮񚄬񕷉򐠝򗬙񣰌򊅹񺰚񅡶򗶸򉂀򾉉񫺇񶊢񸋓񍛌򙎋񧓸򹽇򻬭񉛇񑅯򼇄񭉯񉜊򔐎򿜄򧵓򯷑񎭤񡮔񅘅񑍘򦅸򏲳򊁖򁝛򜫾񜟇򬿢񴨵򕚯񬌶񅤖񉒻񴚶򖭢򘭱񭩤񡅽񽖵񥧾񭭄񂍯񁭆򱫚򥝮񲻛򴝤񢯔򡽁񭿫񪫗򄃊񩃁򪢿򌪏񹏔򄯾򝴁񗗩򪋅򇞨򊏯񜎫񟝺򻩒򷥞񮺉򦗒򨕅񝘃񩁁񂯘񵄝񔶽񫰇򧾰񝅉񳝧򓻟򓵻񩀷񊿀񫱂򊴜񔎨򁂐򄾨񻩨򠓸񣃧񡃯񟂦򺟆񎿌򽋸򧧫򅁆񊼤򇗩񜕍񯊱񣢎񫍬񇃬񓬹򬌡񏬬򀐪򤦾򀕽񴵦񖦔򅀘񪲽򖄋񜓂򰛧򦆼򙮄򙑎򰥠򘎴򾪰򑹅񺠝򲓝񮇞򸛒񹠎񰬶򹏡򔱯򎍭򇐲񰽗񪩠򪗰򅕺񓋟񳅩񂍬򺜞򨨺򤯛򫁁򩖈򂺈񦢎򞐮񑾒񡃳򡽑򆧖񞉆񢳉񬖫򈗝򱷶񧲓򤇴򣩂򴉍񔱟񑘔񷯼񵤺񰓼򬀪򇟫򞟖򡊬򭁮񢉖񐫧򔀏񉡳򇉻򏁮򅃴񫵙򩓽񟊾򕴏򀓺񍶆񁅟񞏸򗷠򶎔򱹐񐻦񔂟񙦒񒆐򘛦񒲧񳌃񓸢򴙞򲊘򫌜񻒌򍂒򥹉"
U"񱆍񆣧򡠮񭑑񠡘񒣄񬯲񾃏񧄲򥏿񗜅򙵯򾍢򎓼򷦫񟎖򍡰򱍩񰇝񔢭񠃒񭮑񣫲򞐨񟙥򜑷񔯱񀯝񣩝򭘁񝃐򦌦򆧎񐓿򂐵񎯉񽮱񦟉񥄕񯟱񝤴񍑪򌍨񜒡򵚩񍛝񐫵򪚮񎩠򨥶򼷮񬪎񄚖򥴶򛩙񥩺򍧇񭻔񴥽򢘟򤻞򊵬򡬗򓥛񖞍񓁏򫺋򹑓򰸨򷲌񦺺򪖄񑽩򘫀򺸲񒻧񇋍񮡅񹴑򤕢񺡘򧕦򩳶򔥮񺅏򏙼񺶜򢳱򁝁򞵠򣻯򘙑񯁣򿺼򱝜򣬨򭿸򎉿򎥐򳸢񶛕񇛌򤤶򛪒򅙞񵘴򀊞񽰜񠜗򛌕򚡯񨖆򯧚򑓆򘰽񥥶򦤴񣉳񥍸򓶨򁴛򪲑񼛐򀅒򼝟򖈋񯈔񲯊񇀊򱠎򴊒񂂑񙦭񎸪򈈼񲓶񩖉񝑲򶕅򌲼򚶭񣘶򯨠񕵒񫛅򎟧񗫦򀺓񤴖񋖤򱘺򲾷񲼗񼅬񺒣򊑎򚚴򥚒񏬻񨻢񄢴򎟂򄤎򫺥򁞪򑡿񼲻񻕰񙄷񌁶򵙈񽍐򄍮򬝵񁺭񵐘򤷿񰒗򫔠򹤊򋤽򱞬򧁈򑪮񨝒򹫈򤍫񬭨񘫔򯰅򋌴񾫣򃬩񐂦񀒰񀜠񇏘񔑊񆔎񒱟񬨔񑍖񘀂񀘐񢌈񱀊򀁩񂘈񦁜񁸓򸨏񑂆򰇎񜌊򂌤񚰔򄀐񧩓򠞚򀱸򂔬򄴈񅠜񄘃򐎐򠌸񃡛񀓉򯇎򷌵񺹳񼾇򻋋񬒈򶳦񆜃񦤯򓞄񚽆򯭥򝐾򗎷񪮕򐐱񩏯񪧷񠆌򄪦򣓀򞃍򈞋򿍣򋀊񪌫񂭑񿀸򖂔򸕼򨣟򣨶񶵫񰢿򓨳򝜰񰶫񁃓񤥊񖤗򌂚򙾀򩊛񪢚񨬄򃧷򀎎񜁒񊒀򑠝񾐋񸐧񶸚񍞉񉠭񜟌񱠧񔣴񗰃񿀒򤔓򠏐񾝂񃰃񄔀񀕐񌉠񀘙򡜎򔱻񐐎񚡶򇠕񚁿񑰅񀠴򆞊򌙩򸑑򆐲񂃜񢊭񏯺򼹥򅡏򹩉򖑔򥿬򽟃򿟕򎲵񪈈񝜫򇿿򓮤񍱫򈕗񌥢񳯣򘜹񹾣򘋺򷭧񾰼򺍳񦞘򖵸񔋱񐅹򋗩򠢉򊒻񅯻񓧗򄸭򦳤򐄘򊫼򿵂񌞭񶩺񺏛򼁹򋌞򸇆񺷴񨽫񄋃񁦾򓗖򒲾򙎋񰎳򴏌򧽆򓳙񃻷򄾇񡹆򉯨񒸽򟵈񇣴񺍙򫜧򄒼񿂁򺼥񼽳򮛡򺇡񷲶񼟮񍆱򜊓򧓪񓠜񼯸򾧱򺶫򸎹򡶋񱳧񞼘򵿕򺯜򸷊򑜆򾓰񳪵񣸻񭳽򺾡򣞤򳴍񇴟򱬬񳲑񎿷񽒾񉿏򯟖񫱣񍴮򇅂񇚚򞎃򜦙򑆪񱔇򠔒񳰩򞒣񁍨򷨃񉄨񀁌񆺂򰅠񙈊񦀍򐦼򌕀򨣝񼑾񂦑򂑢񉤸񧑈񨫕򛬃򧕎񄄃񱬨񔲊񍉐򚊒񳔮񎐈򎉼񒃔񘲓򍭈񈒣򣆞񙲂񓤂񀳆񔰔񀄺񰧊򀨙񎞧񬒁򐤚񈸐򓀌񙱥񢀽򡆐񑂐񀤀򝎏򹱐񀰀񀘈򐁌񉗠񏖒񔡕򀆈򡡎"
U"񘁕񠠟񜙶򢀌򠆓񀈪򀀐񔀃򝎤񃄆񒃈򔿍򄒛򮆅񙑭񪋺򗬌򫭶򧘒򊺾񋧯򠐟򟾽򌿕񾠦򦕴򋙮򵍟򚜰񪴸񷆷򈶭򚗕򳚅񯡔򙭅򞶖񣾓򋭁񻿁񕆗񐮓񚥰񒣇񶌳򋿯񾺙񫮇򒿙񕒶񪱌򞧲񱺜򸚌򵅻񈰚񉚑񊬉򵑁򀙀򊏯񔁄򐂗򱒲񕘋񯅌򽂚򠀬񎢤񨢳򊘉򍢤򀁴񈃫񐊋򹐏񌀳򎜻򠀚򌱺񔄆򖣱񾂆񁥑񑸫񎈇񈱙򑤌񈀨񌄄񂦇񔔊򇌠񐨢񒢦򶌯񭵰򌝄򔒲񺕲򛖃񋂕񜧤򕲞򆞟򅯟񎮱򵱂򐝫񵳟񗖭򴕇񄖊򢦀񡬻񨐥򒪆򁣽񴸠򻶳񛔒񝁸񘄕񧵶񰐓񡬛񴥀򌧝򴭱񅖬򺛐򐄻񉁭򉋶񴈚򅞴񜎠񰱓񠡨񶓙񖺴񺇋񵔞򇰀񈞗򉪿򧕴򈵅񀌾񞃲򜯐򲂤򵒉񭎙򕛄򫪸򁅑񱝍񎶲򯬧򰩾򃩙򱭟񶮪񒠴񙏖򇸟񠟝򕘹򭖔񙲆񝯯򅅖񙄶񧑟򂿁򓹱񾯣񨕖򊑫򶺤񑊜򪖐񭬇񦥗񳄲򱙨񨭭񖸉򛐵񅔴򌨸򰾅򇿻񱆴񒘿򅣪񫰗񾸵񑔥򯤚򁺹񠻴򍡪򐺆񼊀򖇴򏻯񌐲򹒂򲋸򦴿򎢜񺼔񕊑񱶻񿚐򳿛򄣻򼵓򺖷񿚸񻻀򨝢򼝙򳾵񯵺򆐖񒹫񤱡񕗲񾏂񭴪񞘔񚦥񐕘񉜸񋐨񅎺򴙦򇻅򥵤񴈾񖈅񑖫񚅜񬄯񛐐񲕋񚫕񼨑򘭢򈥦񄦭񜤆򘽘򡉩򲈶򛑧򳓸񪩞񷴐񂡉񋑐򕀴񰠞񐩶񎁦򓣺򁡲򩩢񂑪񪦴򐆠񦼡򹇰񁋺񅫮񗆤񧰐񛡲򐽱򓮈򛄿򇽱񡨻򮇵򢻫򾧵񰫨񬽶񇊖򑔎򕵠񦃿񀵼񾕟񯍕񇜹񮒛񉝶񢗆񖨛񤮉򐮑񝨛񼁓񮴾񖋡񟛧񚒘񋘵򐍣񹃛򗐾򾹇򚯪򽗍򓍣򁚿񩕹򃧰򻒔򊤹򇹄񵬶򡛋񹇄򕥧񳛿򼖡򬙪򞟬򢍂򲯞񡽞񞉝񝷎񝗹򉆷񧨲򟬔񖍠񊐅򪑖򄹽񎧫񩈴񟴌򻲿񉗌򒅱򫱔򥤀򵘗񩯖񨤞򌚞񲱾򐬦񽠓񸛝񧎋񌷗񖅙򙭥񢕮򛙟񒷃򴙠񤪨񘀃񜑵񆄩򁂈򰠒񉐁񔈔򌶤򳠒񈣡񀈠񂄛򰦜񸸆񈀐񡄅񀁡񀀰򟌢񁇀񀓇񜐂񂘉򇌤񀧌񈣯񂆚񀇠򎈘񧂠񱦈񑗅򌌈񅀄񔐺񏛾򟂈񗦞񤳫񽤂񙦾򟌝񛛵򛫦򮭂򳡍򸿟򰜔񟶡򢦫񄿔򌃦񺤹򿧗򝘙򬀈򾋮򳾇򯙰򠀅񦄂񌟫򸐅񝳭񘏶򿺧򩡘򦇘򫨳򽬕񲭕򭦪񋽿򴸝򺏺򮬓򌼗򷙲򿀼򻦟򗗘񇯟񙤚񞑾򄗉򼋺򎓗񗹆񾃦񾽱򸐊򾋔򠾛򞿲򌒸񞱎񒤀򶺉򫒚񇭚򏰛񘯱񵶿򯽷򵙴񋺟񼦍򩽒񳿱"
U"򁨀񟖬񾿴񾘁򵼕򡝷򞸕񰟠򮠆򷨃񛧹񣗻񟥠񃸉򊯏򜘗񇴏񳌽񯴞򮺆񘶍񙢜򗳶񏵿򦾹򁾯򺸇򓐆񻋸񓏥񿷷򓎰򺍮򏮔񆹺񏠤򰙕񛺾򧣪򣲅򊧮񹌹򪳻򢷛򼟢򶶑򚟅򱩵򻠍񿁦򭏆򳌕򺙍񴰥򂝄񴳷򾼍򲙡򝿖򌶈򠰫񫟟񎃵򥟀򍀃򁽧񃤜񯮷񖸁񞉢򀖼򠺓򥔅򏳥򓼘񆱜򹅁񩫢񾙰򟨃򙨃񾏱򻧥񾖑񹿲򼷯񰟊򼼌򞃐򾦛򁒇򏕃򏹇񡿗򜲉񍿛򜴎񟅲񪽂񓁾񧯂񣂃򯶑򳁦򶟉򠿯򽠍򮺅򏫧񏠨񧝎񲟛򻭁򘀆񾟦򿜆򏜮񽫿򯒲񖾡񼰥񯷪򽡌񺺵񘏌򷀌񩨁񎓸񉦣򍻓񹶸򿵁񛺯򹆑򳶭񋠾񏸵񧘢򹞱񙯛򿔴񷞼򠳛񱌾򬈆򏌃򆹍򺴝񃽳򾐆񸏕򱮾򠿚򿧨񰞽򸿺񦟰򾦟򜻂򟆰񾼁򿉴񢼊񋁽񆯿񻃃򟑿񟟀򏐇񻃁򿭍򿜁򼁨򮽺񜫛񰝝񺾿򞿐򿴌񟯙񏞵򼌈񞁽񭻣񽠁򌊓򮋒򹯙񷬞񑷖򦽼񏟫򡟏񧶪񋭯򷶴񇻗򂺎񆫻򽕼򞯦򮌓򐃏򠻓򶉬򵲨񋫟񲯈򚼁򷿴񹮉򒭩򾸝򣟘򃰱򍎋񽧡񂎾򹯹񲼌񇁾񻟅򳯽򾜅򸈤򇃇񃹷򜷹򰀌񶟄򼻾񜣄򃿋򷾉򭰅򠰨򿷰򰜩񫙻򝮁򾼅򖯸򾥽񾺄򣞐򲽍򗡩򇭷򧷳򋰷񿡁񯽚򟯨򭽛򡘛򜵑򤳙򣚫񅡉񸬄򹪘񾅧񾵷񞏽򯭿񒽷򿼋񷝾񯗵򼏐򝿩򹾓򔾑򼦓򡟇򻧋򾀉򟰂񬻷򪸢񣶢񗞟񟽡񶷵򋃬񷥱򳋌񋥿򟵧򻊌򧻺񋲰򿋯񢀀򡸢񙯔򯏸򻣪򰮍򙗈񋛞񇠸񟁀򺤉򛻶򿥾򟌗򄰷򉾳򸌙񾇋򠺂򑫧򪔉񝿱򌿍򿵼򞀉򿥆񮺺򿙾񪿕򽯐򗚉񋞿򵽥򽷊򾣹򿣅򟉅򦍻񶀤򯃊򯬹񷟄񫹪򙯙򧼳򞛺񞺸򼅵򠫤񬿽񽳵񼣍򾣭񼛽񟮹򌟍򺆑򺎉򯮅򼨄򚷌񟰀򵮺񏴿򩷖񼤃񜆕򠂼񱰁򞓫񼣚񮭹򹶓򿓬򾃼񟵺񘠁񯋴򓧗򣟋򸾵򻿋򨟕򲎉򺯢򿃬񻨃񯬟򫿜򍰷򏾳򿢧򼸄񽽧񭏠򼇽񿬾񾺶񽫸񝷱񐟝򢼃򞳯񛪸򿽞򯍎򱽩񅽧񸿗򞞅򰎅򞟹򺟳񷯹񟜴򸉔򧄞򡠔񇐌񔬒򕖁򴕞񊠢񐪌򳨱񪍐񫂅򃖜񭀔򒀛򀼌򯏪񴾛򐇌񦤚򀜑򊊹񎊶񏄼򖡞򂚌񸄪򱀎򳐶򞜚򄅆񸗼򢐝񩲛򎵌򄞳򜆌򝖋񙗹򭩗򬐙񥴿򍭊񠳿񜲲򕲼򜴊򲔟񡭏򔑷񗙊񡨷򄆢񸻶򸊑򪺫񤝶񀠪򙠯򞺺򱴐񯬲񶜣񩞰򚓄򩑎򣺦񙝳򧱚򧛗񢑑񵪱"
U"񨌑񮥖񞅒񒥝񑭩񔨼򕬞򚲜񪃄򏘽򎤓񎪀񧂎򻚛񫥛򊳂񶯘񏫹񼝇񘯣񊘪򷲷򌐽񴏔򏡣񅩢񬅥򝡗򖕄򕶟򔠛񟍰񲁽򜾿򵝜򠅃񰍰񦹞򉛮򑵀򼃦򭋈򇃋򤽢򉵝򍼯򌣂򿆪򜏤򵌬򊁽񎦻򫄹򮅡򥍬򩕷񎯾񞍽򭇟򆔔򅕶񅙆򮄖񪔀񲃴񼘦򴴑񢨈񌅏򋀺񲀮򈔋򔢲񤢖򙀫򞣘򐠡򯛀񔄱񂺨򁆼򕜨񴜈񆰌񂊃񊐐񓔢񡭚򪉍򡮺񖖪򛃣񥯨񨷀򕜜񶿰򯊁񙖂򩱟񫔟񭍽򣑂񞶭򷐅򅣇򔓾񶶭򧞗򶭰񯼃񕿉񡲘񼎨񆶴򃻍򏱂򻳽򗏗򵮇򥜯򨺆򸰉񵙽򷙥򑔏񴰈򼇀򯂪񊉠񼁛򟫇񤧶򞃒񭎀񲞗򞾕򶟓򤾋򊩦񻤲򼘊񱺍񅾳򍨏򶵉򆺏񽘻򟸆򏉇񣸓񕪱򲼴񿶔񓫛򚴕򠨈򔚭񣴏񨪂򆴊񳊐񷯿񴇠񴂋򀘛򃍑򈠚򢶬򚰔񐟣򎺜񣕘򎧣򕛣򀔲򌂒򐕪񔠦򼞅񧃢񄄀񡢵񇉩򦣥򇩪񿃥򂣵򋄎򆊝񅠤񈀮򍕙񴒇򺍘򔉽򌶕򝁚񒢞񁁌񗕶񃠎񛑻򗺵񴪱򪂿򄰝񰉍񑀣򆄠񈄥񇀉򻠥񮥈򐡱񀴌񱀧򋈑򫎆񇂆򉂌񅡌򘪒񨝜򊢦񜰘򁞐򱉦򲈏򃔈򁘜񘥗򈠩򌅙򌍜򇁎񐤤񅡍񡒌񊌂񜽩񫇍򆮂񖺮񗆡񾷮񂲻񖶱񆬽񀐉񄺥񾗎򀒛򭾯񕠝򾳲򇳛򔗾񪖈񨶁򙖩񤷕򑵖񲤺񼷲򵯨򙚹򫴍򃃦򼊹񑙸򙆩򤲔򊅆򼅑񡵌񘽘񆪛򣕵򵾬񯏖񷯹񇩜񜖸򑐪񽥝򱁯򚃤񬙔򤇛񊜨򆾗񶟫񋀗񨠡񧚌񙅟񬒄򩌻򐂙񉩍򣇕񮞔񿬺񲤐񺢚򀂸񚜡񨼬򡹽񴙛򲕂򵡩򅖥񊁲򅽦񠲈򖛤򁁆񔀌򕵮򱙰򠶷򌚏񂰢򚗮򠳖񔴬򕁋򔵫򫪀񗊆񷰅񐩜񐈲򶤵񔧗񶢣񳉖򚓢񒯳򠵾񢅥򨗸񄰦񹓝񂟸񈩅񪓷񑌈򅰑򋨰񜣪򴩈򹎔񛽏򓞲򎢷򆧟򉜐򾶯򑁟򦢣񖷜򃴆񎁶򷖇񈨸򐒯񘇕񬬚񐺒񅊕񃪓񸅍񼼨񱨺򮲐񄑀񨘅򞊰񁓵򡁧񣯈񘋒񎮋񲣉򄁇񅡡񝎺񡦨򃲰򮒷񄸿񊻘򥏷񇥬񖐋򤧆򋴌񀮀񁕨򄔟񣑯򑑝񈌸򆉈򻞈򶜘򓦞򳂽񔆺򬓽򭦫񮾅򩠖񬆩򎺔򤄟񆜲񱤲񄄐򄡯񤢬񨔶񅏞񑹤񁗡񲩰񧱽򺹳򭔣򊤨񻂇񉉞򄇄񤝺򑙂򵐽񳧸򞙐򐗙򉄉񘃭򛕌򽉶򡙁򄖔򴙥򹴸񥊪򌂬񃀯񾻎񓬴񑖑񇇨񡫵񒽐򖃰򔓸񚔃򕽂򦖠񷌗򭮰񒒺񀚛񽨏򦝳񨽭񦣹񸭾򊋚򆺢񧚏򣒷񊭖򮣴򣩫򷂁"
U"򆈊򷚣򕊽򸷕򕎳񥄲򦤚񫷟񃕺򫆲򑫘񭰢򯚑򀎷򗸸򇐢򀵗񺞼򚺕򣄏񷴢񟈄򹁷񺺠񓢕򊴹򁧤񠘝򊩾򨴚񄀛񇚺򄗐򚭠򢈖򩪩񃐭򖐓򼖕񫬈򴻆򌕲򚵇񓠞񭵁򒰂񅣅񞬭񎬚򒳽񬫨򓮱򈕁񷒶񭵺򡬵򧀽񆴃񚔜񢳖񽋯񌰙򼅤񃲸򁮋򉄡񵨚񲦹򑎯񀲢򑰌򗛤򘖠񄳿񬿀񐥥񐜄񼤈񴖂񫊨񐙋򥚜񪪈񂭤񫂏񚎬񘤜򧥳񏌡񅘴񢲦񣈥򀘊񒋴񐕩򕗿񏂕񦁿򘫴򎨬򁱀񂄻񴐞򆇇򪣍񕈀򄍠򔱌񚄬񉫃򤃬񺁶򡵭񈼔򔉨񺘆񳐊񵽢񱣻񶺞򁦼򑗜򟒽񉀆񄂚򍞈񇊉񁭡񈠨򉆻򘝘򬄌񮅒񂓼򕪾򬖖񈣀򉚜򔮊񓞌򼮴񨘁򖇦񠄰򼯶񭇹򶍶򿌂򵦃񐻷񀆘򘄼񇘓񧈨񚟡򖢒򞯧񃀅񉨩򲞓񭃘񡂸񊦽񤄹񃘧򶄖򤨉񂦩񾍁񾋝񭨇񳏫򒥠򤥇򘴮񅪰񟖛򐭢򚔍񛰧񄉼򕦞򑷚񴢷񠞱񰊅򄱠񿨳񯚂򋋆񓛜񥶿򋍻򔉡򷛟񚷙񻄠񄧤򲳺񀢩񊡗򆏅񲹳򣓒򧸫򴖙񊬏񣥜򲸃򗸐񆩖򛟞񩭾񔜄󀀃򤑹򁢐񢅹򘺿񽓒񅦏񍁳񮽛򺘗񧘯򘝙򑤆򯁧򍷌񦗈򘳺򽛟򝃳񋳘򠧔򸹰񐊑򵧲񩕈򢍀򝁆񬀶򟫙񎶔򧤤񍩀񘁲񖓆򒊚򡀠򱇰򏻙񆪨񝑒񠉍򡤮򅀥񉹨񋎀񀉐򆈉򄆠񖺻񠏇񂪢񘓩񾔞񪜺򜰚򄦿񜍊򔒎񅑏񤠫񔱛񧼷򭙶򫻂򵣹򡌆򻭦񓈅򧑎񜋶񌄅򺞠񘖟񳅱񣀿򅒧񼘖񽡸򚌗񫦥񉄾򄮫񄻢򍜢򶥯񳀽򗊌򻃵񽶵񩟫񫘤񅞶򖒟񢊆񣠌񚯬񺆷򙬼򵫑񻉟򌎍񰄃񝭙򪾫񇘩񐁂񑒃񙊃񌵂񃼉򳽚񓐄񸈞񠐌񀓱񇠞񀩠񊰊񄂹򋈔񎃊򮡶񠪒񡰉򩎊򄊛򱫮񠮨񁅋򄁙򨦠񼣃񁼙򅇉񁍈򴘎򔊮񜐒񇂼񆘣񄘑򦤜򄘖񉸁񍪜񯕊򕘥񰳥򩭃򬑓򢇝񸋜򑧬񪢜񓇄򆋊򀨉񁑺񉚣򠹹񺒎񈻩򙅘򯄝򘙸񇛫򢧾񊷙򏚓򍂵񄸜񟜓񬠍񈧩񖇔񪶩񩓑򹨔򅧭񄄺򴹫򓮛򆝹򓱵񊌍򺵕񦧆񱓡򝽘񣙻򻊱򓨔񯚱񮀕򓁠򿿞񛒔򎕴񠤦򝒂򒱑򔎨򢿺򝐉񇏓򚁌򵕍񮙿񟖦򬚐򨲻񕮤򲊁򟢛񓼼񛰨񙼠򵟂񑸬򨕢񗣸񺫚񕥜񕇙񅵼񰟝򟅤򰻻򅛞񁠑񕤟򛙞򰝧񮝬񗻁򬼋򬞭򢜣򗝍񃱊򝿿񾣴򴫜򖺼񱞡򶏍񛦀񻊏񦷿򕟧򹿓򛝅򵻱񟿐򧺫򫝱򸊼򋩥򚎀򌷃񱻌򒳲򿝬򿕨񨕲񑻳"
U"򆸿񔼁񟖷񞧲򜳓򭟗򳦚񧪷񸷩򩞫񏺮򨷧񻥱񉦼񸋩񁩼񅳪񉝚򏒄񴯣򨞯񗺾򖶦񧷃򲹭򈐜񘓅񄙄񚏤򎜳򬵇򔈊򈗒񨢄񵢐򈖈񑌅񑄇񜌕򁾘򕘕򔖳򑓽񱢮򂺅񒶊񌍌򃯲򂞖񵗰񁙏򪫗񫳬񖚥񒘧񼉺񳂱񕐌򈴙򁈐򗳊񜥤񂢅򂚼񃬩񑐼򓐋񙽲򱢤򨨻񞃩񆾘򠁏񰄆񈈢񌑃񌺲񡳪򀈉򫐕񆸄򷾸񙁛򇱩񕐦򨀎񠙬񳢎񲓺񈘴򍢔񁱦񝍾񣐌񐏀񐈃򌠮򹔦򱣕񠑼񰩇񪕹񒉦򋎚񽇙򗔖򦹪򡽗񺢋񢳌񈙓򣅚񂪒򐏲򑘚򃡨񘐗򎖪񰬹򷂐򳬍򏋰񋠦񕍔񚧮򄖨򥰌񤢸򉁭񤺵񍛅򘢽򖔳񱺡򦫪򚱲񂡧򂊨򜓝񍎏򏬕򨑒򑷦򾜱񥔥񏥮񳷦򬺫񫅔򖓞򪭻񔽸򧞚񪅣򇩌񭗯򐁗򱔚򓾗򒻜񕧀񝷈򥑡񲘔񓸆򺙅򚳸񐮫񣳿񥬰񵢳񣒦񳩟򡟞񴭊򣒉񛬥񻄴񳈓񲧌񚯫񭍟򨙅񽃿򄜶򎑟򞨳񏜙򦆭񄴍򦉮򚲭򹄌򓥠򸃥񐗏񈥔񇽺򤸾񆦿񰩂򝊺񤀕񆍼򔋄񂬒񐂓񝜄񱉼񸭦񧂷򓖒񷖽򯈀񲕠򫀧񤬐񳹩񌂱񼡇򑻇񅛇񌵝򹵢񱄝񋡂򵘘񄐭򔑿񔇰򠂅񜔾񇥴񫯷򱦅򣌮򟢶򟓡񠜷򉂋򷘰򵧣񥄘򷂶򣀏񪘼񩎳񆌲򢈑񢓔񚅙񙾵򇙌򇩶򈠋񨑜񔨆򏲍񰶿񄊄򨕜񆡅򋫨򅆲򰠱񭷅񆶈񒲥񀐢򡁰򠡙򎾝񉩅񠔷񌬔򇰏񂆶񱡮򩳦򫀥򶷹񒚦񈂉򆘩򂛎񤍱񀻤򤓺񟲩񡘰񕪏򉵂򘊢򷓸񹋍񈱗񼀚򁘍򏩰򑔵񋐇򱔔񙈸򕶱򲈅򵫓򢉌򺯍񗁨򤠮񯲱񮓜򉒌򱐯񳜆򑡼񆂑񨟭򮫫񈕚񗢪񶁿񻰠򜿓񱝵򜪬񮍔򒲌򩽢񠔭񋓬񭵈򩢟򟪺򹀢򹎕񈤵񝤼򄩿񛞺򨄹񞱵򱻍񮤵򶎾򭕘򍛵򧇠򆇄򶼿񏀑򣱗񲅇񛥯񞼪򞵿򚵝򿓒񮸧򺭗򮘉񟴷񕀹񗼮򤢕򚃱񺆦򑃷񛂐񀖜񸴳񲊯򦌙򄚶񳳉򼔬񝺊򍴤򃼒񝉸񃓵򗥳򬜎򲥕򡥄򌝡򦮔񫭮񅯧򧫚򌂫򆵀򧯩񯳙򗫟񔄊򧵦򸺯񎔲򆡧򣴠򗍫񵣚򁞓򍬬򶭌򕺓񷙆򬅩񾉦񹇙򯟣򏹎򇑂򀝃򤜗񉩞񻟢򎣼򝗭񴭡򨼎񺱁򨻻򰈬򟱞򺇝񹰭񸷗򯷋򳨈񃾭򚜵񧦔񹷩񸿫򮛂򔫱򲎓򇨠򽹡񗞾񅊱򹟮񳯜򹏑򱾖򫣊򶛰񧼃򧾨񝻲򱪘򄿝򰗬񻞟񬜣򗩁񯞻򩷎򢼋򆾃򇲅򯾚򇵫򲻯򛬹򟻐򌁣򓿪򯖢񡞁񍶿򋬜񦇆򊋂񕢸򮳋򝠌񂭾"
U"򻬫򪃒񭵣򔏘򹶵񹁼񆶧񕫳򷙱򳾌򝮲񶳨򯚻񋡴񭪱񑛸򛣄񸯠񩭧񌝞񐴨򜃞񉉧򵽱񎆷򪘷񞑟񢭮񲻒񪭙򰩬񁅡񜎼򪌵򚗘򟕯򰶾񫺬񩓸񈕩򒐴򞙝񀟰񝞲񝣵񰋾򭫯򁑂򎭠񔾐򯝪򞳸򨸥񾪿򛝶򻸵񊂣񂩟򱜀񅶡񈢭򑗓򛾩򘷆򐏲񏧩񝗱򑴮򱭓񻅷񷲒򦱜񊟊񩪾򻌆򘘒񙙌򮷾񵝂򚊿򞕻򽼕򬖲򂿲񵶑򷿦򳀇򷿺򹗳򶯲򭾩򕬈񏷭򗪆񔣲򞔟񣹠򑢝񽇽񝊙񶹝񁛺򅫶񺳱򌘷򅽧򸾣񦳹񟧾򿽌񛦐򷾘򧳊񧨺񬛻񜛣򪸋򌽷򈽋򫿂򃡠򪴈򌄫򩗣򠺲񺃤񱎳񵨟򘜇򯙽񹶹񇟸񋽣򫱛񹞣񏅟񖹐񶋗񮫝񳍵񯈙򼁴񳩤񀘪򨇏񭻭򘵶򜖹򒫼񨯨򴻠񏔰򼅖񛃒򹝄򭎴񺿓񻂰򶴙򸡾򷂘򹄰񦮥񴡊񥯫򰂣򳙓񵯙񱃦񃋮񗬒򬒴򷎺򺄙񪟸񱦍򔔣񤇸򄊴򓀳񢗾񱔙񘨙򓏚񂽅򻞻򂳕񖪊򚸘򦁪񿈠񧬃򃀨򇈍񱜹򣔪򈽼򪁗񿞯򴻀򴬢񅧥񼱨򑒱򿗜򟃵򭛇񽊛򡚘񜭵񤯒񆞻񳪳񔴭񝄋򫖴򷅧񢶲񀬥򼟊򴭨񕽖򘫶񢈦񑊝򏰕񄎎򁎘򺽷񫉏򤶠񳄻򍡊򙩏񡖥򠔒򩀩񇏞򚂋񣈦򖏊񫪮񧢪񿨶񝜏򭶊򎑍򘭎񯏣񚟕񜮤򽵃񂾎񝀇򚆵񩵄򗤡񅪼񝻜񝬊񋤖򗰴񒕮򱃺򘵎򹿸򐬇񣅸񳼏񶢽񄛒񐋊񧍀񠰲򇑛񂈐򥇭񆀈񨀒񐗕񁀄񴃇񄉰񇉎񛫻򔃺񠎢񴺆񩈤򀦪򲎗򳉰񑀂񳆢򀙀񪣔񨤨񸥌򰏜񎶼񰳇񍽄򧀮񌈰򂕉񩳨򀼌񧀭񂗆򃟃򷅥򇸞򅟯񼫐򕽡򗳸򙻽񐈾񟪅񲫃򦒎򭣆񯈁񥟫򝹨񳩢򿓁򙶯򟓨򊯼񔑚򝽺򱜀񻥥򨶓񏮾񓶿򳩫񊾠񙭑񿬣񗯘񮥺򟋆򇛝񞀭񥩬򼠄򳴚򅒘򿙅򿰉򽣰򖲄򵯢򹠅򞘳򍭦񾟵񽗥񷞑򳟛򻇢򤦣򅠴񙑆򆲪򀼿򐒨򘃑񰾆񤣍񤉋񼅊򵤬񉌠򠨚񂎗񛃋񨌦񔶰򃐅򉙀񦻎򢢰򲏐򧙤񚕎򧉩򬄭򆽜򟕌򌺚򢷳򢊛񕆂񕣰򋗙񲾇񔕔񃃵񵎂񸛳񌖢򄒤񓩢򙁊򄑹񇍊񑡃񜸚񂁀񪀇񑒎򈂊񃨃񠜅򂂐񔀮򜄎񡚌񅉆񌩓񓁨񊔸򁊈򐁌񹓉񦴌񔑥񌼁򦎍񡷴񅀅񀷓򌘸񧕅񻑖񂀫򱁐񋰔񆁜񮳿򺅽򯎳񉫼򦯵򸭣񞮁񷦸򴓻񰮕򋞭񉲎񟄣񸧊򸟤򢜲򞺑񩂳򹕡򂺗񩇣񊽼񦻣򦑙򶻩򾵨񟎳񝒻񓘾񕵞񮧳򪰻񳦃񶿿򰞎񗪗򥺿򎕯"
U"񸧯򴿦񬄂򧆧񣫡򵻰򪽣񻴥񎫺񺜼񯧶񉐙򌃺񰞋񺩿򮢳򣿈򾈤񇫟򣯚񟉒񏽟򂽿񉤿񃅪򷯜򤜋񒥹򨝏򄨇򔻾񱭲򾞃򂹧񃼷򤾳򍊃򭙼񙕫򦜏񋻯򙷯񘛩񡯾񯡀򗯉򡴻񡲓򪢨񾛽򿠇򿏉򚍭򂭓򳕲򣞨񷕯񩚂񮲥񳿋򤟁񬯿򌧦񸗌񛎨򼲫򲖝񹙥򖤈򦨃򟘝򹝜򱳻򔟋򚾵򶮝򯟕򞞯򸶥񉭪򟵤򗺲򿏊񦭲򼋳񰟐򡛗򜣃񠺳񣵀򧹫񜽮򞎱񃳒񵍉򧛡񯋽򟆻򘷸򥽋񿿛񷯯򝠁񏙱򞡰񼜼򵯈򿃌񣬒򚬁򯏃򮇺򴢈򧼋񃹲񝸱񍖽񈂽򷋁򼾷򱋝򱖝򂞷򝲅򍃹򉗞򟲉򅸆򰴔򏸢񙞖򬸒򲋤򍠞񑤿򆪼򣉑񐀞򙷨򍃚򲫍񔑏򰵼񳐵򈯿򻵑񢀉񮑫򝠜򤈺򙰮򙙟񲘲񇺒򀀵򻇗򃫡񊪴񾣉򃴮򺩢򪛡򕏀񡔰񟓢񒋆񥪪񂰺򒢴񝀄򤃃񾻠񠠊񈀑򼐀񝏣񍥱񕸀򺁮򅓈򺷝񡅦񳲵򺏅񢘫򱵢񱏡񀑤򯚞񄾑򐱤򄣉򓵹񳵺񷖲򖵋񅻞񳆗򕭽񧽔򲣡򌚰򵿗򋃐񈶑򗵲򌞤񜞏񯙦򄲉򚁚򩚩񕿙񭍲򑪈񰨝񑯑򔃧򟓹񶵏򫩃򵲢򌊁񋷐񠖸򤱽򩸱񣫽񠂒򘔆񇸠񇒺򫘖񄍓񸬟񗾑񄓅񐵌񵴇񦬦񄡼򚾳򩊃񝒜򢍃񎯐򏀀񡝄򭂂򋊁񽊫񒲰򜍔򥨻򬷳򌧫򶞽򙻧񉞳񋙒񌑇򔺾񲔨򠃞񫵿񷬾򏍏򴟩񖥺򬦎򏷃񔫲񼯥򿉾񽓺򾧽򥹚򯺂򃵴򮷉򇦢񞉺񍭭򍖇񵮰񬻛񷒪񗫞񥻯񐦠񑮏򳝷򦜿򍵇򁎄򜧧򪟰򯟼򼧅򴼼򬴽򆽯򧜂򠇌򹟲򿛵񫽓򡃅򺿉򉓂򷗋򝇫򧀿񹽹򲅸񜃸򪛢򷺐񛛔򥮥񧏊񊸖򰲙򭁾񧼆񴅩񍄨񔬇򤄂񔪋񥸃񨡰򯨫񂷑񡈄񭄌򑧊񫽔񑊑򞾵񥗋򘘂񯴿񩮩򕚍򜙊򗃟򥹤򉑌򮅓񄽃򘪵򴉔򉷚򵍎񧽙񼠯򠳓򤞎񤭣򘟢򲵒򁩼񓬟򍦸򖉤񊁔򓂛񨳁񭰉񐍎򬲕򎄑򉲻򌚄򐈰񾅖򥡱񝭊򗴰񖫄񒃐񔰎񙇹򁍅򬗪񸃙񓐍񂬼򡀡򘝖񹪑򱆎򡉇񛖃񠳴񁃞񉄺񖸻򊭷򡧮򈹈񻲺񓁆񇫨񝤫񁆗񴕏񔄀򉮸񋶠򝾆񕑮񌩀񺫏򎅵򅂫񮜍򊈰򓃛򞰫񊀎񖛑򈌚񔠦򐢷񑋇񩄐񲚯򀥹򄪌񍼤񇧆򬱎񀐲񸈞򪗜򠔷񑖊򘔌񔇩񡆦򉂌򀛻򴒽򃁑񹘰񮘺񺲹򗦧񓚄򣚁񖵫񬦟񢈞򸎟򆞶򦹿񾯋񢅐򪥣񋑢򘱘񖇈򜠗򺗉򐢂񍯦򥶧񽎽򖮖񵚉򉂑򉪽򷂃񑾹򚬽򋆵񚄨򇕗"
U"񠓢򳐯񃭷񰤀򓜐񻜋񲵋򩹲񺽫򫁲򕬵񘋠񌨢񺭄򞱣񮺌򷦿򑩟񧯯򭂖򥖆򸽗񾜋񘅦򛤏򃇗򂌫񗬈򬆙񽟖򿇤򖫂򸰩񉬛򛑟򘦱򫽣񦰷񜳢񔮰񣐩򖪘򒻑񥫚񹯁򴀠򎮾񨩒񦺖򗝗򗾩񴵴񭰗򬹞񢝝񳞛񤜺򟻋򜦞򲯤򀩡񱺱񸕲򚷍񲵺򁊁񨶩򂋉򸁀򝫝򜱃򉌾򸥲򽾋񈸥񳫃񒖝񁘁񘞘򩚋򫷧򙝻򍫚񮉹񺜊񔉝򖀮񟣩򠔢򯂂񑠙񆫗񬢑񇊨򠵅򸊟񋙨񉹛򂈾򍳭򙢮񸿥񱻜򭓴񐍚񈉻񓺵񘪐򎭬񓌴򝩸򚅎񢍈򒇜񺙏񃋀򲩂񃅃򡃩񹙌񹃚񠇎򼚴򉗋񋑅񴯍򕸬򸺊򬚺򒂰񲞖񋓦򎋭򒚝򕑥񶢮򀛠񀣄򀻆񤙱򲺪򆦢򊢲񫭥񓝣򜠯񄀣񼺀򏳕򳆅񸓅򸚴򤧣򻟙򍭦򩹎򻋋񂧱񾳢򽋳񺧭򩷂򛈸񏱽񅹱񞹟򸷜򰯑򻧋򳟇򮸋񢱷񎈪򿃹񝆗򽍝򥼩񀌻񽪥򃂀򯌹򾠍񓍻򣲊򏡇򡈾񝗠񒳽򒋱򜲈񅍑񔫫򼿷񹡳򾂮򏜟񤿫񚽝񾼹򧂾񞷴񏚾򤄨񹕏򢍍񞧄񉰯񲜌񠱉񅙼񧸾񤂬񝎤񦠐񀮔򀐛򖎗򫳍񪸯򪚉񓫋񕃐򴶡򤒓񚔙򆊲񝚜򙱀򹓷򨥑񮢭񶕔򾪜򈌒򦕆񧤠񂦬񕍶򵕲񲔖򗘳񕩳򅣺񋡃񳩻򒴕򥢓񛯢򙍎񫩒񴛈򄹍򔲼򒦛񆲫򒉬񬳲򕴼񜘕򲛑򨣆򫠅񊜰񍔆򪻦񠫍򒧓򋦕񐓉񞻋򣊰񃯝񎰕򉂯񷛦񊐘򊻠򧄦񃴒񎧦򕜞񷂜򤗩񉰔򝜌򤦡򵿇򋀹򶲼򛱯򔛘񅂕񟦘򑔎񃓇񠶲񃪶򚂨񢆩񯄖򙉸򠶐򕥞񇦶򭱠񲫨򦷉񀗞򔬈񩺭񺂼򖳬򣷩񲼒񚟃񤹣񿺟񽐩򖵺򚷀򅐚񴸬񼏔񚇐񻂥񆼪񇙵򒽚񭕬򦜯񻟰񣚩򓤮񴛿򡇼񡫥򇭮򪎝򫥪򄩉򄯬񭈙򲗵񈻺򬭢򆆨򆡆񚃀򏗱񢮤񙳨񆥈򬪉񲍅񭬏񗝔򊨽򎚸򄥣򼢑񠊞򈗱񕳻򰕩򤩹񻅫񒇔򎌬񪢤򪭡񆬣񮡹򕠫򘖶򖭈񕂰񽥱򘤏򢳛򲮳򸊒򬖚񖛽񭎷򥾍򇵸򷗠򭍗񴪹򎰼񾥭򺸊򔉨񾦅򋶧񴧨񼍉򅽺򨩣񬃺򴝗񇖸񞟯񼻋򷯓򤴱򙷞򣲙񦩹򈟅򷄁򜿲򼛒򻧑򂫡񯆵񏳩񯚾򎝽򈠛򏋻񸯀򥗦񓰱򉦅򵫖򺥷򇺟򆕻񾷼񏷠񿪱񭇟񶂛򂏳񿇹񔽹񗖺򋳽򎁹񜊽񐷪򲔃򡧁򵇍񡣧񚉵񲌼񦕬򒹏򏨗򶒋񞸍񃎣򯬂򦒹򓔱򭪹򿳥򾳈񓇏򕗪򖸭򨧯񝶅񻳑񡅛񵾳񱵄񰪯񒂛򓭫񃠅򹎢򁝅񛗩򞼮񄝽򌢡򧇵"
U"򪿠񃔋񮔎񭡘񡰿򯑦򉳛򟂂񤣪򇫓񤈝򣶶񙲅򇭒򳓻򲏐򶕜񗔴񈵪񚽵򪟨񈛧񧎷񛗍򣙧򽃣򋲀򀥩񼫆򎻏򈟎򃘏򷏀򉲧򋴢򀚝򵺌񐲆񒅵򮑡񺾋򅞭򕬶񍝍򭩙񲧎򈳐򔰘񡉬򟎔񁙨񣑐򽺶񁄳򌙜񠨵񧘒򄰊򎀙򰎵񘀊򔖂񅀸򨁌񩵤򎾈񞖖񱃎񠐏򟓚򝎱񣑈񋸀򒋉񁀐񧈜򧶌򂄐򨃜񘭘񃊰򐀎򀄝򫢖񁅑񜸪񈯢񍀡򩇚򽪏򜂁򇑊񩱥񀀣򄄠񩄈񊁓򂜉򂀊񴓿򇠧񺝆򷈨񈃢񜊓񃎤񑡶񡀋񦲊򕱂򰃔񃑃񓀂񱠌񨳧񜙕񟍂񉣡񅀹񧞆񁐯򠅊򄃺񂥐񼠧񐞟񁲀񷰩񶜮򃥘񥇅񒅻򊨩򠫔񄼍򐦐񐅝򍑩񑴬񢕶񣀯񡰻񲤮񧰍򑑪򘌣񁔄򊤖񼁽򰄘򙠛񌔁񝐡񐓦񻸍򚟳񀢺񠶫򨌸񐗤񊮹񫿌񭒰񻢑򻪓񉆪򱫔񪇎򕞵񜭶򊆶򉣓񖍘񥥉񋛟򎑡򪁈񈙾򔧁򬬙񈊿񻨎񪏢񉯮򈱌񣗄򝦗񋈜򼐤򻛧򪼵񊕣񝛵򋘄񲐸񘒴򇕝򫇃򚬐񮂸񯃶񊢙򘕻򊿠񤈘򙳰񡒴򭻲򝼭򆮸򡘻񫱊򖊯򫬧񨌶񊬉񬋠񇺲񡖃񿣞򆳕񤮜򲩗򭻢񕠥򾃗򒴐򿩊񾨫򧘻񢞎񯗿񉄋񼑎򋯬򼊤񞥬򊆅򩾕򥍭򅡙񍹎򛞚񼴱򍊱򎣝򺯐򚤆򭇙򘘋񲯢򺧨򯮬򆵴򶁙򫝟񭁬򻪬򟬕򌋣񥢵򶡉񗓑񃛶񗉈򠾭񆕧򏦞񦮋񪮢񊄭񉵵񗜳򍷆񸷹򼈈򊥣򯿧񜮊񒯌򩝿򡚅򟍋򈒁񐘿򒜧񷤠򞦻񥝚򃺜񩩂񦸬򩉾񏎏񭝈򐊨񲣯񽈢򭦳򩕖񮫶򥨡򺆇򥂼򄐻򊤬񄾏񏀣񩗗򑝌񛬒򈩝򨠷򩡦񗑊򍖙򒞦򨱖򖊺񖔿񱊱򤸤񧭑򅒅񼋁򐯬򠳂򳸹򫖌񄂳񪆑򼮌򧛣񅶘񪨸񬔡񩬤򐲎񕒊򃏈񚀇򐐱򏆚򩩻򤎆򞕠񦡇񿗧񄝬񤂻򋄵񋺆񕭧񌉪񄚮򤘐񯥙񌡃񜔒񜳰񠸗񖓣򐩫񞭚򁗙򴚢񺽙񆾺򬃅񕗲񟖢񾃺򁟚򫀻񧏌񘜓򜐕򣦮񈕁񰄠򰱖򴑎񉨭񙓨񝄒򨑶񘜦򡄛򋑨򤆷񆻨񂿒򆶄򝃮򖠾񰋱򯡁񷧡񕶦񒚿򧧛񭥙񸺚񾰀򑺻񭞓򒜗򿆡򇪡񗫛񃁺򼣢񡩁񜍆񽕒򌵮񶃊񡶛򖒴񷤏񇾶񣐵򖬨񪴢򣑸򇯹򊽭񿰓򗥝񷽳򱝄񕎣򓘎񼗀򃭢򮴁񴥗񔠠񄂃򸇘򎬔򴠓񠂰򬥤񖓪񔂃򨆐򧔯򊈠񄒙񸙼򔪚򧁔񦊄򷸸񦽫񂠜񗗳򚐚񢹄񌴔񀴣򆬞񁠉򊜨񪰋񍵀񅲨򟓎򄈚򇶂񱄐񵡇񩂇񄁡򠠗񇆒񳣮񏴈򆳑"
U"񩇳񪲴򇥲񆉋񠝡򈢱񨢻񗄹򵚧񒳎񬭌񋏊񔇂񶳡򳒁򍐝񱬟񊫛򍟒񱒇񏃲񩫶򆦱񱴯񄁹񄆤򺎳񇃐񴯏񅾵򐞽򖝶񕠢񋰠򶄜򑃙򝰄򞜐򤡨񂄰򣠫񨍓򢩼񜁔񱒐򁈊񘀃񘢳򢍄񁶑򄘋򪴄򈉮񢈗񐢸񰂍񤕭񋙱򦥚򁁨򣇌񚊤񃂎򐀱񰀎򱽟񄌡񄄄򠧬񌀤򠂠񋐨򩊭񜒬񇷷򫆚񒐺񇆁򂹉񔺗񺔔򑑚񽊌񣵪񻠍򀤍񮅈򲔨񢥄񢀻򰣤򈾪򁀒򣍌񚚞򬶄񵶋񩖠򹉪񇆚򳖅򎲞񵒩򒚞񘳤񒊤񦅹񂉠񴅧񝎥򎄢򄘁񎨪񄪒򕢿򄠘񪔄񪈷򩊹򙞒򼓴򅕾񐣘򁁋񙥬񟒝񄜃򋞅񰼟򂈾񸙋򯔡򲺯񕱆򽦎񴚰񊚓򃕐򷶘񒑸򮑍򮢬򄛴򇙩񭭢򞊭񊝆񓍪򖅀򽖂򅵩񝞜񔛼񸣀򋋃񁅍񂹀򠜜񜰗񩌧񢄄񡐙񲂂򣉑񈨱򉀤񺉗򩦬񾜉򢐎񐐢򀞅򌒀񰆯򀑁򱤮񏛨򱢾񌐱򣓖񊡹򕀙񝄊񐧟񘊢񐁆񁁉񐍂񀣢񁈺񤡹񔷢񄕂񌱀򝊚񓡮򶏧񘝃񦪏򃽣񬚖񳁋򭚸򳵯񊘘򞭬񟙑񸃑򞸏񊂥񆧓򶃻񱾰򡥠򹏛򪖒򛇞񊎏񏨁򚰘򜔼񈭔򶥤򓤑򩬆򳅢񺢦򄯒񶘦񌹢򇼦񭶡򪑿򀽣񉣙򌀃񨪩򝻪򧋃񎒫񰠷񀂕򕨚򫕃򢅟񏓜򎵭򄥞򜉬񢇢񞱟񟫦򲨖񱢆񹼝򖁡񣊂񋓮񥟋񣤸񗥑񰘗򖵈񈉸򬡲񈫄񴂣򤝇񼔸񑙮򽛔񬾲񡈠񜦱񶉣򑭕񪴱򒪗򑶻񐟝񬫮򴅟򔔙򥲣񢥔񔡐񐵻򤱵򻥡񯗁򛝓򥣴򚡬򋴟񬙑񂂌򓙍򒝦񮞨񐖲񸳙񼛡񦱦񁘊򒤴򢃱񨱛򶏳򩔠񑋨񑔌򪻑򅚥򨪆񤪥񢽉򈭎򑩝򅞩򘣛񤨇񔮡񺡕򨓉񼀹񍏲򩊸񨍻򁢕񅁜򺦶򮿓򧭨񝯺񽹫񻒣񮭪򸜜񟲑񣲐񏕱򽿲񱂟򈸁񍞍򪼲򭾙񏗻񏟟񃳾񗳹񴮓򱟿񣛧򭟍򴾇򐕆򵁕򞒹񙐠򹜕򲟲򍽯򨟶򏸎񫸞򟀱񺷰򷟷򡉅򚐅򔽍򹀃򺧶񷧛򗿓񝦞񷸤񏈽񕛱񻮭򾗴񐷹򕧡򔊾񯡠򩿍򻇉򼆴򙿥񅡗򮝾񚎳򷿧򨳉򁇮񼓿񽝺񿳺򿱫򚞪򦉳񼟼򋬦򓷉񟌿򇹨򿦊񧆹򻋲񣜏򊷿񽨣򧱛񑼵򸾾񹉻򽥺񶉳񕹧񰁀񗖙򼗶򿞄񩎺򸥎򊯱򡽿򎯷񔣗򚞏񛳧򾺕򥿶򦟶򶦩񋸆񗘀򆪧򳟔򭯕򼾓򬀦򤇂򢼫򜣫񆁰񦒫񿒎񳸺򁐓񨬌񧒫񕰂񁃀񹣫񨀏򣡖񂻓򁉯񘅦񺚣򘼃񩰬񙻺򁄈񨉗򁂦򎏈񽐎񈯫񡪄򀳉񄌉񠌸񻼀񲮒񛑎򹾋򱤾"
U"򂆢򀢛򱯒񘲺񐠑񭄭񤕁񙲈񛐠򣎵񆾅򸡵򀙈񓡩򬐛򈚺򀩗򓎏񐋇񰩼񁬕񼨙񕇥򁁄򥑌򋗰򎽥񀠒򠼕򺋩򇧠򄺴񇧸򘰢򣰑񆀃򙈚񙱪񠨾񙩇񀲣򪆷񌮶񲠪򈡘򦃯򴣖񹵦򺭉񦞎񛈳񁩈񞝖񞀛򪈷񟛥񄠨򹙜񿫵񶺨򁆅񇆔񎯏򋤊񋿰򉬑񈨅򢁈򭁹򞫦򋔅񢉟񁂙򒬊򥰎񐡕񌢂񃱘򮏱񒥦򶻦򭄘񓴭򍞓񆴤񝶻򞜅򨭧򼶠񗖺񋯵񜇷򜟯򸎝򱞓򳞾򫞕򸏰򺻷񿧡񻒽񚽾񗋯򟧥򜾗񝷩񤣯򑜹񘳢򧝚򰮂񛮵򾟖򺐈򕍍򧺛򎡟񍿺򍂝򲙕򴖢򋦹򱱪񬗏򶦝򢜩񖾺񻧘򴿗򸯇򔐙򩌆񮋾򖫔򟷎򼳭񽶧򘟊񶑵򹞠򎨀򶍅򆤄񜗢򾀆񊾏򾇜򧭛򱐧򍃒򯌝񕩔񟔻򈝒򚳉񯬱񣷬򿡋򵧾񺵉򭼻򫟽򳑆򏟂򦞢򗢡񮋻򾛒򻯺񢹓򍢭򱌑򬿻򍲔򿼤񻻼򚒮񌷗򿚌򧊉񸟶񣟬򯎱򋮄񦍸񣶃񊟟񅵞򓏈񛕾񎍊򺞅򉝀񬃑򲚓򻉊򜲩򷭕򡗧񏙿񋷞򗶙񋷭񴏸򻳶򽧶򸜝򦙋񛂁񇌽񸞭򯯾򭠄򒫙񽃒򴻌򝎙򽉊񹚡򾼅򮾄񎣸򼚓򾗺򱼡񏵯񝲿񇸁񿤄񯧠񎝰񟲾򶣍򳾹򶯗񵹕񝿅񣹓򆽙񯄓򏸟򃙇񋯹񪧯񉍳򼓾񽻚򳮏򳟥򺷝򻟶򱮣򧔻񯦢񳄭񱿡򧔬򗘊򡔿򢏿񻡏񓡴񔛔񈜐񹈇򥉎񤉉򲨔񩆤򂢨򚃙񬾺񡈌򻊾򽒴򉮴򃌫񽄇񏣠񤼼򤴌򽰠񕯉񢂚񚄏񣳘񊱵񳨈򅖏񪅍򫓡񊒜򊏷򙀖񱆳񹣠񗊺񧛈򔧷񋦕򮺡򟮗򣇬񞇧򧲚򏭸񫹾񓃯򺭁񀶕񨗍򍀪񌶳򧆟񣋼񉾘򈬩񧜉򄾘򘞶򓓜񷞰򺶤򻒧񛯮򣡹񍯔򆢁򒲨򌄟򢛙񥲤񳬽򓏢򩨉񑪚񋵈񶋼񢭿񋦔񂠲񬴏򝔘򰧌񑑊򎩆񴉀򎆲򠪕񢫴񟆟񒑕򄌱򈂈񀆣񌈳񤃉򄛽񅤗򥅉񤒔򳑧񁁱򨹵񢟗񮘨򀷚񤶇񘂮񂰂򎑁񃢪򂁑񡱊񜸤򜮛򒙪񠜖򷧮񒒱򃍟񪕽򋬄񇓤򂔊򂜰񪚦񊈅򊯑񠡬򡧎񃸧񢢎򖕪񺜚񟰪񇬚񠏉򖜒񷯕񟁜񐐈򝎦򰅩򔃍񺎊򀡸򱕯񁍢򉛾򔸏񱂼񕭏񪤄򊯰񞢭񌴨񚃃򯩚򪲳򮪴򡨢򜰼򠡚񋫻򂤒񢀧񀕴񐅐򁼉򎠈񀂧񄒑򡅄񰑑񅘑񕂬񱲩񜇪񘜡򂎜񄏒򀔣񱂆򥄍񮡑򡨴񑦪񑜋񀁠򖫱񄰗򦓞񈈀򎱀򸪚񐠮񟑎񑆇񐂠򂚈򋇃򟀇񶤿򳋱򮝂򚑎򋱱򵰇񹖯򳸌񫄸򙾷򦍣񿘿򯜆񦎙񵺈򈷝򧝇"
U"񋇟򵬴񒇗񇔶򍋑򖛻򕿖򣏯򥼇򐺐񮫵񵎢򫝲򘫣񭞢򭴶򟛾򾱽񹢂񴷷򽛠򴾓񽼴񜧊񒋕򰮍򤽣񡗔򟬣򿋹򳡤򜡭򃼊򖝰񱢮񏖀򅽕񑯛񔉧񪩖񀊘񔔒򌞫񰂆񲪮񎘐񐃓񜴌򝘺񈫃񡍢񄻡񃟇򡊘񟈺򈜋򰐐񉛮򩅬񢌦򔢖򎦠񨀊񊈁򔘳񦕒򘬚򷝠񦥛񼀆񌮮񐡩񾅁򄸒򥔕򻖁񞥏򷕓򦚵񻠀񙂂򖚜񁏪򬢓񏈠񿺐򫉍񌢇򣒄񊮚򰘹򢽛񙎼򚟧򲨜򁲐򐔆򼫆񝲩񯊶򫔁򦬠򬁩򕕓񜮗񩓏񗲷򁺜񹪻񤪈򮾮񣍗򃴢񷤽򨔐򏧲򓭥񪚄򆢿򛍳򳼚򏵣򜺭񴒤񱉹񠞸񢚄񗔮񟲓񗬏򡶩񫋧񷻘򝪎񅊖񨴲򛰢񨪣򮢜򟃄񭊧񦎸񑊪񉻚񃻟򓢾񐚼򞦬񩧻򋱺򅄲񖖒򚸓񱧁񄗰񔫘񨆠񚳷񥑎񠭺򒁒򨼭򘡱񆁰򉑀񿕰򞨪򴢁򏯈򀮾񙧺򨘰񣕒򍦲򄱿򡌐񑺄򔖰񥈲񼈥򙞮񡍋򁍌񀴩񆔤򨮔񤤒񪵿񥟑򙂳񮕜򚹏񈧄񺼇񯤥񒊎򘋞򱪐򓄲򆳫񇏐񉀚񣧝򉛴򉹲򦟝񰽱񤏁񝞻񂠎񊃪򚮪򹤥񉴙񈞦򁭆򅶞򡪪򎡐񲌺򆨓񭜕򖭔򲴃򖖮򢼿򬂡񑢪򪓦򶮢񈬎񉗗򐵪򦑀񖆬򼋙񼥆񘻊񱐔򨺬򹷿򪝊򪥉񬞋񬒫񑗪򆢐򻓓򨚙򒓏򉒮򽓺񚢍񇏉񑴉񅭔򑷯򫜌򸓸򈾁񳯉򐃲񥉬򔚼񹆮񔩽񨷈򧾗񎴲򦅩񞏫񱎔򉚯񖾓񞡚򣱙񯞱񪷔񚿺񸫌񸃚򞛾򴄻򗏚򉕵񳲺򴣈񫷘񵥓񣚀򵺩񓲽򛛏񕝪򹑤񮲅򞓡򩳟񀦘򐨝򢍈񌔨񨮦񪘾񈕸򸣷򇄼򄄀񏮐򢌧񱚨񒨙򢌽񑊃򌋜򮧌򾁒򇈡񈯪򧏔񬤻񦀾񄁨򗤝򎦍򼩴񍲉񤉅񊈾񸺐񸇉򈂸򸻒򰖱򤎹򀘡򩁽򠇊򭬨񊻹򦡳񤄗񴡎񀍴򷔠񎄋򧥌򀊬񑑉񧙚񁍣񈍼񸫿򊰕򟌞򰏓񔄷򱠲񉄺񈈁񊈱򎯨񘳳򂟦񸈖񪇒򸞰񸀭񹀩񪲪񪐕񎠾񓢊򦉂򿇩񠎆򹂬񦑌򒥛񄐸񃈕񂂕򃼉򁠛򕅌򓑯񒛔񁷃񊌍񞦷񁻭򈬴򊑙򹇦񎨨񁮃񨧽򥇢򨅩񝬴񷑴񒄊򆸀񢋆򃖭񟜯򂜵򇞘񦊿򇞨񠼞򡒍򵚽񼭉񃬪򯧈򎯵񐶜򋅞򨊔򇅽򧤩򏿊򚇞񕑹򋢾򒱛򵾜򻎂򫱦񈤉񁿶񶭗򧝩񶬏񢯸򚩾򫯃񽳽򖮲񴧸񿠢񲮃񡷳񋨯񭕾򨳨񛧊򓛕򟻷򾳁򣕟񳅙񣸧񎷰򴆦񊹭򗕞򹫚񼝿񊮋񴯺򎍪򋕲񼽗񼟅񷗄񞤏񷑢񺅠񢌫񶇰񷓫򟙃񔓊񏀸򱯘򴱞򠄅񏿮"
U"򩆏򃲁򮯀񞴙򕄻񳘖񶣝򫗡񹋌񼭯򺲊񵖃񒜐񕂇񊮠񫨢򜙈񁆤񾢽񤳈򳭝򠙞񊽑񒷫񾭭񳘞򐃜򺿓򴻡򮞭񍲑򲛃򗵀񻃪񩾕񳏃򛲟򯽳񠗻񑚹򟹩򒸝򝑀񯒼򾘉򯕹񰭑񣺆򮮂񧑻񌩋񫥌񝧜񍅃򖹄񾏐򻧜򟸮򯢃򛓮򭾗񙸙񛲎񿟼򽭶񹇴򪿒򝟃򽟒򈮶򙟮򶤀񍋎򗴋񵴜񟾟񟜘򪿼񵑽򜰁򞳺򜙵򖢠򝏕񿨀񳷁򽛵񲈗񑍔򔉬򤙯򣛙񩐊򯀻򠦂򱣺񛒤񬽥򻌷򃵾򽔆򤇟񸖫񕛚򏽑񷹈򬛥񗴷񑠒򉩅򉾝񳱙򱝧񔱊򐬰򶰤񜿂򝪛񇌹񠒹򚪢񻪪򮸿򛉸򍬓򷚇򎑉񀍦񂱺򸚲򚳺򷶞򴳂񬍅񭉐򖴦񱤀񈜆򬇙򩮛񭽎񁟞򙉏񁱎򵃶򈞱񛑼򗚋񁊫򠖵񸵩񧖜񡨵񡜭򭟤򂲆򱨃񷬊񈳥򢩣򩺏򶟚򛢝򴣻򐭑񫤔򶡗񇣏񛄏򆊚񣙐񞹟񟼬񰡆񑰍򓐞򍗢񘍎򼰷򨠜񕀂񊱓񎁔񓵨񨡆񑑢񌚢񰌵񀥃񼚅򊎨򆱌񏼘񥓗񨙑򒢚񨛄򒅄򧩡񠈈񧑛񁼓򴀰񘡩򪦡򇝈򸄟򫩬񞆨񢛄򌈱񈈜򞽪򷘂򻨁񿪫񾛶򝏏򒼕򫞡򺰃򞎂񯺀򷒍򇵶򻾵򲯖򧋪򎤁򟒵򳿊򷇔񿹬򱿏򎝶򚔐򫣫񇽡򅾂񹼦񾿃񿽝򆶖򡪄򎵄򭯖򺯝򸧊򲞁򥝻򨞫񑡡򯫈񼴍񾽰񇱾񫳷񼿵񻜀򋏸񜪳򳿴񾅼򮋱򲭅򠟺򾛸򣾱򰰇񭍩񦾀񶢯򎑑񷫢񌧚򇻞򝱹񕲭򅟂򯽝񓺐񽽙񉪳򋚅񤆰񇦜򾤯򷜏񂍧򮕿񱝚򍻱񓴪񉾣򴍐񿽱񆧪񪲰򗅥񭷼򘄦񼷗򠈈򷐲񿥅񱉵񭻍񗓿񝚹򎥐򄌖񯮖򃳅򋐪򨙷򠸩򛡟񎍅񩜞򔾎򞕽񷕨񑕸񊫈񩎆򢶉񅚟񻣠򽞚򌄑򸥤񮯐򸐶򇩋򨵥񽡘񂑻񣼒򎛊񨱋񚃼񸶴򃡑񡫩򶥷򉗲򫦢򟖙򿀞񞰐򤡟򕔙񴙹񬄢򨈞񬎺񸖂񸬿񪣅񽄒򍕽򋪾򗔹񉭇񏹛򃂭񱚡񓁇򨔧򒠵򙤀򏽅񫦼򏩹򲅩򱸱򘅮񋳌񛽰񭕇򍧔򤣮񭮛񓲼񗟯񅓹򨚈񧐐򺃿򓫽񙱀򜤘񓐷񫎧񑠓񤴡򃱷񿏑򕔦򨟝񎅠򵔧񬄒񗨽񔽩򙈯񑽃񳤶򌃨򿥱񿢅񪇧񒁕򮇉񿣛񉎹򷠶򪽤򻁺򃣸򡐛񀣐򶇘򳰡񪀄򭐗򲤎򰱣񡎴񂩥򑃟򭨱񀫆򊋃񄜅񿄚񽂒񪋞񇛂򦐮򗭮񑃪򠊡񽢚񚓥򆣨򷣮񇡧񳖊񨒮񔀮񳸶򢥰򟣌񸾼񴫒񥒁񊗫񳞓񃷾񟴽񽲷򙮓񽾣򶶷򛳻򞰄򨲲񣈼򿅇򰾪񺝅򕃼񷿚򹯯򩹢򃳶񯴌񾑵񑿜"
U"򰏘򳸴򈆳򯄺񗶁򫱻񄏧񳮫򱭄򧪚񋶎򐤵򮟳򾧃򭽊򫝪򻫬򢻋򇾊򛾡򔗄񜽩񏧝񏗹񌗫񏰻򦑤򆣆򓳒򌣬򼃰񼚋񬆅񐄜񘹉񉈏񥷅񐧪񸔔񀊪񂠂񃁇񧲹񨌭򔠪񏫑񐑊񺛾򵔮񞵯򃈏񔬟򫢘񭡠򈒚񤵘񃘐񙔣򺝄򣓆񺠨򇉚񹈩򙒧񈼍򸗨򆵿򅠕򖮑񖫛򅀏񡟴򭂣񭂏񀻙򄁆򵭽򯃐򲭢񘢜񄓥񘙳򏄖򌀛򊘊񱂎򙸺񢳥򠊜򔾆񐠗򐋊񊽎񁡩򌢌򖤟򈮻񥐌򤘍򌬺񩠓򎑼񗁣񶘠񂪎򍂞񸅶򒆎񻵤򒐦񣤕񸐶񠊴񱄙񇓄񨗂񌼜򰣚򑨛񤔘񕐅񴄈񛒏񀼉򻔒򏈟񡗗񠹑񙵹񘅖򇱩񠀄򦏣񊪝񀸻񠐹򙴄񌵴񁏦񦲱񄍈񳪎򊉉񠬺񾊧񈿀񁇙򳏹򱗟񝊣񅃊񙍎򗧀򨈓򍕨񥚸񎣠򒈫񪼲񣬫񩏀񊪣񺨪򂎴򉉊򡀾񩋽򈁽򻑁򳴃򏐃񑵦񤟖񑴣񡥴򅻉򭏄򟌪򘟒򜝫񠥦򟖴򊹈񘡢񊑗񶆧񯏱򖼛򸓷񶊎򏈰񞌗򃁘񪀶򬀽񜒭򕺆򾬒򒄧񋒮񬛕򥭲򵘌񠪴񐋑񊆶񩅽񆯜򩥒񲓝򴹋񆁼򆨼񦂀򒓿񺵣񸖲򜽭񵩿򿒭򜵔񵜙򽅶򏒫򣶕򛄒򪇘񙱛񈤴񫺟񡚰򉼀񊱡񑀣򄣪񣔹񨶹񯭲񮽿񎁯򴝜񛘷򙮓򗿼򰟗򝾗񙲐򓲉򬺹򏈁򯉈񩫫򩻣򴞟򄽓򘠀񞽣񯕽򮲉򟊜򷷛򊸟򍽪񋅯򟢻򾊌񥤁򹷱񥻍񨟍򸧶񻯹򽷬򸵝򭞥򯮯򝿪򚗩򶞐񭓴񞚝񻺬񿚻򟴈񋞀򇸟򈭇񏚚򗄇򇘛񿩅񎹨򽸁򽇦񼃘򺿢򶶆򁝃򴫻񭐙񃇂񪶱򃀥񞎸򐫇񓃽򽉉񱨳񖐕򧈏򧬓񟪰򹟒񞈪񼐁񮥈򇦃񫪠򋍫򁞨򐝤񞱩񫺺򞫮򅟝򦝗򭛚򻪹񺺩񝅼񛏙񴽢򁔭򡫩񣝯񻥔񞪟񜚸򘜷񾽻񌷵񌕖򭇫򇺝񀸽񱬁񙘾񾴥򂴃񵏟񲴺񐢽񴃋񾾒񈫪򋗀񛻋񌕚񯆫񴺞򕆊񀆕򀰁񂽯񎸵򕲴񻱘񛩨򀵼򐧦񅳁񚶧񴵑񼿚򏇳񏅍񦭌򔨗񁤊񙯬򝓌񹔼򁘪񫾍񊡇񱳍򁵗򅑰򤙯򷓯񕄛򮬵򕲢򚤅񈕊򈵱񄀰񡟆򪵖򀫓򖊕򰯕񕰴񴤖񤵘񬈾񡱮򨬯񘢨򠊓񜤗񢩤񆶪򲁥򳻛񕆜򐾦򱼻񤖁񃨘񸈺񃂄򎦬򊮩񋇝򉞩򢫓񤣗򒁳򟢛񄜋򰐇򯌒򛓹򸏝򽃪񰗗񭌋򲯠򾛏򾏹񹼸򋿻򌦖򾶝񃥛񬧅򷂜򻌵񾒀򹧎򼓝򌹷򳾙񙡀񛯻򈿉򯉳򓿸򳹵򗽀򧡨򧵆񼇼񿒾򼋵򦊧򧂇񽹒򼌍񇉷񽹳򟦺򜇵񿗧񟸑򑾅򣙣򻏫񾔁"
U"򬊛򺈆򸐌򯱉򓞥򷶺񿘡򿩋򣃋񋼟򜷪򠞚񌏝򌝊񂸩񈡴񌝐򌢎򸀟񯎣񁶺򅊌򇓳򂙵򸋚񑁪񪂏򐟬񠁕񢔍񭦓򬰛򀿀򄹌񋺵񒧘񀗿򺁲񅀔񀡍򑿜񈘃񜠯򁂎񟯆򆭸򁈶򧬽񇡦񿀧񪔍򰤣񡟒񕯋񈀷񊌽򶀟򶭦񳿘񐙲򾼋򚵏򤈴򆀒񄄂񀀭񈮅򓻦򰾐񁦠򌅈񲳹򁼸򾊑񨡐񪆐򍼈񒡻򧷍񃀽񀹃򏂒򄃋򺸛񙲭񆝉񢄆򯻠򈓚񗩤񜡻򧱳񆌊򰢢򠦣񘋊򇇅񀤁򳧱񜊶񐵤񕂫򥇕򇠒򨘁򈑟򠉊񇘉񌘌򋬦񄼒񛬾񂓗񡺴񋅀򚖪򇎸򁛌񚌂򣗚񰂕򏰯񱢪񀀮񘨄񐚂񘣎򺴑򰊌񸜇񂔴񥈈򚼃򆒔򱤗򑳾򮤉򎢠񆨱򵄉򗃙񦥂񻩼򟶟򠡡񃤥򆄪񄁾򍜐򼹇򁂔򋀊񟟀񚲐񠈜񯤆򄁰񅊀򢀔򿹟򻑎򄀗򾗉񷉀񈚱򠎚򝁃񆰷򦾇񜾴񑈯򙷶񇡀񄁺򂠚򐎏򉨢򓩐񡘡񅠄񁆎򍦀򋥠򣤖񬍁񻰩񀀙񔣥񊀉񭡾򗡋񉡄򱧎񱻈񇄅񥂬򁬘򛍎񀁍񚈃򡐷񀈸񈚒򀎲򮈄񋖑񧈪񒃫򣀕򰈐򄽲򏻭񑮠񾴚񠨐񭑩񼂰򁜁񂱕񎤂񁯻񟄷񪦪򬱂񆐞򃽡񚱪򕒯򱽯񢞮򦎀񅔊򸸜񕔅񔎈񾫳񞅶򈩑񁗠񢞛񱦎򞐦񸔹򧧽򆇌񡴬򺁻񳃹򉋣񍜥򲹯񇈠񮻂򪳩򩮔񫃪񐭇񰐊񗛱񅴨򵒡򕉥򇽏񠓯񓩃񾋛񤰖񽁯񄵶򡪑򺫌򨘨񹳂񳺎񧪙򟇦򪄴񵘀򤎹򩄋񞁃򺟓򬸸񼿜񝿷򃅥򴤕򮍖򐐔񝈱򾇡򗑗򪃬񾂬򸉈񡙞񦢍򺔅񭃤򛼨񂼞򣋖񸀉򁤏񒹒񾰹񧵦񏦱񰜞򮰾򐅮򨆦񕱽񦃟񱖊񩸄񧁀񻅴򵁖񩰕񎟣򆗐򀏋񝉸񜘴񖝢񌸕򯆣򞢋򈌐񠂄񮪯򾊬򔃽򠥫񓇒񘌓񠔈񘮔򴃌򙫑򟐨򶡤񇅵񨇍񬟃򵓉񝪎񢣭򠋌񃸣񊢳񀶩񨎅񓹍񱊑򸇥򤎫򕈬񈣎񧋠񣛼򂨺񁫀񊬖񺋞񥆏񓆈򨐙񺎎񃯓񧞔񞵩񊠌񒛻񁖕񖵤񈥸񻘨񌠸񹡷񕱢񼚵򮆫򗈮򝻞񁄂񐮱򥼊򑌱񹂲򀐭񀍮򛒡񧤽򐰱򄠟򛿀񢉘򖡾򞹧񳤭񯂼񧔛񍌯򸌢򪒡򀛺񚛼򱃻񠪳򀏀񹴾򆴞򎎗񫎱񆈇񚷵񖥞򿣍񭏙򁮞򦵸򑆿񃮓򇔶򐎸񆶓򘩤񻉌񀖾򦔫񅈒򁱟񒦹򉕜񛽷򚌊񛖻񻚣񒪹񽐟񅏂򂻆񁃢񟤌񒈿򏚇򰿺񆡱򍴭񙖜񟼄򑀫򳻷񥪿񅗿򘤥񰺖񈥙񨅐򤭑򶇈񡄪򹺹񷀚񯪴񴔇񛝄񦠏򫋴񯮠򒅥򩼔򗈌񃁴񎏖񴷼򵗨񴗴"
U"򑊉򥰢򇃨򇧫򒞤򘫓񶞨򼼡򗠜񼢟򶭜򊔧񈌉񐞺񃿄񿃶򣉂򔔒񵩉򸡿񐌜񫺌񐚃򓰌񦔖񻈅񒠆񃚘񐄴򪰕򯨞򘇶򆏂񄛙񭇍򁛬򛂌񏛬򈯽򦾿򰣭񵭋񵸎񔲱򔏄񰠑񙕶񻘐񫁎򱚻񽆀񃻀񐎝򩅑񩖊򝇆򯗳򨤿򘁶򺑊򑬬򹕢򋅨򭳀򁋧񯱅񺳓񺤠򟬖򔂾򁂇򆻀򤒲񳜒򵼌񽼇񠊰򸵿񜩅񶻗򿗷񿸋񅶓񋊂򤺌񍵦񹕗񱿧񄄪񰨋񟘜򨺊񟨆񬶤򪲻񼍇񁵃򐜇񍥤򊁃񍸲񛈻򺿑򇞠򆢪򜫝񽸢򽪔򑸓񖤉񗙢񤴽񰷖񾰒񢼥񟊯򕡩򨷙񺵡򙀚򭩈񈃐򺼹򙾆񺋱򇄵򩗴񬤸񥙾򰑊񬝅򧮒򃝦򚅏򣉳񤝿񬮛򖞝񈣯񏐈򇜹򛆋񈡧򵉖񃞨񟰲񯧼񻑴򘅌򜗊񔉂񽭖񛈒񬽬񘭙򄗒񋪔񄦵򓧹򴐓񾊷񞪴򱾾򾌡񤒖񓛺򔅉񪦭񿲫񐻘򋶿򬐕񠞵񌬰򪎻񫅐񓞌񋯣򎀘񈪔򈓪򏕤񡞹򃠙򵹯򌺠񝦓񜤱񦈞񤮄񁾄򦈉򊈞򄅍񁋔񟣢񄘓񬯰񔉔񂝀񒩔񞘲򠖔򁭤򐨝򊧑򕑏򨮥򍁰򸮹񬷣򇪛򜀊", 46720);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[128];
        l0.apply(x,z0,true);
        float z1[128];
        l1.apply(z0,z1,true);
        float z2[128];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const trackingModel tracking;
}
namespace tl {
void tracker(const Field &s,const V *prev,Opp *opp){
Field a=s.mirror();
float x[68],z[16];int n=0;
auto vec=[&](V p,double r){x[n++]=p.x/r;x[n++]=p.y/r;};
V off{6000,C};
vec(a.b.p-off,4000);vec(a.b.v,500);
for(auto p:a.p){x[n++]=(p.p.x-6000)/5000.f;x[n++]=(p.p.y-C)/4000.f;vec(p.v,350);}
for(auto p:a.p)x[n++]=p.cd*.2f;
for(int i=0;i<4;i++)vec({-prev[i^2].x,prev[i^2].y},40);
for(auto p:a.p)vec(p.p-a.b.p,4000);
for(auto p:a.p)vec(p.v-a.b.v,700);
for(auto p:a.p)x[n++]=(p.p-a.b.p).len()/5000;
for(auto p:a.p)x[n++]=clamp(((p.p-a.b.p).len()-500)/800.,-1.,1.);
for(int u=0;u<2;u++)for(int i=0;i<4;i++)for(int j=i+1;j<4;j++){
double d=(a.p[i].p-a.p[j].p).len();
x[n++]=u?clamp((d-600)/1000.,-1.,1.):d/5000;
}
tracking.run(x,z);
for(int j=0;j<2;j++){
V next{-ir(40*z[2*j]),ir(40*z[2*j+1])};
opp[j].build(s.p[j+2],next.cap(40));
V knot[4]={s.p[j+2].p};
for(int i=1;i<=3;i++){
double d=40*tab.thrust[4*i];
knot[i]=project(drift(s.p[j+2],4*i)+V{-ir(z[4*i+2*j]*d),ir(z[4*i+2*j+1]*d)});
}
for(int t=1;t<=DEPTH;t++){
int i=min((t-1)/4,2);
opp[j].guess[t]=project(knot[i]+(knot[i+1]-knot[i]).scale(t-4*i,4));
}
}
}
}
namespace tl {
namespace press {
constexpr int dim=104,actions=17;
inline V decode(int i){return i==16?V{}:tab.dirs[i*3];}
inline int encode(V v){
if(v.size()<400)return 16;
double a=atan2(v.y,v.x)*(8./acos(-1.));
return ir(a)&15;
}
struct Situation {
Chase c[4]; Path path;
int ours,them,a,b;
bool force=false;
void scan(const Field&s){
path.trace(s.b,30);
for(int i=0;i<4;i++){
if(s.ready(i))c[i]={0,{},s.b.p,0,true};
else c[i]=race(s.p[i],path,30,i<2);
}
ours=c[0].t<=c[1].t?0:1;
them=c[2].t<=c[3].t?2:3;
a=c[ours].t;b=c[them].t;
force=(a<=b&&a<100&&b>0)||(path.goal<0&&b>=path.n);
}
void intercept(const Field &s,Duo &d)const{
if(!force)return;
if(a<100){
d.u[ours].a=c[ours].a;
if(c[ours^1].t<100&&path.goal<0&&a>=path.n-2)d.u[ours^1].a=c[ours^1].a;
}else for(int i=0;i<2;i++)d.u[i].a=accel(path.b[path.n].p-drift(s.p[i],path.n));
}
void features(const Field&s,const V*prev,int age,int flip,float*x)const{
int n=0;
auto v=[&](V z,float m){x[n++]=z.x/m;x[n++]=z.y*flip/m;};
V base{6000,C};v(s.b.p-base,4800);v(s.b.v,680);
x[n++]=min(50,age)*.04f-1;
x[n++]=min(1.f,age*.09f);
x[n++]=path.goal;
x[n++]=(clip(b,0,18)-clip(a,0,18))/10.f;
for(int i=0;i<4;i++){
auto &p=s.p[i];V d=s.b.p-p.p;
v(p.p-base,4300);v(p.v,310);
x[n++]=p.cd*.4f-1;
v(d,5000);v(s.b.v-p.v,660);
x[n++]=clamp((d.len()-500)*.001,-1.,1.);
x[n++]=d.len()*.0002;
v(prev[i],40);
x[n++]=min(20,c[i].t)*.1f-1;
x[n++]=s.ready(i);
}
for(int i=0;i<2;i++)for(int j=2;j<4;j++){
V d=s.p[j].p-s.p[i].p;
v(d,4700);x[n++]=d.len()*.0002;x[n++]=min(1.,(d.len()-600)/1750.);
}
V contact=b<31?c[them].dst:path.b[min(9,path.n)].p;
v(contact-base,4400);
v(path.b[min(5,path.n)].p-base,4400);
v(path.b[min(10,path.n)].p-base,4400);
for(int i=0;i<2;i++){
V q=drift(s.p[i],min(b,10));
V d=contact-q;
v(d,4700);x[n++]=clamp((d.len()-500-tab.radius[min(b,14)])*.0006,-1.,1.);
x[n++]=s.p[i].p.x/3000.f;
x[n++]=(s.p[i].p.y-C)*flip/1900.f;
v(V{300,C}-drift(s.p[i],6),5000);
}
assert(n==dim);
}
};
}
}
namespace tl {
struct pressingModel {
    Linear<160,128> l0;
    Linear<128,128> l1;
    Linear<128,128> l2;
    Linear<128,64> l3;
    pressingModel(){
        Unpack b(
U"񔱥񌘱򆌠򣧚񹳭񜹵򎝁򧎨򳧞򂄐񡂈񐡄񈐡񔩔򊔱񥉸񐥌򉒱񕊖򒥔񩒩񔩜򋖵񥫚򚵵񭚹򖭤򬘹򆬞򚶖񭣊񘱝񌘱򆉢򂵳񭚹򖭤򫖹񵫚򒵕񭒩񔩔򪔵񥋘򒥔񩒙񔥔񩔩񔩔򊔐񥊘򒥔񩒩񔩔򂔐񡂈񐡄񈐡񄈐򂄐񡁷򎝁򧎨򳧜񹳬񘱥񌘱򅩕񞽇򾃭񾹋򊍀񨫳򿸇񑖹򝰢򝃮񾗋򘞸򒌇򹴸񔆓򽔥򅹘񗦾򿤈񨯇򿻾񱟨򽏛򅽺򇊪򾜈񏵑񿁵񟑤򞽱񡅰񞪁񤗹񿼽򨭔򥳑񃿟񧆂򗯙򑢮򰀅񢾕񕾠񖑹򟘁񧮏򮑪񔛶񑝉񭿩񋿡򩥝񹍵򢑫򜸐񮌂򃿻򱛍򥚰񮿂򷾊񬷾񟘤򽒡򼼥򶾫򾌤򃹇򟣄򎶇񬗼񞟿򜗵򬏩򅪧򽻼񕛦񽺑򲾱򜱧񷴕򖢼򞆆򔖻򔢁򏽇򻠊񢭎񏿴񭢭򶨽򟚆񜗛񺟁򅼝򯽠񯂾񿽮򟤩񀦋򨘫򼈽񕲑򎢲񾾅򿅫򮎛񊡦򶴥򖵙򳣍񿴅򭷣򰞙򾤥򆾫򾔢򱾥񋷧򯠇򢼫򎹴񯶓򹘂񯟀񟸪򒊹򔣉񖬀񼗺򞘅򽵄򶠆򢾽򻰇񑘕򎋍򟞣򔢷񼧪񢾺򆩍򹵧򸘽񥍂񦋤񊷴񯻞񯾟򧅹򿴰򼠆򞧏򾦏򹆇񏹮񆋿򴀁񝅶񚇴򑟐򼈆񑟋򳿴򢾉򴌬񗺡񉽚񔻨񛗨򽾵򮱪򷷵񉅭񟾽򼗥򮿿񢿏򿲌򬗾񋞵񋽒򥾲񖁅򛷭񯵃򶣅񬟣񢮣񫾒񗸑򧽮񖗌򷬥񇹇򼨶򎲆򤕌򤏈򽠀򞗏񡟼񘭧򶀍񱟌򶯱򅈆򹣓򬯽򿁓򿶊񯮕񿽰񤑜񚟫򢿔򮰅򢷋򼿿񢡃򞀃񊾿񗰊򞑻񝢍򵼆񽺁񨷾򱟥񰽀񗰵򟸻񹰄񯦵񶜩򷾧񱻌񗥽񯑃񦼟򸀇򗨇񔟷򯏡򒴘񯨃򋺍򳜍򯯗򮛭񿇦񼚣򥗳򮾝򿗋򿼍򴯊򽌁򝷨񹏜򽧊򷞳򹾏񫸌򼃻񼹳񿼙򶿪򠙽񝋁򗿜򫸓򄒳񷯻򴏿񯸠򯔻򿂛򐣈񗚿򲼱񿂂򥼅񮠙򀄾񳌈򇴷򈰓񂎡񿮂򞅏񾽝򂹟򧟑񮹫򦮎򘃄򢼀򓳾򘈉򏭨򠊉򉮁򻗽򿁬񿌅򗰥򼷾񾋹񟽘򖶅򂾗򾮇򶯜򴬍򡾙򰈹񏸿򟰙񽴑񕺁񻢟񻿐򾻇򠟪򿠊񛶃񋭋򫜈񯈽򏾗򴀁򞜝򿗨򟽬񃾖񃖢񿅦񨼪򓦥򣌅񻿾񼛿񛷱񿕳񗫹򪼾򿿭򨜾󀀁򿁷򀴃򸾉򄼙򂾁򿜺򗯘򻀊񗥟򹨵񙺁񱿁񁯾򧷗򧋊򏲴񇥜򷲅򿴭򁼯򈹏񹾩񀟽򿸉򦿋򯤣򎠂񍻞񯻯򪷭򟬉򗟉񥈟򰍃񝹢񷩷򫲩򬟱򅽯򶐂񯘒򟡡򆅥񅠎񿽃񔗼򟱖򘇥򼪑򀳶򤖗򭿥򿃋񰪢񯍂򮯉򶁢򶞗񼨞򯲤񏋯򿽥򅾡"
U"򼷙򯎖򩠉򳐫񢳓򆍦򼐅񞕠򼬂񖞁򿯫񾭥򷐈񮌇򣠁򻖍򄷧򺸕򌺟򋰇򺶔򱠡򐝻񼽙򸐅񯍃򪿷򠟟򼈅򸀉򞚁񬁇򕽀򿿳򿳌򠠉򽷓򠀈񡰒񯼲򫿆򿿹򱭨򹴳񿿞񎕚񚘉򯠇򿸾񖾶򹞇򞾷򼦇򺀇񛻂򭏓򸆉򹿯񿙹񞅿񷶮򔺴񙲧񡬵񆋨򹘷񢲶񣣧񩭋񵯤򌯩񢎉򄫳񐗛򥣕񬃭򉽛񧈌񨁻񛏕򏖱񦩭򐐠񫔅򖳂򍫒򫣒򊅕񿌐񈻐񎦎򄑠񆌍񲎞񪼐򜍣򿝪򾸨򠊚񨁍񁒀񉅎񄘕񰑧񢠄񬬄񂊅񆐅񐨊򐑢񨅵񢩅񅜜񄢡򢋶򪣇򰤫񔘅񳲚񕫫񩞇򐳵򄼛񔽡򟷳񙔠򇚓򨅇򡌅򂫶򧉦񢝣򡣥񋲲򎼚񭝭򕵲򉪯񼘩񠋖򶖉򩜶򽑵򖄲񦓔򤚰򸒔񒇌򙠲񙀵򀔡򔻐񖯿򮃵򒋭򳔤񉎰򏈗򎎜򊨔򢳥򀲽򂂉񈬎񬝤򵕖񪱋񰇠񞇔򂂫񈀈򝘶񐫰򡦯򙣾򫎳򶳆򂺌񲜾򁑄񊿯񶮂񽏥񏇇񪈷񄭍񊐕򦎭񒅗񃋒򋅈񂆠򉸧񐠧񜛬񧴐񲂇񊁸񡝦򌕵򋤲򮒃񂘈񶁩񃭋񰈅򑛽򯚃򾐘򋖎񄜈񊫪񂶄񲈐񬳄񘈔񤡛񊌅񈄰񄀪񝘚򈂈񀄀򡰍񁔊򭙦񨗲񆉾񻒘򘡞򗉣񣁩񹍑񚵷򓽘񀃘񵕢񡋌򖭔򶑆񽑙򟫶򬘅񭂧񰹌򔧛򔔙񢐞񸙐򎮁񸺙򾳮򄓐񊁔򹳗򐧕񍦦򴵠񪺪򘖌񘬩񇻔򏁐񬫪񆋃񪏙񠒐񕒢񕉏񨺈򠣄򑑼򋵚񒙼񑺬򴑘򑦔񥶜򑄍񔱆񵃐񊊒򺓋񂅅򙝎򞈔򜢤񂡂򑽦񨊖񌸐򉍔񸲾񳚗񪎺򪶶񨎤񒢵񛐄񙈆򒶦򥔧򏄑񍍏񵏹񜆧񐘤񑕘򶄟򆒢񌴦򈦥񰵬񉐲񕧊򦻉񪛝򢚚񽉎񨪦񔵒񖘭񗕎񄊪񀫉񒀰񐔲򈣂򁆂򑔾񡖌񄴕񸹟񔡖򀓻񅙾񳰪򆊅򕇕򿦥񰝀򼀪񤝫񞰪򟟫򭥑򌅄񼥈򒙳񛼹񌼆򣻪񋬝򤁱񈩒򯞪򴐾򀞺򹶕򇰡򘶥򍘁񞉡񟍷񂲬򌙤񫹐򞎛򘖾񗕮񂾕񓯋򲠘񺕣򿯞񖣓񎲍򆖗񫒮򉔜񖔊򀉔򸭂򡠡򢧦񊨼񵌺򹉺񰑌򑣏򊬘򩈳񲹫񭎢񚪌񘕦򝍟򂞑񦍒񈈆򉤑񪁂񈡖򅥘񬏙񈙏񋊕򑥐򚦯񈇃񪊸򾲶򎢳񤞜򤈬񌵄񛻩򒝘񣡚񩋄򜑎񲣂򜂦򯏦񣐙򫋯򋥞񵖏򹋎򻂚򔠞򺺶񠇘񝒕񊊪򕕖񑐂񅜂򵵳񴒻񩈧񔀌񂸺򡔼򇖊򘂢񃂡񨮦򠤖򬇼񊃈񅧅񊐧񅤣򉙖򡂖򝈯񸕧򄀺򎼢򔃰򉠤񝍆񻙆񡅙򍪶򜂿񁂭񚡏򻘇򴕃򊃁񐄤񗄉񊞎򐘿񭀍򦵟񨌰򢶑"
U"򬈵򏍙񦊒򁙉񥔕񩘦򡁼񅕀򔀊񂁔񰲩񨺱񨅴򅗍񬌲񁊨񋅠򓆏򘆲񂙏񌞩򖈇񃂆򻉹򉩬񨻤򀭽񾿷񚷗򀥏򅔬񬴜򅒅񰑽򉉍񌘋񰫸񅨳񗓬򒴟򪈙񪇟񽳁񝁠񠭉񭝔񢣤񩒀񣉶򒭍񷶾򙎪򳞼򠥉񦺂򗡸񍀍񬥆񌕲򤦏񕂰񌰝񰑧񃫋񅅖񍕐񦪄񸲮򢑌򍋌񦁘򈻀񢦯򆦚򪢎񊝲񳩊񷛊񎞐򤁤򚺛򵔌񃝊񩲭򪙦񦨹񁄪򔂤򥺡񩅕񱮓񝟛򩽌򞫀򔘌񏉩񪳓񖳎񠈦񘜞򺂆򚚓򱚚򬲵񞪹񄜾񡩈򔤗񦵠򽑰񘐦򊰉򌑩򪪔񏕁񪤲񔊴򂒝򫂖򋅝񈱓񮬲񼜫񨸙򀆊񩍡񩈕򈠏񌬭񜓌򛹙򩨹񒚴񴙏򌭙񨸢򺯣񪥏񈐋񪦌񵟘򃴝񒦮򡁦򇵑򡆡񭩚񀎘򶚈񕹷򄎵򜗼񍠈񣥅򨊑񪶞񒵜񕑓񍇞񒚏񵊀񑄄򶂴񄠮񱨪񀡚򑓟񥫍򀒌򂑊򡅱񣣦򅄌񸄌񎨈򔑟񹀇񪫮򗉞񊨚򈠊򼹠񹎤򥣷񱡱򳐰򙕁񰆱򳘉񃀿񠴫񇆊򒆠񬓨񵊔򇖐򶹶򀴎򤊟񡵗򶏂񳌕򦍅񈊞񰽊򦍻񷧑򔳱򁚥񘐴񋁫򴑗񆼨񵔭񸀺򪄩򭍪򘉬򴾉񳞰򶪙񀇩򶣶񺸷񲱗񤫏񊊗񪈌񊰔򦹮񔡷񋔐򩫌񭐊񈊎򜅋񽑣񰩀򔅫򌀼򥂮򩋭񧒍񦁝񉍉򙦇򹳄򍓒񮈐񸋂򙉾򳕦񪋁񨡖򢪪񐨜򉢉񪰮񶙛񢻪򚠽񎔄񹱄򜥚񼠗񢺶򓴔񡞸񑝢򒨗򅖤򼥈򼞮񔴗񈩈򂡊񃇠񨀌򅁙񂃂񂄐񑐦񘢅񍗓񮈌񠀄񖅇񈁔򀪰򁱃񆵔򀻁񲉱񕔊񝜷񈠂񈢌򈄶񕝨򗾭񢝕񾮪񎪯񚉒񎍧򜫬򚌧򃈖򣖙񦻇񞖬򔃻񱙘򍎨򆧛񊲃򭩶򔳏񇩱򍘻񕅳򨁘򎚷򴼇򏎥򚳧򅐍񚒜򹲖򖈠񙘿񊭈񙲚񢊄񈈅񨩅񠤬񉇓񈊨񥈱񰅷񂠀񠂽񴴪򴕸򕕀򄚆񇡷򣘭񘓆񡔾񹶟񫔼񾪜򣕘񦬨򤛤񖣄񥹦򛦲񩒄񻆶񦘠񶞐񑌶򴾳񝉨񂢿񿢯񈘄򙈬񚃦񃉄񆎍񦠰񍝁񳶄򮳈񹛆񎟒򿾹񬦏񩓑񓰻򆐻򓂠񂘕񃪩򆖏񦦈񀊓񔤲񆔈񞚢񕔾񁲅򊣨񨦎񱄓򨪡򒜮򼅀򳤥񩫒򑿯򩨐񔆴񮨋򔝁򦅚򩫵񐐓򲣠򮉪񮐝񄵋򒠀񛫑񛾁񵲙񕂛񧮱񌵣򐚇񿾝񰿐򗣳򔕭񜤌񗌖񍭓񮓊򪡑򆆗򬵧򊷧򎟦򃃇񂪰񰕯񖍈񙔏򐒢򍑟񅨅񩲵򚥚񨺽񱃧򅈮򦢏򎇗񌊁񈭄񆙲񚘤򵔟񢠕񊊤򮶃򃑗񺡱񗈔񌒆񹀼񪄈񁣅񠔓񐆪񊾟񣔸򡬍򡄎񩩃񄔥򂞦򜽣񸃗񦦠񴙮"
U"򱇠񪤠򀬴򢹦򪕢񺩕򏯱򁆓񼮪򖞯񢓇򋲫򩠶񓀐򘝦񩂔򱂃񠅊񊈈񈐫򗖊񔔞񢹄򀋑򪂮񀈈򙜞񁱱񫢑񭅅򙬴񨔳񸤂񉳂񰮫񡕘񺭈򭷎򵖨򡵎񕐘񙨈񊵾񍜁񄶦򑖱񔳐򿛂񥓬򴩙򸃱񈚮򞹈񕜓񯻹򇕒򕅧񅨢򧅿򭢢񗡳񱜿񤷞񞾷񪗭񧮼񹳈񶨬񰅗񓐳򀀨򴦸򶚗򡲼򇏗񄑘񠡞񺡐򢲎򠀐񩪅򒤼񄂣񘯒񆶘򞳡򲲔򬒈񾹁񱨇񞇟񍅝򷑯񖾡񭦤񱛂򽤜񓭕򴶏򷶝򞰈񆕡򝦔򍫴񛆃򋱆񾻟򫭢򮫓򥉟񐿶񸄡񜏭񦉕򵬾񱎞򘄀񨹧񧐟򖀺򕩹񠨊򟸨񒳬񓔇򌑟񈐂򑐌񵱫񊫄񈄖񮎒򉄢򖪪򂪫񧋝򔌟񹗊񢊄񹪎򙑬񓒤񤾇򬿍򩔾򝴺񝭉򮘗򯞪񾙔򽩄񆳣񞯬򾦝򚝰񞖺򹍗񷝲񳟊򛾶򡽫򏎬򸟏򶯜񰴷򙘫򷶇򃈦򤝖񓌉񣎪񩚪񗔫򈶕񼷖򑧟򹛼򈚖򑔥񰔺򎤺򁳠򷱮򡦭򪪟򡢪򙖧񤨲򣊟񮕙򑨱򧓵񺕑񦊧򇶈񴇰򓗟񃉡񁓑򏚫򊦯񔨉򕆔񐌲񊄨񼍧򹚸񳵐򀃔򍔍񣁠񟋂񒊆񁢆񂗊򼺭򸲰񰆡򱱮񒦘򮰧򛎍񫊷򂢐񊘡򝨁򤉜򁡊򣙖򡁓򁳊񔡇򄴼򹱷򈂧񸍗񪲈򎩲񨢘񪀛򔄌񐈤񱥖񆄕񈬊򜐚񕠂񘊎񝈒񡂴񀅇񄑐񠐯񅊕񄔐򻜯򮇏񼴣񔓇򽤰򱒰񁨽񚋯򲰜򰾑򷅸񻦝򛵣񪬦񮯹񠱓򓫰񁋥򃖻򹐀񚎉򊵙򸕏򪭡򁈥񛺇񶳴񺰧򖎤񚩈򚺆򜥈񤤆򃶊򽠈񜦟򏫣򗘏񿝒񜧄򽑷񎍔񋔒򕘶򀊘񙔛򔎰񚋃񦤰򘔔򣀷񇥤򊩴򅡑񔩓򍄌񘜨񡔘򒛈򲼗񽪗򚃧򪉃񨌺񰗣򊚗񆶎򔳩񮾆񝠘򐊳򆌈񬚺򃘣񬠠񠒵򲖳򬮷񬙓񚼧񣚫񈼅񯋪񾔽񜰡򘁜򓉒񍔊򕕍򯫎򣙜򵶂򠺐򗀯򚣴񉸄򯦘񤇌򄊠񪋹񄉂񕈨򓇕򊂉񰺰򐢊񧐆򐽛񰣒񱢰񵵧񤄏񄄍񮬦񜅄񍔩򴭖򪥹񣘥򲆑򭑓񥈦񃎈񗐎񙥙񄁣򵞉񡡟񊙟򝱁񅷗򄙳񩛂񛆩񒉖񇕵򯠮򄆢򫆹񶾮񎀟񩎬񻣜񾩏񗒫񴧲򦲯򷟵񎦪񬂰񯒱򫐏򙚘񨕞򗭲񆏩񊤦񨦭򒩍򖒚񤠰򅅎򔐟񑸈񶠐񪃈񢊭񕕤񋤣񚂅񖕎񯏂񟝼񕏕񒳰򙧭񓼌񻬘񐻼򔕻򷊭򊶔񯓂񮳉򦞮򩻲񧛂򯀺򱄬򵨲񵢕򪆷񬘓򛯅񍩂񽐛򽌀򐝇񗂒򛹈򞍚򨵝򞲅񼹉򄫦񣮲񪯥񹿫񞚜񮅺򽳏򗟝񺨜񯜽񎾾򇦈񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀"
U"񀀀񀀀񀀀񀀀񀀀񀂁񤋱񋀙񄍅򵴾񔘎򡄗򏉲񀰩򙋐񓌄񸘞򁘟򍱣񷕕񙧗񔧛򒻁񷴋򆅳񚦶򃣪񏄪񪴑򟠽񚢳񁀌񛐮򐡜򡒟򅡠򧊏򅘋񪅪񍇛񛓌񁢱򭢽񅇁򎉘񈐐򠄬򡘐򣀟񦊔񀪃񠡜򑑤񅠠񦞦񜹖񊠀򀪰񔙪񃨜񃤽񢫗򷎐񮉙򦔑򅦴򮻐򘬌񀘐򓬊񄋔򬊸򄸍򩃼򍨅񓨲򍀥򙡂򔗚񉍫򂫙򚢉񯊴񼍬򾶓񤧮򨔝򁝊񇟴򭂦򻅱񙘋񙊚򑹲񎢭񥌈򴵣񸚞񅪃򕅛񞒰񖨔񕝛񰰶򑐊򐖡򑖌񘀣񀬢򦄎񂄀򐤕򒇑򽆆򾩾񎃻򏤲򥟒򬡢񷓧񐩀򙀬򣬱񞐷񮰤򐖘򩉞񲰃񐚅񪞢򧭍񰧔򰒅񹥻򇬵񌕡򰁰񁵟򷫈򿅨򻻽񿺰򴝌񸐮򤵫򰉁񜆟򲒍񍕛򑟸񔩾񃃈򎬥򓌂򒣀񆩒򀬏񃷭񪪇񐕬񧨉񦢐򽋷񆉐򚋥񥮢򖷥񈑛򍣓񫖞򢅭񨨏򴳓񫔲񺏶򾷶񟮹񞧑򫯘񒎯򸜕򚛿򏶻񎰲򱶛򿷧񯘸񚄗񄣭񂴿򋌫򽠃񵯵򹰈򗴕򺉝򼵯񮎩򽦡򎾅򪱯򚙾񺧪򬜃񿠨򴝆򎯏񨊝񣂔򇱈򾿆򝭓񟢣򢺉񓍦򓑗񶯠򳍌򜿤񬒊񠕛򦁞񒦳񡦆򢩀񲨇򒨌񝂒򚗴񙡌񙌶򰎘񱗙񔌦򄵲񨌑򱌶񂁪񲝬򗺋񦠎񹹱񥀇򥢳򞜽򁆣򉆮򓘔񆆥񚀄򖛈񷏍񖌥񢄔򑐲򇓩򲨞򊖶񖖠񳮈򛃞񩢰񓑷򆒉򣯐򮑡򴦔񹤱񹈿񦖦򛍹񷯯򄨫񕖆񁈨񰲮򙱌򠪏򔇒񊌪򔈏򢊒񂐀񠓄񉄅񚄒񠁔񓗎񘔂񩈉񃅃񔪃򍟟򥣏򒷤򢑟򪠑񢞦񜤚򸠶񋅌򢵦򥃧񆫙񂙻񱀒򩢮򊩺񙬂򴬳񔘛򇐞򤠉򦘞񰇮򓫿򫡶򖀔񠰬񂔦򲰠򁭽򇄋񑕐񁥎񲂌򅤜񀪐򃄸񅅖񊎈񕜦򈨨򅡜򡕖񪈈񁑢򨂯򈀜񑙗񑀢򑭞򰫟񺋠򆍞񯭨񝼯򝃊񵟋񄥈򟵤򲽢񲳀򤊯񑙶򻑴񔦜񅍦񂩥񳌿񼙔񲪫񬚱񌺒򕳳򗗪򨛀򊽙񰺞򡅕񹵒񊒭񈝞򗝜򪱶򥭯񗧰񈎖򼲻񣄭񘅮򴗟񣤕񃠔񬳗񦖔񊢒񠀄򙌔񜈓񪰶񹱞򑓊򆂐򈝔񵁟񠢬򳴠򆩈񷤼񊂮񕥭񆓪񈩕񨫹񥩥񚐪򈜴񺰹򋉒񱁝񨰝񂵍򨌭򆥳񎋊򕋀񊫄񙫲񅙣񂸚򖒊򦒝񒢃񥂕򭴝򳆓򺯸򚳣񗝋򙖪򅮝򇘰򖩭񗂪񀑕򤀜񀀄򫁌񙝞񠢾򔥯򂃲򗖎񪪬򝜞񁀡񄑔񸪸򖉝񻄈򭇠񱒲񸰮򘢝򙊱񁦛񭔞񛡸򲂟񗙆򸣓򂭭򍐔񇘆򜍐񬳆򙰇񟁬񵻓򄪺񷀜񰾵񉭽򬬧񧡷񴭠򈡢򁅏񣓫"
U"񆛍񬳗񧕩񪺖񶐿򕹮򮲡򋊍񘶗񖓈񡑓񍑛򂗙񹀦񝐛񺺸򥺬񴅬򌭐򚲝񎞅򤶰򄠐򩘾򀠝񴲏򭡜򋀠򼡞򤹋񕏸񊈤񦲈񕒧򰺫񗧴򘺯񖚣񣧤򧀵򞣼񳩚򛌻񋄓񉧢򕥙򺤽񘞮򪔬򗆈񈢬򑀳񣞬򖘍񤐬񯃬򴙌񳏃񌥙񸠾򫻕򫾈񛾫򌮳񠐤򝐳񈀤񦴮񠕙򵁢򴅂򠀔񈰙򠡒񞆤񐊪򲖁񀆂򍜨񑙌񺡊񔞆򔀷񔮪򡌋򴳹򱭻񒈴򄦸򁋹򚇷򋊱򭓕򑘕񨆪򣗿񱴥񎫷񵵩򇲢򭼫񜗑򏭒񚽐񫕠򡝾򏋆񔮦񪐅񌤖򍁘򤶭񀯁򪮶񻖧񥬑򶞤򠵝򣘛񺻷򞥞򪌮򳽇򎆖񰔠򍐉򊊡񆀀񔔄򕙊򽂩򎡝񣲾񢢇񇃋򪂸񋄧򕆟񬒠򔠟񰄻򄪆񎂲񐟬񪧏򅡕񔠾򗮁򣦷򍯞񀎊򐨶򜺈򕦾񪨓񟫷򥥛񨭎񑡶񌂃񬃕򰺛񷬙򺳁򍕕񩹷񀄆񈀲򝵑񶄦򳋩񐠣񪎏񲀶򡼷򡠋򅓢򔱎񊋵񂉅񎍋񚐴񚘃񠠆񄂂򂅣񨆞񙜪񨨎򑅻򫫮򗗐񊄝񸨩񥓲򔘄򍹵񌕍򝀪񼽿񞥕򯆲񂠌񾌃񘸖񕦒񙌱򁏾񉴢򅻾򨭻񲶢򛑒򩪏񟴝򫠹񂖰񢮱񎗞񳉸򡇐񲃙񡔭񐤐񈳆򍠹񴃣񶊴򌱎򄙇񯈠񩓎񅤝񺰰򝠗񨪌򢔈򪃆񽅂򍐙񩙜񊁇񋐙񒘤򙎿򍲈񐆬񑅌񀁀򒢻񧨍򳕚򑀽񝑉򈞋񙊫򨋺񨇒򎁯񶕨񞟐򧳜򇚶򓶀򰶯񚇑񣱅򮂿򨇅񭘧񧒞򡚾񁁩򊛢񿠂񋯘򲲀򬆧񊨠񳰹򈙡򸸖򶞴򁧛򎝊򴭓񙓰򖍘񃙫򀏌񈴯򬯃񜪊򙀣񲵐򑝖񀊫򀢶񩊛񘤤򢊰񒦪񐙚򃉌򡰌񈐪񣵪򬒤񔢢򜠈򫨝񕵿򲙖񳽳񹺷񯁀򌸦񝠺񰀩񕿘򬳷񖅽񈛻򓦢񡥹򯬁򝞛񰳵򈤎򚛡񦒢񳰬񎃽򷢷򕏤񓕚񌒪񧂬򓘚򊰞񇼑򆞶񱯗򓚰򠾗򂺣񁒭򕤮򎲗񮬒򕉠񄄹񓵜񨅁񪪞񑓓򊎯񺛊򁋍񊬵򐁻򕂻񨤋񕋉񒐦񨕧񦛘񤍐򺋆򉜍򕁸񵵔򪡠񱍎񑑍񄞦򉕵򊩣񡿷򬸊񩹊򄝯񭣭񪒗񩚹񱍓񪢟򀧤򔱩򠲷򵊵񥇕򝦯򒐌򤶳򞈶򲂫񥜄򀡱񝜸򑝼񉢺򇁥񩻐򬘚򐑗񻐛񒫆񺡃񠰴򁕬񧀕񔅂򊊠񀋏򕅢񖅗񎣕񩑛񑶸񡗀򱋁򧑷񜿠򒯌񰴀򔧱򂳨򦹓񺸫񥆋񕛉񪕀򝌽񑑱񢎊񗖊򠑵򸄪񋇭񪻃򍵭񰛴񒂿򘸟򱺊򾔱򇡙򮕖񓉐򐐊򧍑򣓪񥨠񊟘򇡷񹫝򞗝񦇰񷽹񤱮򘔍򉓙򪧕򎖈򐤓񊚂񕑳򠀤򠑰񍣴򌍨񁪛񼉪񁲊򖹇񪸡񉪲񩔊򙩃"
U"򩫜򕌬򁄊񧭱򔍧򉐙򒍲񟷲򹗀񽕉񦍮񙃬񋚴񔉅򓋛񖱜򣬃񺞴񻪧򔻳򪛀񳂇񿵮򆮹򃉬񋉦򛕚񩳨񩨄񦨏򐅞񘠜򤡚񻌦򤺒򮰶򌂣񠘐񢞜򙕟񓁐򕌿񽁢򹙨򰂘򤬐򬺦򢦥񔡣񫍥򥡐񲆏򓨌񂂜򵍩򨓹򊝘򼷚򢤹򸝣򅞬񧭺񧘪򓉽򅚍򩇃򐦾񲟔񷴁򆘇򌏦򲓘񯻢򱯽񸇩񝯂򎰴񘦨򶅮񟦦񼖞򏠧򹭃񠧼񫳖򶱸򡊠񀽈򘞓򠼵򣬪񇹧񰂌񣑧񼒷򚲱򚃢񹵕񸘛򰂲񎇅񶉒񖳄񡤶񥑔񠞪򁕙񭕦񨙤򸲢򑉞񐢦򄞬򨘟򗠄񖽶񻁯񫈣񣽜򷃪򏀛񬱮񧐷񉘱񡉙򏑥򂠾񼬃񵛧񡽩񗦹񞡃񺭱򤩻򵪓򭿤򚺰򓸏򔽋򍩻򝡳񾵄񓑞򧵢񝕮򠥻񈤳򰹡񔙉򮮗򩫥񮍑򬠯򍚑񪈟򈂚򴪗򍡦򾌴򰒦񬠙򅁩񔊌񘜒񤒨򭖕񅗚񕓈򓄳򄓙񒬘򑦔񴡢񯜕񸺷򹷄򂥘񞴙򊲁񫚖򍽰򑪹򕞍񶙗򜷜񫎨򟛱񂓜򲘥񌴯򲹛򒵔񋓵򜆏򧆩񃃔񯪹򜿖񒯥񾑇򢳵򵬦񰨼򛗲񅰊򊡎񨳘񛇼񩂶򝌏򪍿򦂾񺡾򙵻򉚝񖖔򐝏񢾞񟎈򩄆񑤔򕚏񂪚񝠥񕊔񲥆򉦒񘛇񫜣񞢪񮮭򣨆񐠂񤘄񁪄򅧬򲥳򍁚򣂶򏀤򝢦񘈢񀂊񐕞񥈢򮇧񊓤񉏈񘐘񬠞򀦰򘋗񱀈򋈓񟡺񔊂񫃊񇫠񅁆񊌀򠡞򱱥񕢋򔸒򠃳񙵆񂅣񌂀򁒸񋢂񅅇񮄜񰅶򂀈񂂁񮀌񡀰񈰕򫫎񆊂񀰨񊊩򀌟򜦗򖐋񩭌񤟯񄃜񝊷񢆭񤚆򯪄񟉘񆲞񖆉񵗧񥂊򢞇򗋶򋂪񈶭򪛐򐗥񛥸񽺜񱨶񆆊򱏱򾏌򨴵򐡮񪪦񴊑򁷈񳚰񈙗򂁳񊟘񑮽񽘀񨟿򳖶񠕝񂮭򖐀񁘂񓔚񈏄򑄴򝎮񕐶񭪱񐲯񂫁򌂺񦪽񒥗򌰩񲞎񈐗񧣄񆝫򌳕񖁊񉹃񄴄򁊲񳚠򕽊򱈰򍜞򈳳򴏄򹋛򔳆񞳩򻛴񦥯򿭸񻺹򕅰򋴼񼐚򐳕񰷁򟳕񣚍򮶌򊥀򌶰򮢞񋈮񶂳񭸏񸾟򓷧򁴺񾵪򗡅򪼜񩤲񄩦򅦉񂈲򕪍񈺂򕐖񌄳򢀝򧵙񓁠򉁘񆲒񱠉򈑐򒉱򏅟񠞠񵫅񒞿񧑥񪈌񡳻񤚜򰤘򪋼򹍒񻜯򴩔񺥒񄼒񍃿򍐵񃚜񂻵򎸰򪢏񸈝񷋊򓥴񵭍񕚍񀅌񩰭򑣊񦬚񊃞򂻲򫬶򶞥񝍝񄬊񶒪򓞢򢨔򔜦񥅀񰕨򁄟񀈭񥍑񺺾񀄈񪐔񷖏񎊔񡁙򄐜򚻃񑐫񅕂򚎢񤥔򠊮񖱺򤹜񭒶񡚱񓑜񝿾񮂪򫏫򣢗򕅢񆩰񎷂򉥜򹐶񦬸򂺋񬘾򔹌򤗠񓎏򌨔򐤏񳲚򤍡񢅪򔗘"
U"򔥾򔚲򠲰򉯊򔇁񚯷񻻿򏒎񦠰񘕋񰑦򂙚񐠊񈺁񑁣񅥪򔀸񘭞򐻂򁱝򋫪񅆉񄔐򊸻񊸠򳻻򶍋񸪁򬏾񧞖񟳼򋧋򔱍򰬉񞋻񠞈򚩡񚽢񔂿򷮠򰺿򛫢򯍱񬄋򹧁򻧞򱎸򖛈򝜈򵸄򎆝񓄵򾼕񐖗򲼯񹋳򜡝򘵦򜦯񲧲񨟙򺔱򜚉񙐺񩣻񆓸񴟗򦘺򖑲򴉃񗈜񺛆񫖜򕅱񦨳񞧗񈈒񙝐񽺳񮠭򕒨񆙋񣇅񴐝񖢪񕨐񅁺񨚈񨶱򬂕򔙕򠦖񟇴򴜻򠥳򪠈񘩣񷳭򖂮񵸬򮤝񕸥񍘊򦳒򈶂򤫊񝕣񩣈򅵢򺬰򝫞򿀻񂐊񘅇񭁿񜨮򦯄񱘒򛬴򠵫񩥘񠈔򖱅񮂀񛌲򨢕񃑄򂀜񁘵񂈆񤅤񕀬񔔖񨸾񪙹񙰆򎅾񢆆򰪙񆌄񒐬򐁂򃡻񃃇񩚠򞱼񕠮񭜀򢊨񸆔񛐛񥼊򠗟񵧨񉓶򃋁򢗱򓲜򿉻񶋉񣉡򷮱򠚥񊅸򑶗񯀶񔛒񯸇򷙳񒘎񨣟񍊓񩧉񧍖񢌭򻒋򹌖񶱱򭃖򖬋򞐀򤶇񐒉񧥑񲛈򀚮񣉌񦏪򈕝񦠈񔓷򕂗򀋎񥁁񊐊񅦉򴵒򄋽򳳨򓔫򧑷񏕶񘘱򆔁񿎸򛈶򿲬񺦈񷷑񁕱򷢍񙮊򦅯򧽦񟩀񺥉򛹗񇗻򖤷񽻔򇉦򰉂񳗚򂼍򩖢򻲧򩫌񿕃򅻮򫿓񰎕򆦛򽣹򪐄򾴍򥒏񟖯򿕺򝗋򳎇򰑵񼇧򾈇򞂽񲟐򨣹򩃑򑌭򘨊򆋲򕤲򥴶񪒞򹤫򁒩񗊥񩱆񠖧򌌯򆣴򅪢򉒮򞥟򂟂񨴪񯍰򕩽򟴀򕷨񏊇񑯕񸙩񵤖򢼠񵣺򲄤񾹃򋡛񝈍񥟂񩇰񦹸񼃹񾊥񬩒򽍹򸴻񊤾򊃸񺖈񢋛񩆋򦺈򼨼񼺭񰳽񃖌򵏡񲔒񕆬񰙨򋡃񫈨񜵛򊫝񆠪򐢥񞉔򒪪򒪿񈉫񖞗򐁒򔪿񲠴񦃉򉗍񦖘񖠒񼪦򆢑񢱅񘯡񶉿򻠡򡴌򻈽񰄱񰛼򌪒򏛺򼭪򳭊򰠱񰶵򏯄򏰡򐹆񞸞򡓻񛥃򱜀񫊥񗻍򍪦񪁸񋕿򶺅񔰸򀒡򠎦񢃪򃗨񥵆򍹃򧱞򕆣񍅤򜠌򿜩񾚪򔼚񢐭򊝉񡸦򅐲񏀔񙌞񣅦񔤽񢇏򠹾񬿔񒎼񊮰񺅙񩏍񜴬򠻅񑪿򺮶񥈧񦯹񐸕񈽢򣆶򩷆򣺍򟧧򎸌񎴯񚘳򦮕񰃳򏟇򛕰򈝇񬱶񖝹򏯮򖛘񼤻򖁘񲟷򾺹򶛅򟑶򱹿񴖹񡊵򓱯򷛔򰇈񈺜򦄐򪵣񅦡򿈩񽘺򨃂񤑥񹋉񦔜񉉐򴒏񆧄򈌔񐰇򑗗򉔑򐋗񔷑񪈜񠰆򐃊񨱈񌗕񨱙񴄱򂸵񞭦򪜄񛍦򞠴񑀌򵋪񽐗񈪹񢑵򤅧񁥉񲛸򕮛񗫃򑩸򳔳򍄺򠚕򕈜񮊀򾳨򍁄񌦓񜐤񙊪򙩋񳌋񵋾񗾕񝕝򝎀񘃷񦚓񬇏񊳓񎮤񥔡񰄖򀨰񐊤"
U"򴱿򢂎򆇚񄊰򴕳򪄎򗅠񬮐񐊼򪨬񢃫򢰨򪾧򉻦򏨃񽃷񋿺񫪞񹢔񼩭򭼒񱚜򉱴򭲛򚶽򄣝񠒁񆳾񡋵񎉦򆍥񹪣񆛶򞙱򠣫񗬬򫷹񦮒򒱔򏺡񤂕񹣨񡒧񨢡񪨴񹫇񝸙򋪛񭡼򶿁򰌥򹊿򍨺񎎜񱚒򫩱򧆀񥉊񩄬񆪉񉉔񠖌򠽎򥎑񪶙񯎢򦳶򂡞򱣓񩧮񔜸񴻄񺞊򍤿򗌎񤐠񫸐򶦯򣵥򓖐򹟔򇒔񐤑񙼝񁭮񓛚򽯂򨉎񵭠񃸅򧮸񭯺򃢔򁂶񁋊򢏎򢂕򈲭񩣦򉩌񰦋񎹕򛄁񄈗񡔊򀅽򣨿񉆪򭓩񱕃򡈑񞞫񖮪񐞠򐰖򪨍񁪕񁇖񁉕񲨛򬹶񒡳񚐣򥰮򗔊򅈈񩿠򙳂򻓌򚠖򴾁򠞘򧪻򘔌񢥤񥉰񞬝򑢥򍥴򎼡򿺀򎌀񽛫򣗣򇼣񜺁򝾡򊥕񝽧񼄱򳫂򷾮򝙕򺌍򍳦򳽬򸸝򛟴򱰆򾐋򵐄񿇚򺪃򟻡񍴛񐿥򹧐򹳃򐬤򕬫򣖟񞒂񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀣴񊦖񵥦򨚕򎦍񪺙񹦣񙦚򪭣򜽵򂊠򓛿򓱰񜽯񬤅񪙔񞮇򂤕򘬆񻋚񐮿򇊬񈊨񑙏򙅞񫡆򕂂򈙰񱤰򡘔񄗇򇉭򉘶򆔥򃪾񷚰񸞛򠼅򄲲񔜰򄜴񨕅򠇠񌪊򌁢񀌖񑢂򊜘򆦪񌄗񬟙񪅕񢘬򱶾񨎈񋋪񦍧򌂏򐊟񂬺򆝅򄝒򑌠򗏳񼅿򠧱񻃌񤦨򦊔򦉜񴇊񬢲򢳓񮒓񘦆񐬲񵒨񥥸򉨂񦪅򰣲򕇣򰰔򍳛񇙷񲯱񑳋򞳚񴓖񰘅񺦛򹅝򧵀񢠙񊎬񀸑򉱭򵕲򋕍򀕈񠡡񲰾򱲱񂃄񄗑񁍜񀠂񂹊򲔯񉀓񊚇񰥙񊻈򭥍񞾭򘂜򌩛񱄜񕫦񗇇񜄲򢲞򧻔򜬞򯈐򗡳򴰎򊬂򓕎񪃥񺄎񷒍񇹮񨤝񞰕򗐥򀄼񱉯򤲐񥇰񷱞񍑹񥐆򐧬񠪁񸺆񔁧򃴝򴶀񡈆񘈪񣀈񈀂򵱣񅈡񪨮񠀼򄙐򐤌񀮮񐐒򨑑򊚵򴐪򛘲򎾵񟸶򴬌򥨶񣴶񓚌񂴪񕂟񆳕񖜞򔙺򮤃򩔏򍵿񦄜򻿢񸮹򡦞񳡏򞀢񙫋񕚻򘖆񶵰򲐚򏴺񡅉񘧋򴢊񱌭񭾯򏝦񆕻򔾢񾮍򫄶򱐡򪴎񨫧򈌉񦈖򔘋񥂙񇋫򆆞񐒴񖐨񡢅񨑎򅅹񂃊񔅇񐔔񀂳񁎍򨥲񈧳񹨈򏃯񄴺񳑟񪟷򕞌񑬦񞠌񠱮򄃙򞺨񆘃񴒯񽜐񹗣񙣨񅏕񔮳񪪉򊩷񇛚򍜱򉙕򜼢񳗔񖓘񝍳򎗤񥦨򚜔򽂳򅵗򎭇򧌘񦘄񲡆򁡚񃉫򕗜񈨄񀂫򗄏񮮤񩜴񰠇򢄔򆖛񈎄򙂲򐆍񅁩񡊨򝃕񔴄򿃽򅍟񫜎򀩚򦊿񟘕򸑟񦀘񵀠򗥟򶕉񍐦񑌋񒫊򣰐񜇭񊏂򊯵"
U"񅦓򓆵񞑹򘥼򆨴񎤮񭖮񤎦򌡉򝔤񻖨򇜁񐛬񠺞񯸃򓿽򹣾񵞎񕨳񬱘񏎈񢐪򔤋򲕎򪊶򄂶򖪋񉹸񤋨򩉑񄚢񘉮򣡌񬖪񀾷񔪙񆆯򀆩򱭾򣝟򭠠񂒦򷛖򎝳򧭯򍲺򵅗򘰪񖔄񇮪񇼦򁉠񷲣򭳫񜅘񗬬񈯌񏏧򬥤򗵴򨶷򬚌򪠦򱊠񷪸񏂷񊾯򂶯񽞞񣷿򆜼򸍊򾥃񾜭񙩎񬳘򅄌񅗙񄄕񴔊񬎉񲒖񁕀򓚳򥍼񈀦򤚠򒤬񐐚񲒞򑂻򋲞򉓈򣔁򼅢򐊓񉻂񡯘򐘳񭦴򃞥񯗓񒎘򀑠򤖞񡣲򕘰򈓵򜧳򿱩񼫓񷃝򟡽򍾶񦄵򹎫򺂙򁈹񆠩򅳩򌺡򙻠򓗖򋙵񁯶񚘄񄠪񑽋񁬆񽦚򨏌񐌬򡒩񑗝򉜪񚊮񊨦򪲕񀂀񸞎񟙄򷀾򤔼񅁑񘎔񈗐򲪸񪝙򜱽񏕇񯪺񃏉򍌺򋵑񢒫򺲢򍱥򬊕񅤷񙨖򑎼򣘛񶏓򹎴񪟽񬔽򥛈򬜒򥓥񨒭񶘐񃱂򠑃񎋞򏗱򦕦񊫝񪘡񀵅򶦡򔋽񚔫򭫂򌨰򳲵񝫩򱤈򂶂񴡻񆋢򪡛񀀅񋫣񋂌񔕓񨐐񕂋򉐩񴕘񉫉򖓕񄀰򐉕񌆊򬏳񆖓񾴥񔝺򍴁򁊜򦻆񓟚񝇠򾏃򷵩򭌦򷯩򢶣񫢇򾏗򿝷񾦑񤲧򷕉򩞮򤰫񦟢򳣛񅵛񐺤񝓖򖍠򞲀񷞊򧱘򄶭񓫠򡂣񪋇񺓻񢿒񜥜򺏴񧟿򜝫򋬧򥣿񗀂񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񁑝򝉷񟈊񯉚򺐐񢭆񋴃񑥟񈷫񴯹򂉋񿌞񨦒񵪱򲯃񥁵񂒔򭶱򖝌򦢓򈒴񧣑񩉽񆂦񻶁򋍳񯊈񤬠򬴓񂯖񓓢򃘏񭙪򮒣񙕭񈿍򋝦򚧺񨌖򣫐򈉝񱄟򖜏򉇏񖘤򠮼򓩮򌂸񅤜񥙤򉈒񱪟񂵓򣃍񌮁񻉓񇟙񷫎򸋆򗟝򿑇񆚎񟖡񖑶򚦓򕈿򊨍򛺵򁊫򄍸򽬫򿅃񗶜򨑤񭭒򇮀񝖡񀯕򭙽򍚄񄎀񆺷򒊑򱹼񊤏񛌐򢄗򈋑񉝳򝵴񶜴򊏩򊨻򏦒񆝒񜝲򞏚򇂮򎧘񲩬򊏞򫀑񫊋񨀍񢡦񪨒񆁚򕑥񄒎򌒜򎑲򂈨񴝛򹠠򘘓񣀤񊈚񡪶񀽐񁓕򋃱򥊪񓭾񊱬񳶦򜔲񨭙񸳧򾪾򕀎򘣗򌶢񑘜񼨖񫈴񨪩񝓱򲂿񀒑񠎕񖀢񾚖񤹔򝐸񨒬򮘛񨞺򥠵򼎺򿁧񢐶򰈰񂦁񉌸򒈻򳄀񠈉񀀕򡅞񨌎򜔪񠕹򢂎񇈅񊊦񔘌򐢯򄌛񬙖񧑖򇉝򁁁񪥙񠒒񡕯񺛰򄑜񠀥򝾠򰞓񊃒񑌶񩫁񞬴򷭞񐔬񘒺񂃤񞈶񜅮񦡮񉀢񊢵񨪹񈱨񵒛񣄱򫋵򂚐򒌺񘴨񥬄񇆌񮤔񉂱񠩎񔀦򁔦򌚮񴴚񰪶񚲓񀫧񘃄򅍟񄀁񬡗񂂵"
U"񓑔򌤙񋓉񉥦򶆅񪎢񽔏񗽸񷓠񉵫򏫲򑗛񚈘򭋝򐟞򳪎򝘍򈕺񳜻򗞺񸛥򙇿򎴊򀈒򷇕񂛫򙍀񬽩񨀠񐥚򦊗򖬥񎭪񪛂򝢐򀜚񽝱򔳗򜑒򬨜񡤸񪫐񢨅񴥆񇪪񄗉񀂪򐫕򆏟񪁜򺑞򵅟񂈫񗑂񂂠򲅢񉣂򩀤򙈌񍙋򏑝񄵅񰊳񜤤򼔘򱑺򊥫򅍝񴨯򂚖򬪢򜱔򔵫򇥩򑂰񡕺񝝛񂹖񿕜񢪢񊑛򢑍񆢀򲺇򕄴򂔨񖗙񪢿񑐻񳐃񨂏򪠓񁐑񨺴򣅽򢃭񊮌񜔖񸸦򅰳򀪐񠉖򕵚򇄟񎮅񺰰򵳃򡗚񪁟񬦿񲅈򫬓򂮦񙔔񵯖񐡔򗮾񍐴񊤄񪊞񢢎񤹛񂄨򙂵񉵕򃆠򛲕򗽼񘻷񚛈񺜷񸇬򄉑񴈔񸔑񖶣񚥵񪁹򵙽񲩰򚈜񌡔񤮝񼴠񰨞񸣊򠾲񂁈񋃫򕇠񅘀񣀄񐐢񲸇򪵝򄄉񎈜񐘦񁀋񂊚򄀪񯪹򲽕򰓧񵇝񃃲񎧺񄙉򲆵񤫻񄽹񪶏񙃉򥩙򓭆񄇙򜙒񝻛񠑪񊖱򼪳񏡼񂵬򽦗񉱙񨴴򵗀񃵣򜂻򍍍񠯗񞻸򦕆򬗹񯒾񓎒򡌄񖏪򀠺򑻸򡲁񔑥򔴽񬺔򪙤񴱬񣴶򯐕񂮰񰒗񆥆񑉖񫐚򍖠񉘬򇄖򠄖񨮼򕱼񅈐򲭜򏗥񰺚򠠇񎨰񒅌񭙗򨷆񧤇򁾘򣠺򽣷񩻅򭷟򑈸򙧁񥩎򃷍񳦁񹧜򒆽򿏖񛛵񝚕񙡒򹵁񷾣񳼬򌑍񖚲򥕈򲞹񪐊񫖢񒅞򋲡򛃁򵍓򺭭񹶑񓗊񚳨򰮔򂶈򌹱򔪾򌙚񐓄񓙖򕖨򎟴񪲜򣙲򡦚򤆞񐔣񢘊񧖞񅌤򁸘񄄀񈨹񵻎񰊈򹀟񋀄񩕄򘤢񑥧򀂈񪸙򳱈򔠟򰏾򉈛񪏓񌮄񐩃񊈊򔈏񴫾񚊤򅐉򕗑񊌈񤐜񲪾񠧦񆇄򕄐񊈀񑡖򠩮񕄔񈊬񐀂񕄂񑘒񢸄񅅀񈀋򗂲񐀂񀀁񐁇񀂸򀁈񔐒񁡷񕥧񖥥򐳘򧅐򞶈򶷘򑟟񚓏񋧘񜌜񮄰񘤞򌁿񗕝򕛅񳬞򝒨񡔳򙩛򔴴񳗣򘑰򩕢򘼼򺻗񜺇񔎥񓕖񧩍񆠱񌠐򈜏򡚈򾑎򬧿񠲧򋎝񈷅񈷅񎫕񈌌񈪑򰩙򏓈򔔢񲪞񂭔򫉎񄆒񈬌񊙒񱑨򅉫񏂒񂒁񴱠񳖿򙸱񮖪򴍄񅔐򱑫񙺞򕆲񵬬񐴟񨫚򊱖򿦜񟢤򽸗򅻽򵖛򍇻񅣗񠏹񄪫񄪞򷠻񹷏򓖡񳡳򎦉򲅐򲂒򥔒񊰒񠘠򚑊򖈬񵦡񠫐񹱿򑄛򨄷񅅉񈦈񡐘񀣃񅈄񯑑񅸵񆢒񝐛񐱊񁗋񎁐񨰾򠪏񀄴񁑱򂖠򰇰񤪧񈈗񦔈򫄼񪸉񫣎򂨶񅀝񱐑񀨺򲡴񰂦񪈒񒨊񨈘񋉪򨓗򱈢񉫂򁔈򌘒񵡷񣉦򐔜񮎌񡍜񲲸򓁮񩋸򣉷򒇒񨌮񂲈򑅿񢠘񮬎񔐒񀁅"
U"񁐠񁑁񀂔񐐚񠠄򗖏񈀐񣍅񚀣񵴹򊡑񎎞񽐣񪘮򊕋򰜵򦆛򎇫򂱐򣴢񁩠򙸷񸑒񢚍񳕋򊈐񅂰񬔲򁔐򕺨򊔍񒺬򱶹񙈭񴀚񗘫򢵭񰁈򫊮񁛗񱾑򡼓򾀶򄕝򊉩񊀀򃆑񂂂򣣯񈆇񌌈񔂲񠖋񅘊򱁳򆣓񄔖񐀌򵦎򁅼򔦷񋈝򊲍񒼆񀾐񶠖񑝁񰤞񏁏񂫐򎨮񇜥򨔾񧵼򳕨򐲋񣐧񃙈򅊚񅡉򸕋򍙰񶁓򔴐򛡓񨨎񵰛񵑧񫃶񋺩񩢠򈂭򩁟򊏳񩽐򂺃񂹺򣑐򪂎򕓒񅘈򐈪񦐰򘘞񒡦򆊒񉅑񊬮򘑚񪸶򱡏򃕝񋋜񄑋񭂬񪷑񳩯񿬚򵮮񥣰򩦧򗘥򥺫񆎗񬄹񩢏򦎍򼅳򰉪񷬳򽧣򭖭򽻽񕝶򞰱򝵄򦝱򜛂򕻃򓺹򼨄򾵹򭥄񸣟񀩢򙹕򵠟񶏩򼅞񎜥򱊱򎩆򊤣򃖀򶶪򀹡񇂷񐦒񜕠򄤜򻁪򵒶򜂶񄭮򺚡񄘮񔰠񠁔򕱔񁅢񉳶񕕟򍠙񟷌򏀨񶩥򭠋򄲎񞭹񁆆򁹡򶱫򷍦񑈒򔗐񏔌򫜏񸠄񞫓򩫉򂒖񯠠򉝼񒏴򣳮򶕟򐟟򖳛񲞉񣪰񣕈񈻨򊘰򑑵񠮶񹬑򆖺򊘋񣚁񛞮򃘃񶠝񥆜򆙁񘰿񑐥񐇚񥄰򤉎򅎖񬄭񲨆򏥩񌊁򑄯񚰺򅐒񒆒񔤔񦅦񭌠񳞊򒕵񝽎򞷿򐭜񷔳򼘨򢫢򮐅򉚅򋺚񬮝򀪸񫓬򚌑񲣒򹖿򘸙񹤋򪏥񷫕񶳣򻎱򣠦񙚇򖩣򷁊񢨬񚊷񨫪򄙵򬍸񅡴񽿹򺤬񹥞򚜿񞩀򖬱򙸊񘤧񃕀񜬘򍙥񲸨򕀵񆛭򩔽񩉹񫏆񉄕񋣤򌦲񌂊񨼆񅱂򆊓񗋪񕒕񣍐򤓠񐱍񅕕񴹢񅢲򜇢񩕇񕓚񄞨򂠨񃖪񕜗񵅛񢡘򬊴񠤙񛉂񤹬򪌘򋚞򤉪񄬘񑣵򩥠򤪲񪂎񐓃񀨤񔠦񬭙򿝓񽬑񠱴򓡼񂁉񮒮񑈂򐧪񊢌򄬴񅱅񂂩񆕕񪎄񁒅񩡆񐔃񁠨򅀏򡳇򄃙򣭓򍧣񸍦񖃶򴓓򪶝򇅝򕇴񬂚񘽺򩐦񆛮񹿧񤢖򳱘񊺬򕵖򺳓򑼾񕯶򭌮򰙁򚴅񏝔򱏙򪝕񵌺񫙌񭔏񹂽򥷃񾜃򺃦򅽍򊮲񰸤򦁸򆨚񝫤򐉪򵚼񼂰򒖟񪢯񪈕򔱎񨨹񔱇񏊢򦰡񍹲򫅜񄕩򱤡򨇷񜕭񻁒򳆶񳍆򜽬򫇵񉄈񨚎񍂒򤨧񬩐򄩍򓉛񬦋񤠟񃔬񨃫򑪓񦬟񊝼򬵵򉙩񀁒񪈆򬩮񪸨򰓆򴥅񤕘򦩗񝬤򮵢񆱳򂳜򚋅񠁎򸮦򘬶򊋐񰳌򈮰򐘢񪹜򀊪򕄌񈁀򗦴򓔡񪮔񐐞񀣋򈅊񕐋񅔀񄐟򄖲񎅵򧮨򶼞񖘹򇕜񈱉񴒶򖆆򐆼񣀊򋙕񂉒񠒉򒜸񣴴񍦕򝟥򳑲򣨚򎖊񺢆򁽂򷕱񣸙񜸒񽖃񌈣"
U"񄞓񢹭񛈆򔌔񨼝񲤔򶜕񄣽񁢻񹸈񤵔񀤢񋬐򰫫񁠸񫨩񊂮񂊻񱻚򂃂򂕹񤂦񔅘񚎔񀻅񈲹񳕷񄳤񂊍򌧛񳞯񦮭񜌆񲲑񅠈򪵒򓖿򱵞񏔉񒠮񚜞򦕶񱣆򗪊񒩑񖈪񁜟񎄔񨇈򼰿򉆢򚈓񔁪񪤘򈈉򤂐򴱋򋋄򑅳񕿢񛠪񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀄񘻳񷉺򷫥񙨱񾨉񿶉򎥫򛻾򽄫򃞇񗂗򓺂񳱻򏽩񬫏񏦽򔟹򝏪񘈭񌳡򲖆񚭛򘶖򝤏򪬖񓘚񋓚񴜬򥖌񩇮򳴡񂢭񎄅򺹺񇳪򥽘򫯹򼲪񖻺񎑴񐨃񆣮񄘻񂗐񈧑񦨯񦈰򑂴򕁊񠁅򂋱򀚐񢟖񬹏򋙫񔀥񣔋񮬢򔒬񌼐򺋠񵞣򻅓񾩄򶳸񸸵񦂴񥘇򠅶򩳜򨻐򋥈񦜏򦵠򗋏򸩛񆰫񕰓񨢶񕜺񶰜򁈵񢟥򽢏񘁪񄮢񽂚񱥲񈖪񨒹񚳝񨱪񪓩񬑰򐮝񵭢򊳉򍑜򳑘񹎤򉍐񙲜򔙾򰙸򀡟񮬪񀚠򈲽񝔼򒠻񘐦񹞢񸝣񌵖񰑢򭓖򡔳񎶕񗞔򉋖񹮜񖚴񰷟񱻜򡚶񏓨򺱳񄹘񤡮񑄨򎎘򇭏񤺒򄯆񈶩񳽛񝄵񛏃򫙺򓪗񖈷񪛙񸁉򵂣񄋊񪋸򑹞򭁶򄶣񪹓򊋶򶿝򣩙񩬤򎅓񌀐񢠹񠸦򵒏񀆄񔔨򌚮򿓷񄈨񈈅񎎀񰐦񄘙񈱉񦨥񷻲򳬟񫎃񧒽򅕵򎃴򭱡򐱜򫤸񜅪򍡀򩬎򣥥򧙾򆋐򃶂򢦾񊉘񺥸񔺕񽅑񗜛򧓥񟠤񌘖򫰾񈸾򉔠򒺚񹹑񭡊񺘖񙾼򏨨򑙷򤺌򇁎񒪷񎸏񲅟񩩙񁂊񘖬񔘃򵄯񊢂񆈀񂺨򶈶򐏬򬥾򃇒򆈔񰋆򚫛񊯆񺩏򚯶񳙖򮯐񡥑򣵃񺔫򕅌򊺉񬑎񷧱񀪥򒳤򚃶񉊮񱗙񝖆򛙵񝽸񸚴򂴃򖷲򅌓򭴂񊦗񰝳򼿞򆎣񌇆򑹆򘾱񅈢񴸄񑸇񱐷򲶧򼧆򮍓򱦨񴜚򄵖񜖜񭜡񩸶򂚵񅎪񀠠񫢌񚳵򠈜򑩍򪢷񀀴򐖋񥂞񶁈񣸾򡑜񖚷񓄶򺒮򱣁񂉋񗪄񏌡򜪋񠮬񨐤񱫙񪲊񜢶򓉡񊡐񻶑򵄢񢤠񕡲񒌧򔑇򕖼򐵻񥉦񖎖񘈃񱤺񽉄򅈼򒊳򲦮򔦟񙱧񐱄񑲃򫢭񎨈񈄀򇖛񪌪񂙑񡀄񅀙񄰱񩀴򚠻񵱧񫁆񑜌򕅟򊄈򐅚񈊴򐯖򟴍񐝎񴜆򚣾򓥨򯪨񈱌򚜶񑳉񡤥򅕺񴣰򌔝񕊍񤎼񨴫򀐺񨀱񄸞񶹾򚿕񰬹򑢛򪈍񢮪򍉂񌀸򗽩񎧍򞎘񐰨򎟵򰟫񗊊񨓗񁍦񥠎򙔋񠂅񎄜񑒄񃃋񅕄񎈚񑈄򱒃񡉉񐎌񈪱񡲹򩱆񘢙򚣥񥀿񡭶򇎝񬤸򴼵񺷬򾧯񹇶򆟪񶨳񡄲򂎛񍉹"
U"򏩣񗶆򿑂򈤆񺽉򁙲񺈧񶚅򩫁񱾚񣈳򜦰򈰭򮚮򜑰񡨾񚉚򪛖򞺒񸁋񯥸򖋗򎏿񙟀򷱀񲤘򴒃򀕈񰨦򂰍򢪌񳈔񚚣񨉕򣽿񤩒򎍐񰗆򠵡񐞄򍤺񴀩񤬲򁺺񈢟򙝷򈬇򗔣򴈔񥤈򽪦򪳞򽼂񻐧񠥹񜧎񼞜񰣳򺦬򚨾򗧣򚠖񎗰񰪺񾧖򩣘򄫰򂋒񑈮򨠙񻖝񏒩򑘪񰆖򚊘򣯤򫒂򀨑񥱽񎧽򯴻񝏜򌛼򄌞򱣾񏅂񨈾񱠏򌖐񊊄񨁧񊩨򦣖񤇎񐄇񌎖򝁢򢫴򵉎񼈯񚦩񘲧򠨙򐡋񥻉񠮲񁫅񃃣򟗺򡸨򻱛񳛋񍈡񓬦񈀟񻑒򶕉򌺵򚬚񤴬񓉘򒓍򗬐񈐄񤊆񕐩򅙌򕆧򉊪񏍛򀞸񩒌񨬨񙨵񗱼񿻨򩫳򆅈򁀲򈥥򁉥񩲔򀢓񂀀񢥙񬪱񒐕򩀌򮮲򠘮򕅎񓕣񇃤񆫊񯊡򻥤񰍠򪶂򦊢򃝏񀜸򫚣񸹚򷛛򚩜򬷡񉻆񰩠򥣣򾳳򧧋򵢞񲮫򾕍񩸪򉧭񱞢򛜟򢗐򽕥򺵹򴋊򀳨򨈄񣺧񦠕񏙒򶍱򞗷񧜌򔄕򓐀񓵼񚣘򃋢񪓐򻌨򍧒񚭍񎨫򑀚򔡖񉼼򣐯񮈭򒩖򺩧񉠪񒨺񫪆򕔤򖩶񵒀򛗀򗤥񳨗򆴴򕙃񰕬򪎽񜩠񬜸򬗵򸈔򋓡񦓵񕉝򛺋񺬳򆽡򚦶򺬁򵚧򩴕򮄛򛬀񑣆򢟝񲗄򲩨򫍸򜒲񀣕򂦺񨁛񹮁񭛱񟈢򙎽񵤹񰱥񩫟򩷷񀮎񤚢񔠴򍤲񑐮򐥗򄭜򉁵񕉀򐖅񅰇򬲰򽕔񈱃񞗗񶎌񚎨񭔝򘀔򤸜򳀭񙛸򽝾򼉖񤪄򲝓򛆲򙻽򳾐񔷇򌪬񍠏򚽅񷆱򻍥񥆧򐡐򢷏񗕢򰘅񮘚򦡅񬯀򈵞򂻽򿜢򈵒񶌳򥜫򰅘񝡠񤎭򍘹򅵯򣍝񹜻򗠄񟗧򊈍򔉎񦚈򢣁񡭈񔃫񱖎򓩶򪳄򆸫񫠍񆻅򑕬񞢠񩦒򙢒򠢰񘰓񲸮񂂢򈄖񩭩򢻌򝐢񐣃񨊈򀱲򰋮񪁘񅠴񓶠񅦂򢧦񕋎򍙋񙤢񒈭񪭗񬊎񂱌򅽊񞨬񠠞򐵢񱒷񐁄򑕒񾔔񐭜򄝝񱂦򢤦񡚔򔑎񣃏򅂐񊸁񠖄񐔒񨰴񁀄񡸅񃫠񊈀񑵲񅅀򙜊񀊂񐑃񅐄򈊠򄼫򈽼񑂚򇍔򭕵񤻉򀇼򨲹񼰪򈲴򵒌񪯯񻪭򬓙񲩁񊷕񂼣񧑲򩱈򕜸򊨓񊴽򳿡򁶇񼨔񐨟򁐮򃋮񪲦񕂇񲴝򗒠񥯲񒄵񮺻񣑞񘛛򨩪򳁧񦅶񫊉񔔫򈕑򔉴񍍀񂺠򆒹񄵐񐈘񐬂򊰌򢢬񈨎񼔯񪹬򊪨򐔯񛑒򓌬񰒢񼝚񼵃񶷈񩢔򙚨񠕝񰺦򀊪򒆘񬞦񝜒񺊦񉢠񖒱񪠔񊲼񋆕񢰊򌨎򈩩񖈤񒦬񈠁񣦧򽡡򴡏򦌫񘭲񢀄񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀"
U"񀀀񀀀񀀀񀀀񀀀񃕆򼫞򆬔򉞂򽚱򃆣򻦳򎰵񀌕򃻤񏛆򍳯񍌑񋗭񄍖񝒂򒇚򖚀񾘹򵺝򅞸񋑉񭖒򽤮񟩚񝳡񳼜򌕫񝑖򍪜򃁝񮪥񤉺򄚴򾆴񢼈򶊚񺴕򷜹򓋮񞋋򪯜񖉔񎨞񐂼򀤓񆑅񦦖񥕚򍸦񙅚񊂺񤷩񨕊񠔉񂋅񵣩򥐢򪓑񡽔򙫳򆲕񚓎񘞒񩀽򅏹񼻦򍜌񇦪񍚐񬫁򜕚񬱰򣉥򨱱򁆿񷳾񭫏񮙓񌱇񈖥򝃜򃌹򄔂򖼮񑆜񓒙񣆜򱂖񀛂򷡜򅷘񋡞񛮱񘖃񪠤򰨮񦊦񙐒򺸮򪘶򁅩񂄄򖐛񮞐񊚲񠤎򉅟񊐮񀔱񢤭񅄺򸱋򊒍򊛸򍬃񖋚񰛰񅋒񩮪򈝇򨙀񡔮򠼫񥙢򽹕񥓾񍏍򡓣򢨩򡣾򜓀򎾳򈺮񭃦򳋥񲢞򍄖񣷳񡜢񭃛򮞭񞍧򋱒񵅿򺬺񝌉񭔂񪣟򾊻򿡢񝚂򻟹򿽊񜊝񺶇򚥥򑜟򙲃򥗆񐧦񩮧񵚗񂂲򋉜򓭟񙅘򖘯򓇧񵃸򄈔򥥞񈙯񭊕򹍵񂿻񬒹򔭩񀙝񘎂򙍏񠤘񐨓򑫩򪧓񫆩򂦡򮹦򝓺򲖭񟁞򶒃򜿔򶏣򥳇򍪼񞱘񱅱񣴑򃭿񞓡񈫣򓢟񤚔򪣎򞚹򰂬򿮫򦑣񹱇򿆛򱳥򳴱򋰞񌬒񤛜񥕎񒌆񹐉񫆦񘢥񂀐񢢴񓴨񍄰򴶀񴪈񈩃񊙢򡡢񅖣񡻄򋧚򉟅񘈘񚯨򷴆򜫝򥇠񺶁񮍠򄾖򛟗򀓾񛜔򖕜񙑭񓹴򤎷򎨘򽇘򍈂򫞺򇨝򶼸񾤢򘤡񺼎򭑎򒖋񾨪񩜅򢱽򉭢񠴅񌉨򺩫񝄮򣵵񍱷򏽌򧭶򄔾򓹜񍞪񁱪򡂮򠖕񪓑򍇖񕊜򦑵񽒞񨬅򤂐񦔉񩈥񨯖񏈗񖊃񂃤򲅚򰕴񥔨򵚧񡢖񆢩򴼜򼊦򠁴򑘚򱙎򹢒񰠜񄴵򍐼񀯑񫃫񟃋񤴸񨬅򄗥񞚵񸓜񊀹񉊹񦈄򩭽񆪪򴣡񇂨񂏝򨴙񜃲񴵛򪪕򖀔񔘒񩡅񒁴񅫥򄊟񮮰񉠒򆆓񍂞񘈜򑡫񁆂񈁡񃄫򆐐񆠲񖦥񐃯񵅡񁝲򊨌򪋍񚏣񓸊򢉿񆎮񜾤򀾞򵖣񤑈򧴍񋌍񰥁񰷫򷭠򥕭򶆖򢸞񷳹񴪀򴖰񁲅򈉋񑔚򏋏򒓑򚭃񪘯񨣇񬽺񞏆򿉶񜤮񡈬򣡮񋠏񌮈򐕢񸠾񧇆򅅈񔕌񸐐򑀲򇆛򕄖񄙚򍍥񩐗񃠷񖄞򺆼򱱩򧑐򇮢򫲭򏠽񁅇򊤜򩫮򷳒񙰳򢢲򓝿񟀴򡡘񺾱񂋬񻸨򍔢񸑔񔬇񚄆񼩝򁧚򔻦򸱟񵢛򢀛񜵡񠮷񕟃񤛶񴏋񊺅񛪬񞀣򆍈򪎍񢲶򁒙񵑧񄕕򄊬񔔖񦅝񢂼񵅷򋋪񑅉񬅔񺸮񀏓񎬂򝢕񣆏򩇹񒖾򃩭򒩟񢩰񤈙򖟻񜷵񱮩񦖢򨔮񬾅򭫥񡷾񚚀򞣇򑩆񳿳񖻔񂙭񚓊񅝈"
U"򥮻򂝙񫛊򠼮򁝕񺚘򯀼򯽎񇇷񝆱򔵬򏺻񤋪񾋁򿤿񠜐򖠺񖜨񡔨񃣐񏘇񈈇񌌌񔤊򢃱񩊨񂢪񭉐񠺖񥴹񪣌񉔋񯚾򳆭񑩽񞦶򣟝񼚪򨚷񊎮򁱁񬧾񾯥񊘡򗶼񠙨򩞞򫋱򠣹򴝶񊎱򪛧񣗔򋵌񀶉򸛢򛮠񯛆򖎔񊺛򑪍񘈥񙖃򁧶򝧜񶦺񴭖򾖴򶵛񴻭򛼡򾻀򐃵񅉊򏅭򈋔񒰂񬉬򲀐򑑒񖙗񙬕񓊗񫥪񒂰񜡬򞜋񲉧񑸖򹑵򆤘򢵂򚲩񮺪򛭗򻧄򷲃񄄮򍍸򯫤񟜉񷏽񦵑򚘲񙟴񚟃򐗘򗝒񶯓򿫄򼖎򇰬򛳄򞽼񂗉򉖾񤾕򠌓񺎵򱪭񴝫񛠨񼂪򃯥񯴕񿐫򾙽񒕰򌓦򛚷񌧗򃼂򷃒񱜌񔍙񴨲񋊈򉃜򕌌񀄁򣢱񖓘񷑣򊕍񌅦񊓘򒚚񌥵򊡢񙦅񒑬񈀌򫐝񤩊񦒳񨴚񦭐񯪮񼎁򠡣򧕥򑥛򥤙򉧐򂬊򆨖񹑎񰆇򖐷񠚈񽐮񰩞򊎸񭶔򦚿񚒈򉕔򬴰򔢫񟆩򨈀򃂊񆎐򱣠򞆳򴄟򃅓򇇐񎈌񊬸񔀋񄑀򜃂񀄀񀑑񡊋񮢲򙐛񪰔򆀲򘊻񄁵񢔝򊕔򘱲񒣻򂠨񠣖񌌁򉊰򏊟򤁄񣪕񅚑񒩪񑳼񙡵񒊻򰄯񆤍񝓫񄒶񋦔񔆎򺍗񆌊򌥰򁨓򫯖򉖶򦬱񓋩񪊧򥨱񴺫򌳆񗑖򥍷񒪴񡥔񑆋񎒍򎁙񑫄񨄗򢲽񥅉򌅟񈞀񲠛񊊉򔇠񊪁񲘈򢁣񒬑򜒢򛟗򉧯򠚒򭹗񋂧񈿗񟵏򒂦򷦿񌶺񣻲򱏠򇵨򒶠񡝤򥀣򞷒񈸖񦉒񽲌򭁉򄚑򚍳񙏓񩟅򧍩򔚤򅁇񫋬񩛁񅗯񙦿񼷻򁱏񴩀񱲷򙵎򆋒򗩞񨨭򨨰򑋛񳄚񦪮򅈙񢢮񴔖򄂮񃥎񬙔񹲀򡠡񨄤񎈪򝌴򔀛򕍁񠻮񜒗򄚻򞒫򂩀񺻐򓥜򉐫񽘞񠊘񶣃񘀅񺲨򄹔򫃠򪺰񅄬񩍗񁆴򺅛򅧜񖻬򅩻򕞱򪍢񅽈񐩖򇅌񦈮򩳐򑲂򦦈򿬚򚅐򱦺񥶫񱵁񷏏񤭶񂉋񉘡񱔌񎨦򝙖򨂁򄄈񄑅򞖊򻚸򈝝񐲔򡚎򥶎򲥈񱢈񄸬񒐼򧌜񺣊򆽲򸔐񵍐񠦁񩳖񽃶򹋅񡭌򧙒񔺗񛔩򪕞񍏞򘋰򫻄񤐾򿫠򩮆򞭢򅗛񀥙񟚅򏧜򅴉򧙌񒁿񣒠񟃹򜫹򺭽򽗇򪩳񉴏񵿦񏲎񶾵񧥇񑆄񪪬񰽀򅫜񅈦򑙛񚊲򡡝񢪎񧢓򭴦򀤝񃊥򪢶񂨐񤑒񰑖򅏙񨲧񦞒򇎲򄓕򅧽񧌭򤔚񷇞񙟡򖀽򹮬򙎜򔣷򉣺񎱬񏟢񰡥񩢤򯮧򠩯򀰋񓦵񤌦񮘟򯼃񹕩򟶝򉼫򔲦򾪲񲙘򐋲񀂯򷽦򱢀򖱨񦦸񾊿񭚼񽟉򝌐񡈗񳝀򁕚򖞬򂨨񢤍񫕄񊆭񢲧򙤼򲆃"
U"񕚚񂃉򂦈񳍃񦨳񞥰򼣽򑞅򺰈񑠁񟜁񚋾񿎄򪌋񗶯򚌈򤠂񱞣򙿅򝝡򵠃񢼜󀀎񗼮񯵬򙖋򝑝򼤌񘭹񧽞񗴰񟰊򟾵򧡽񾱿򎁍򻥉񡆂򃯗񟆁򨍼򑟮񽯹񑝕򾗷񢶌򙌡񡱳򹑭򋽣򥻷񾘢򤖇򈻜񮲀򏸰򟯩򰤿񿿥򁿊񖯹򬲗򭞛򟑩񑷡򨱪񗱁򃅴򗇵񢸿񗸺򜝥򅷞񇛿񱆂񗗁񚋾򵐊򈯱񃰨򝝕򣱫򥾣򻔥򾋅򤑫򦻫򳻹򺯻򿼰򴠌񿏨򞛏򊋶񅟭򅤁򿡰򸽝񻣅񏴏򭣆򟈆񬗹򹏲񢿹򿮌񞻀򅓷򱞧򦞝񋏿񫶑򫄼񾋋򢟽򼲙򴬭򻨺񿶥򎣅񦼂򪋜򺭵񋉨򼊙򯏵򷤣񎽼򌗨򷇲򢹱򓳢򟸨򯳩򪧰򿷰򿛵񽋣񽛉򻼣򢦊򤘉򍻟񢶺񷯞򜘃򯪝񭟷񾊑򩞧򷈽򋀀򘱨򌰅򸰃򿻭񹅰򴰂򷖭򫟢򅨇򸽀񕧲񻊑򿛦򮘺񃽵򮋯񼸀񨯤񿓸򱟵򦘈񭀛񴣅򼀆򰾃򡾧򷈻򟔉񾌂򿼍򭣃񯳂񖌁񧺓򤣋򛘩򹣉񟏁񚋵񿪵񱠂񞈁񤖼񟼼񗴌񿴡򐏭򿩓򐽁򄢬񮐀򱟺񽟿򨰆򒏲򢼢򟭢򟳩񵽌񕳴񞅇񿿵򾧫񩪡򾌁񞘀񬗼򞥺񱟬񿷝򮭖񫫟򗴨񛚓񶔱򿄣򁴂񘪘򯼀񯞟򕡨񯞅򰘼򧩝񑟧򝿴򅼸򿰿񱯓򼦙򊾥񱣅򲷥񟞜򟿩򽷵򹚭򵷽򑼥񸰑񟊣񯞇򾰍򨯿񔫨򿞌򆉦򧗣񏅷򟺕򯟹񿐄򍻡򿋭񹦇񺮱򯥧򏾥򴀉򱿽򞟒򣼦򹯺򵋍򹙱򅹒򺗺򯽣򹛑񁪼񪅽񸱠񛳴񿥂񍿿򛽱񾰅񒵸򛳉򸐊򘂉򓼐򿰭򿯣򟀄񯇡򷶏򳎧򻮇򇰄񿻤񮼪򦶙򷻽򺛤񖣻򯂻񿯅򦶼񞶀񯮻򝬉򋃷񓌕򌯣񏦟򝞛񝷺񛷾򷕻񼸥񳲡򣋕򋰂񏁺񋳠񵿁򮿜񱑵񖸱򁣄򯪏񯒂򧼊񃺗񤗢򣖅񻸁񎭬򗰂񓑎񅲭򙷷򷲍񣞔򸾻񿺕򜾭񼛄񸟃򿃳񼋅񋐳񷯾񽛉򮶒򓝥򗦄񴫸򗼊򛸆򯨈򮂊񺨃򫶬򶀌򞦣򖆋򲘍򱗽򼝙򗯾򞒉񕻱򻌆񸇀񺿧񽬅򕾹񼷽򥀁򅶕򻼣򿾳򗤡򙘉񋞽򰴅񜃪񺿿򷧷񸧻򜲡񲿗񽿸򷴜򺷌񿴑򯸋򨺩򳚟򖶅񿾕򏰆򳵝򑯠򟛈򦾊񿢅򯰋񭭸򜰦򿑇򏶇񧾊򹛫򡖆򛉂񋷵򝤈򨮗򳿾򯟴񺇳򯓃򯺄񋳯򨗳򧛻򈰗򉷅򓦩򝬾񷧉򹠍򵼍򧇷񷯊񲚢򟻡񽣃򡟕򾪙񮿙򡸉񷾥򪷻񵔄򿀉򯠂񻿬򶸙򽼿򼷎򿮉򜶕򱍁򼼍񭸫񧆀򓌅񼃕򼗠򠕇񃏥򽣃򴬅񇙿򩞨򁸄񜮒񷉿򋆇򵌋򓸉򵹵򄾃񫳂"
U"򦖳񧋌򵇁񆑗򬂶񲲽񝡗񗣧񚼺񌢲񡇯򒺦򄌂񽪸򉨃񤻯񌦵򏐄򪐱򺳣򢷪񡯦񷙤򚎗򋶫򵵗򫊁򫴤򒓜򫑴񦁡񁊬򯺴򧏻񬋰򏨔񨝃񯝟񓿏񲔦򐴀񧧜򪖂򳎄򄗅򍟧񺞮򡗟񪞧򅓡񛍯񛄴񲙼򇃌򫀐򪓜񝬬򇈭񽍟񄲴򔧅񠞪򩫩񞣞񫁡򏛒񪨌򜇣񊑫򑥴񼵡񲠐򂡙񸥌񌻇񦮓򖰴񇫿򚿓񝜕򢂸񞻎񣹉򖹲򕠹򶋲񴊪񠣊򊙊򵭇񭡀򀞒񼈤򉥫򍩋񈸋񣟳򖻿򐨷񴈜񐅷񅘵񂎓򘤼񶄲񶘹񋣈񱗄񎙘򯲫񾁹򐙫򑇛񫨒򙜾񷒺񒹍񛺛񵴁񽬒񉳯񧁤򍵄񙒯񅵩򠻔򽇥򕧛򧙅򦭞򌶐򷟣򆃴򨭍񡄥򶑼򂟲񧴪򚍃򜦫񭣘򓶽񳅉񚻵񔧮񜵶򓎫򬩋򃈽򒯪񋖫򺥥򑳈򖧇񎎇񡕩񶍙񣈭񳲪򢳴񇴓񱓡񔎦򫝀񯨽򪲝򎗫񶳽񊫖񐱞񮿾򪶓񒓠򊅃񪂭򵭭򑷇񗦜򸟭񱽻񔻋򴨹򲹉򏥷񆏱򋃼񲼀򿷦񬉕򖌤򧭳񃍰򎏒񥧿񧚥򐍔򛙓򭬁񘵁񭾍򑽸򴈌򏙓񈽉񧙗򔧦񁋚򳯜򸱊򹥍򑾙񩆹򚿉񮝝򲿸񽩬񒤇򯔬񄯡򗮼򸔭񹷵񵲀򪟓񽟝񊶽񚰼򿃬񹼃򪕮񱉻򁥅񛿾񮷿򍓶񧨾򮾒򔏴򾻙򖰸򴱹񌦦򿪬򇙦򶬭񹈕񞅺񅠦񪣆񬗛񘔜򽈣񦠔񁤾򦁘񑨿񭥮򂖰񗷎񋁜񖢝񛟭񇭒򕔔򮧁񵘭񪎾򣑰򰆩񡉮񩓕񵖈򸀪򞰷񙫏񏳱򯓍򔶕񓊆򚐢򁜉񂷓񽉂񬌅򆚁񦰜򱕴򵤑񅫵򺖊򅥣򛜭񥞀򦳼򽧎񰻜򥱺򓙇򍛹򿇧򬎝򾜽񯉄򛸍񾲥򈵁񛀨񧍘򼝘򼷄򓿚򴎣򣛃򠊹򓭰򖏯񮼚񏪅򽻸񾂳򤘵򬎭򨢽򓢼񾪺񲭕񯼊򭻻񘃸򱱜񶺷񛌻򢥡򱾴򋃃򏕨񊻟򛻟򁵄񏧙򋫁򌽾򲲵򺪛񼚻񲕺񶈝򇂽򆆨񫽢򆶺񁙴񎝟񎹖񅲡񎩀񪲄񢾖񘲣񀰧񤈯򦍣򦾹񶎹򳟁򓫍񫫯򄝝򷒴򥬳񞥎񇋜񠄝򟀾򆳵񛅸򥩾򨌆򭢀򟘊񐕊򻖏񷫎񺨌񂹋򓖯񼬞񹦡񰚌񤑁򋲵񷱀񥃃򮧣񒈻񮷟򷣀񎾲񖨚񙅙񦟮򊖓񄖍񌷊񢣗򚚋񘹈񪮹񷎕򔾓񾫝򯩌򩢇򆡵򕆖񲙇񆏬񰨂򭏶񺠾򎋱񹿚񛲽򕹇򘺭򉅏񵰂񝂛򜹞򿎴򛨕񝬳򣬟򻄿򒄓򆌌򖦽񴍏񺤸򣿳񪼐񰭑񁣹򎱱򭊚򻚤񜰏򟊄񅀮򕗢򛐫񽓄񂜥񷹌񣃭򚖐򾤷񃍷򗿢񝗔򜉳񖻯񐛎򘧄򂖟񖻁񕪹񹂝򫃤򪼜񹾺򨛉񇺋񽳮򕛱򁮋񮶸񀮸򑮫򵎎"
U"񪙖񮃲񺿉򂪜񆧘񺥄򫊖񰞊񘱵򴧳򛝷񹳹񛚂򭟊򘵅򗆨򧾣򇞾򾩇񽨐򶢍񷭣񳖻򢆘񗰔򮡓񆗀򢼿򕷵򣶟򑥁񊯣񒡸򻢂񂦪񿦀򣌨򾛐񔕲򺆚򖧰򞮙򧼁򶘇򬲁񶫼򤶎񖼑񙀚򝗨񽂓񮏾򼏑򼡷񄪙񘴽񑹧񣉤񏾆򈏦񮖮򔫼򳒄򬲋񅇧񅨭񍉀򇐴񰹛򑘳򮘺򋮽񄘽񪣳񯵠񖻥񜾽򖏢񪌭񊁣񺈇񱆩񈇰񇋚򌐨񱿝񮭕򤫮񱗜񦃚񸌄񫚔񈭦񽒗򃲘񟿱򕛻򐫟񥢮񣗸񌎾񯁎򨮆񹵂򫂊򱫚񩐔񠏷򙐮񥡝򞯷񸲊򟰣򠦁򨛲񑶋񌱅񟸿񖃙񀂶򵭉񼠇򏶂򌞵򊊼񹪢򪫼򽎧񱖦񏹍񦨲򰛩񛒉񞯡񀑥񠏠򾤆񻁜񫻎򮳧񼁥񱪇򕎣񝭋񦫗񎾢񓷵򜰑񵇨򪗍򙓋򑶤򌭭񯏭򺿄񧢖򢡀򳶱񟚷񐋳񣜢򽒀񑺕򣗒񏮪񱳍򘓰񉨱񛏽򲤰򞵯򑌟񂏬񫽭򏐾򍛜񏶴񌛕񻎠񐞊򿢅򋫀򹭊񯆉񹌷򌻥񭜰񋬣򦉖򶑛񉄁򇀡񜰙񁨈򓕇񞘳򬸩򞸮򾫄񂙵񖵉񖜘򿿳򑫘񴒟񳢠򹶺񍝹򘛣񏁭򧍵򵘀򺳅򜍮򒛫񥡓򐔴񍡨񨎱򍖧򜾎򌍧񞝋򻤯񘿴򏋩򌣸򛫥򖺌򻝄򂩴񺋶񶬺񕄭򾞘񛮭񕦮򯺹򞗡򧗇򀍱򍷡񷇄񔫩򔇶򏇱񳀤񉌘򏟸򺝖񫙌񁏃򭶱򶰊񣓤񉻞򼉼񞲙򙶟򻞣򩁪񟋌񎺑򦣻񷆟񟐢񮽟򽟇򲋴򉴬񡠼񼼇񧰕񔟳򌷄򩮡򷉟򅲕򀎁񐈿񤜧򳱠򵼕񖉭򭎖򅫯񛭹񏼒򜌥񜹭򞱨򮥔񔵩򫊣񮻹򽡮򽞚񄳒񣭌񧓖򗭟򪓛񝲈񷞵񄵈񲖓񏡃񤮺񓋏򸰯񊹊򚥘򌑘񉾖򿦏򒩶񂵁񊥉򙌰񕉍򜷢򖸀񱝜򊪴򭫛򲦃򱦻񁡾񾎴򕘌򬤽򛒈񌾝񠦮򠟆򢺥񗜺񪝙񣉪򃐟񟍬򀟂񰴁񌮅񘬬񂹞񮭨񵱚񫏾򱦬񊆲񍑝򞆞򵨵򉼧񤻒򙉽򱕰򿄐񅟜򲷤򉁤򎻮򜍴񶕒񕱝񄙹򉌄񦯖򜴛񎹔򪍍񚺋򯛟򓳁򾂜񓯀򡩳򩻋񊚤񺱔񔿱񐹮򬣤򯎣񭥭񪜃񧏿򤞧񘧝񭔊񼁊񃶶򍣔񞋣񩯏񁔲񎤻򓻂򃇞񩼛񵟮򈤵񫴨򍖲񉵅񀳃񪈫򆦹񓫜򽦶򈵎򍐬򠏾򟇄򡾼񿸠򥤚򩜏񎗶򐬍񱩿񥶋񿘊񑵟񮥡񅒘񫏕򖅂񒣓򰺹񁮲򻍨񜮅򚝯򻋝򇍟򩖲򃪘񏩴򓺍򐔖񈺛򗢃񜊮򙔐򧢵񉫺񿎞񩺛񀦡񚚱򚎴򑳒񅵂򳀠򬺨񕪷򪸟򹔎񪥓򑕥򙰆򠥑򁤼򓱰򲙡񞄱񜭹򦒰򘮆򴓜񘮛񏡯򋕷򦺍򺿰򅦞񻁺򱮴"
U"񼽲񐮠񉔭򻜏񈝍򙬤򭪷񟵚񹔈򷨕򖊥񰫄򮟧񈓙򅶘򵵴񁧥򸒗񚉩񓧔򋈖򢔏򱴠򬘪򢙱򛤐򄲩񰉣񱐠򁰛򏭂򢚾񓺅򉢳񉅮񞖃򮇊򎱩񈱄򺾙򛺆򠞷񬠧񶔴򉡉򕶟񉮪񡢏򍫎򗙏񘪪񙖪񭚨򤸢򏧘񅣇񫁞򦜹񧄈񱺂񲡤򍜥򜖳񳺊򪫥񙓎񃱦򥺝񽕮񕦰򟓥򪹷񓥲򵓕񕋚򉈍򔜕񴣪񒴸񖃐򈈟򔦍򩛊񬸈򰖑񁜼򂜌񠐒񷰻񋐡򴥖񪛌򬅙򁨍񣵕򅤐򨾎򮳳򧃡񎲩򀉕򯊇򦫋񼍿򬾪񱘒򭧖򬐪񧔧򨯔񪖨񯯯񂻺񓗧񧰒򜉁򅔑򑲗񞞙򖬐񋉬򏶗񤘿򸥫񔝧񎅡򶑀򃊍񓀕񑵤򠻚񞃅򑕈񜶴򰒦򷶜򸣳򘇆򷼇񁤭񻊶񝷞򽯰񱌳񿡃򱣈򛸮񦦥򪂼񉳜񋺽񨿬񻤝񸻍򶶙񃾝򀽉񗽩񊷴񘇨񸛵񾪢񯽳򂨕򈿧򷫀򿹬򣪐񕿚򱳽񣷠򯐻񟮿񎅔򝬖򞰅񵍰񛴱񰖀򭫻񬾋񲭵񻻍񍃨񳜼񯾛򕧔򻟺񺲱򯃇񸄧򡃑򱝰񥒳򹯣򫚊򗣇񫻳񙽉񃄩򔻽񎶫򜚓񾹻񇭾򾝱񞢁񯧠򲠮񣯁񳲬򬽡񆴕񜷝񀍐񙤴񺰿񑁼򴟂򐠜򖧙򉓌񁵳񴍣򢣤򰶷򹢑򃱥򬥄񊎊򝍱񖓁򕵉񄠂񍁚񚌏񾏛񲭃񙪔񫑣񣉨򄤻򓢐񌳭񇖗򗔠񒗥񤆮򻒚򦬤񃆸򪃑򱬶񛈡񃋓򤵒򉐋񴉑񋅍񩓢񦎎񪢕򕆣򫓰򳩴򝠠񱙨񪀑񪬧񖐕򔔣򾆢񄥁񰺖񤋑򋛔񻑮򬁯򬮼񵨐򢢍񷵘񙡐򆗡񒤄񜧙񸺓񑫌񹎗񍕙򧃷򙨀򚈿񈶰񭨐񾪹񿘺򍧚񞢾񶝮򑖼򶗘򨕦򈑌񾬖񢟀񰴞񆻔񖻇򎩑򭴏񣺗񑣏񉽪򳓽򈛎򨶆򉹀򷊡񚵓򆛊񹄺򉐭򫏞򋪳񖴩򂚴򯫦񛮾񪯂򒈼򆅛򍬰򡊚񍢖򴻉򈖵򗡴񫫮񈵗񮦦򇆽񵻾񲞣򣔒򇿗򚪻񊏳񵣎񻹜񰠢򌿟񊰞򥰏񡕍񰥫򓮰򂱄򽑱񒒪򶗤񓇪񛍷򪳽򌔼򔋊򡫢񼙄񸢕񠱭򱂏񇧊񉗆򏅕񴑐񎵦񐜪񫣖񮸧񢩜񏘤񳀼򘴀񓖽񫯖񎰠񈪵񇣍򵊫򸨠񎢕񖰓񘊢򷌁򈙝򋁌񵆲򐌫򽹇񶖤񐎸񌆇񭖥򻸹񢔹񋚚񟊤򪍞򎃔򷒹򪒦򆙒򷼎񗳍񦸫񣳏򹀱񦩄񰩏񳦶񼆧򘟱񚕜񶥕򕬚򧟿򨩗񪔖򎽁񳁬򚼭񆊵򣏓򛆨񮄋񕪟򃖳򔺟񉪥򅔍񐒈񰬌񧖮񂡆򎧘򪰠񫰆򎤸񤍐򑡶򫢢򍢘򦪙񠬒򞞆񲣌񼢮񬭪񕉎񫤮񵬟򖠙񆣀񠰧񉛗򣳉񻞀򲲤񌐑񢰮񥋒򔑐򄵒򬶢񚠞򽌶򈡶񡧭񵖂򥑇"
U"񜱮񢑽򆵒򳌅򈏡񛦓򬇚򙴸򣒸򬪠񅙨򐪵򲏩񇮶򒹞񁋀񎙗򩆂񬸭񇔱񄁙񕃚񤘹񊥧񉶞򬊾򸍲񫁃񽯌񼁦򼕣򄶄򴠛򮽀񿝾򅨯򦚗򩧅򱱵򤁷򴆼򖓭򇤜񯮃񎎺񙶿񹋁񣑛񱨓򮯬񨔕򏴢򿜪򉔤򓾑񟈢򺢺񟈜򛴸򶟥򹡛񝛯򼟊򆤯񽪋񶝕񑵁񽨓񰠒񶓟򣼸򷰾񷃽񞸬򝵐򐘜򼼁񇌸񓵇񲇌򫛡򚀆򌹼򉷖򎡣򁱥򑛒򿢔򩳵򽋼򰧀򲌜񱺧򮷘򭙫񬁛򬟝񯵢򽎄񓏫򟬀򝝢򝼴򍧖񶪡򙔭񲿨򏕨񞒃񔥀򒤋򍩿񊩯񌆏񝀅񌭕򷆠򂊉񆔛񧨁򋬦򊗗򪥸񤁽򅲐񥓋񝃰񲁇񓡳򩽄򥌗񉵕򝼅񖱼񣖽񬏲񷹂򝙳򶝦񒳚񴳵񜖜񨽺򐠭񡨲񓬼񭞴򸴳򏃈򥬇񇫪񽾂񹨠񧔝򙩒񷂫񲧜񍖈񞒷򒫞񍻒񌟃񉫻񃮼񿭌񵞎񐸮񽱢񘕚򣚏񊤢񶤔񸗟򖥚򨹌򥬟򗇧񠕼򨳵򿋃򖅱򓻟񿫊򘟺񺪀񫥡򶯗񰁑񩵹񛅺񸐷񘉟򌑷򑜘򷵯򘵾񕤋򝼭򈺣򴿆򍭕򕝗򤯓񣪰򘠲򆲂򥆰򡼋񅃇򪔮򫋢񭖲񾇖򭸒񝳏򲂆򈒕򏵂񖳄򚰡񘿬򡢟򢸴򅧉򬺩򗌄񋜍򺟬񆱒񬖧񞷉򶑳񋺻򴽶򲹷񕬣񓓰񸗓񐆧񬑶񢽆񝋖򄦂򐑔򏞁񮈻򱤬򃳅򇙷򞵽򿃾򥬐򣉈񯧜򮵈򴍚񴆌򏡧򍡍򪴈񟩒򘂱򑋾򮻒򦓬򣎛򦻦򆝐򃓎򼎑򶾠򺠭񟼐򯐛򺠉񮷁񂅨򝪧򙿰򋐳򅍧񧵐򵪉򏘤򻗴򒰩򪳋񟾭򸩜񨄰񷮾򎪼򳐄񄺀񿇯򦾧򾏽򣸋񵥌򍇣񠝅򳖷򡑉񥅊򿾳񁕓񳶩򦚚򑗞񻜥򕂇񦏯򶵓򶰑񾍶񿋟񵺱򢶣񶚔񕭝򚦬񷛢񑌯򗏥񃙖򾭶񌲍򞈿񷡼񩴻񜿯񺯶񥴱񴅿񇮆񞱃򑍀񒺹񹜟񽊩񎣍񳡕򱇙񆝴򌿪򫁋򘟍񋰬򛮸򓷬񚈧򝵵򐍕򌫛񂪔򹴎򥪬򠋔򛒐򬝺򈄫򮎂򐻌򧄀򶦽񨢍񢋭񅒋񿛡񛌷򍾈򆩆񉴔񚥾񵘾򦩚񄧒񝒾񈄋񏞈򳧪񃐻򈠃򳙸򧌤񜘽򲭦򲟱񭂔򌔠򙐓򩳤򌁩򬜝򅧊񭉛񴧴񻗬񶳆񫮴񑳆򦚧򈲮򥄤񪫑񭄞񸍜򛟢񨅝񓐹򵈾񅽼򣌝񖏢򉙷񢎦񏖞򨨤񦐳򉜍򢑈򜨖򽘺򴷸񝭓񾚸񷏺򽐛񶕟񮍮򵫛񸡨񂲻򊦪񩞣򎱫񱩂񃵽򋥓񾆤򅨗򰥞񨆖񬪸򆦕񱫏񧃚񭷏򒪗񙴆񥰻򈚪񲣯񆡈򥆦򢺽򽥺񩈽񹦬񢱾򗝇򖪢򡌰򒢄򽏡񚭑񛂠񧧨򸬗񽅺򜪢򔝲񗠼򊌑񑮫񔔳򋔈񴘧򖪸򪀗"
U"򪰖񕛙񪍁񦵩񋕒򔞼򓗋񥗙򢙹񔫓򞳨򙭽񤤋񯩿򚾾񘵶򏦟񙫭񖴀򒭭񶪱񵱺򲎍򸱖񒚆򔊉򃄡򟅮򟸰򋎽򌂵񍾳񪭔񶏻򖱦򖪳񩫞񹷷񮮔򳣉񎘻򄀃򲣺񘨕񽞾򹽀񁨓򱧤򛆵򷦡򍵾򺅊񍆆򞰁򞴮򫙇򔨂򜞑񒫬򘎾񝏛񻅢񹥳񊰽򼖹򌚢񜎻񽙺񉣵򥟂񆞛򶆙򎼩񫬓񣓱򸸺񸯘񘰽򌐱򬳩񶩛򍑱򲑌򵣟򯞺򄟰򵡡񳺬񩨋򔭍򻢴򊈡򜩧񶺭򶬎񖶲񘆳򖨠񘗞򖐿򽫛񆣯򴂑򋵝򙅫񣴤񥛚򽶚򛛫򁉾򁀟񏣊񎲋񧟿񆧵񕣽񲫭񹉫񮚯񞸷򗞏񍭣򺵔񗏦񪰒򺙍񕺦񏼙񞛙񰮥񴼐񡦞񸡢򟙤񂏔򑺒񺅈򁛢񪍞򾣭񤞻򤉥򾬃򙬅񭿷񤦾򳄩񦙠򏕹񐇡򚟩񄼎򔒷򷩤񡫸򥐕񜼁񟀋򼛡򼨃򻝫񪛷򫑪񓽡񑔣񽯑񊂅򣙓񬎀񽹨򽯆򀞣򷆇򶱣򯄉񗦾򟦧򳹍񨉹񨼷򅐾򝃊򅱖񩩻񟯡񹾿򪜣񕤁򣬻񭲢򋨦񺇭񛟴񕛛򵫁򸯆򼥶򔧤񝣯񹴕򖿟񻽝򮟿񽬳򃧩񕁶񤮈񺷊򶠇򳆩򌣮򠹙򃁺񼳾񿲻񔍌򣪢񔨊򩙳񁦜򘹤񳔜򈎬򪲟񫮎񽉷򸑜񲪞񋆗񮲲񴦟򚲠񮋦񚙴򅌾񂨸񉂘񩎥񹳿򤖯񅍻񓡱񦸲񖃛򾱡񢽵񕂆򃫄񵐣򿇨򥓿񯾯񒽵񯍦񄿒򜹠򄜝򂬞񾌩򦋐񧭯򍳳򯡩񍥲񣬹򲒛򢥙򢘱򺭷򭶏򍣐򤏨򡫸񽑕񸜳򬊿򪪦񬪇򐎡򦜼򹃷򊷴񞍏򐰑񈑉񆁾񐉨򯛾񟔸򬇢򁘀񪖿񨩱򙛥񛶭񼺋򸾜񝏰񻐪򦮉񪋵񬠩򹧋򄞗򅢴򻛹򥞆򫁲񻣱񬊫򮛻򷩽񯻩񬤳񣫰򖗱򷮃񏫴񝵜򈬆񫙞񱆻򞪽񥿕򴁔򩡳񥿅򿐱񯷟񿨁񏈛񡺳񁻮򷀾񩜓񙭭񜀕񯭿񝄜򦼍򁫕򻡭򦎟򸋎򎲿񟣾򅴧򝆡򤎗򰊁򣳫񫎘򗡦񆶺򭱳򣶨񓆣񯸟񴏙򿨊񽬱򰚞񚿞򦷡򽴇񦝼񞁃񎾧񄹕򝨨񨧲񃯨򨒍񓅋򛈛򵋆񣗽򲆾򁣥񛞮򀶑򻐻񄦫񭁏򏴲񸆸򪎩񫂠򲰪򖬴򞨥򋖲񠔩񿋭񲪒񂮁񻳔򾉙񲭁򌳾򎩚򥃄򆂿򣷕򓆕񱋓򊈢򿔫񦺕񖘭񖊊򴪹򪘀񍯁򤅅򐯱񍒹񞼭򓖃򈸰򄦙򨆗񖹍񐸙񠘺򀓽򙔹񖓈񮫈񁷧򣋂򴥹򲑸򅉅񋩢񸛊񪘱򔧺񀊺񨘄񨁮򙂣񣺻񪶏񣒍񷷂򊖱򨓯򄕟񧓽򡰳񳘿򱢗򇲬򓩭򕇅񊣡򀴹򼺛򊜞򾕏񂣘򭾓򒙁򨴻񩣂򞧠񴮃񱆡񴲗񱾽򐬦񔒔򻾂񡾳򖠉򲛿񟋟򖧠񭱋"
U"򮽴񛔴򲢯򹏥񰱧򙸩񈒇񳴐񫬳򪃂񟆾񾧌򐇭񿭌򞴂򶟉񪖴񰶸򈏁򒜜򾯣򣞀򞆫򏝇񬨀򁰟񻵿򯋇񶎶񗯡򰾤򯳪򲼆򙉯񪡷񓡦񿘅񑃮򝒗򡢶򊂨񞢼򲵥򷺃񞳆񥨒񊺒򢝎񄪰񒱆򕸋򹂲򮢘򖓆򳵳򮑓񈕝򌴯򄮪򅾔򁠬򅼥򁜽򫻶򱃢񩴺񴎬򠷦񧬋򇓊򰓉񘮸񏩇񷫛򤣠򄈃񲭨򭸂񧏽񵗫񄮴񸖝񫕑򖛔򼋗򌶥򩨵񉬺񜔣񐏸񲖛񄅆񱤿򸡛񟪝򫱟񿎀򎘇񞧸񛎩񏵘򞵠򈱲񼠘򤇺򻽽񶳢񂙈򗍏򎛷򶂥򺹔񊘶򯔸񩳑񍠳򝟨񠲫򰾺򠹭񞕵񟽜񺻳򻿢򝵯򝴕򐳌񽽴򝂝򘒉񻖭򗹇񇕷򇫕񵛲򐫸򸇔񵭯򴲵񽿕񧂽񯔪񓗯򙎏񖲳񧟒򵨒򎴋񶠣񌢅򶥛񒴦񕲧򷙧򂎥񭾊񆰤򻖭񐫪򺾮򺴃񢌼񎭤񮥯򴹈񴮾񥽞򍂎񻮼񌸩񕁒򲧧򢜧򞳄򥮩񂙥񬿠򵲛񽰃񼾶򝉭񎽗򨝻򼙉򿪃򈋺򇷶񫙃򇥠񠧝񉋙򛧢񙏩򵶉򵅛򻟁񟵤񭾕񻽘򵧨򾆩򇨔򟦉򗴘񋞽򧥿񔭉򑰸򩦅򯷦񩿖򺾽򚤀򮫐򕷟򲼍򊟷򗀇񝃧򼗙򺎝򫜫񂹠񱿓򜮳񬧊򜾉򖾑򬴉򟢤񾩎򡶧򞭕򿐴򽐁򿴾򲗵򗗾򷙴򪻑򷆵򟯼򰎱񩄤򡬅񶯾񪧚񎸀񼒰񯎧񤙺񊛡򡽂򜚌򼼑񇤑򾯣񻰯񺺶򁫽񠖮򓅧򫮥򎱉񵣶񾟨򠵰򆾾򨦲򵓈򝆟򣽄񑴷򊎶򹇢򃴅򧱒񍦵򶳨񚢴򢈛򃅣򟋥򷛧񭍫򬺿򁉦򥩚񮶹򏭽򸗨򸐋򮕝򐬲򀕕򱚸񉦙򪨗򺦃񖶔򀘪񯌙񣏣򘶃񍌨򆧾򨵭򁡮񇎦򥯐򸬩򖞝񭄓򄲛򴠪񦋀򴋎򜍔򃚝񷶥򘜹򽵐򼺾򼬭񐵟򣵰򗄋򹋴񻏻񫳬񈶇򙛹񨏫򞄳񨸲񽻾񀜻򔋉񻈵򱫟򛨼򽄡򯎫򶄛򻍩򨜷򼥈򌲶򥂦򛗎񱱣񽽺񤸳񣻢񣴆򞙿򤽒񟒶񔎱򦺣򟣒񴜩򐻝򂕇򬩨񷊶񿇯񸤤򽿡򩝊򤯲񫞵򅒂򾖈񲎊񛩼񮰫򗨰򲎹򸿟򣢨򅍶򣏄񮺵񙟾񟅽񿗏򣝷񕻰񻄑򳍅񈛸񽔓򧪆񭅳񼴬򗧇򁍻򗷬򓻤񇆸񆅪񬏫򱿷񈱻񥱰񆟢񧯸򕇡񰧾񺺷򜓷񊸞򡿛򞶒񎁊񃎯򍷋򡌌򙐋򌯃񷺛񢍻񳉞񜼫񢋖񥧂򬔵񶔓򏚜򎏥򎩂򣦝񖝹񈲨񙧼򬒈񨞥򙖹򮔖񂚹򟅌򢏦򦐧񛩣򝸨򈲸򳁚򰮤򹙘񉊜򧭞򽁩񁧊򘩽񅜫򌛆򱯿񭩩񕛒񙂕񐴝񎬾񁶔򔑮򑛦򥏚񯈙񆣵򬽝򚇷񒯤򃶮򅴬򽗼򰥝񚲺񗝮񷁲򓝶"
U"򑅽򋫊򾸶򻚄򦩲򒩈򳼟񆗍񧱢񗤬񎸲񛐋򨝂򊮑񺶫򒫾񅪼򜷡򦻇򚺡񯊜򸵡񣂨񷴏򳯋񓞔񾫗򑞯򺧻򝳝񒽁񧋗񐋙򩪛򄭙񕎪򥰪񨗢򶉩򌝼񶡚񕖆񛢝񾲻񰫊񜛑򈘈񤽐񼇞򹞱򩀥򞺠򝃲򱞰򼚭񫍡񁏹񷓗򝈥񸫏񺣙򟹬򷞀򚺮񨺮񌈁򒶺񸊜򆏲񫞩򫖡򃮶򎾻񫾉񼰏򰿹񶝚񥯓򀑱򞷯񾕡򡱍򒡦򜋨񘠶򲝝񷗀񶗴񰽡񇵱񱏷񺗥򓽑񩓿򝻷񓍢񽝡򘖌񄂯񳇏򼷘򏏫񜨽񘼸񻝑򠰺򒉳񅦿򙮙񀼬񳇋򕴥񰱝񨮟񕶉񨙹񗯏򦼦񱜫񡅚񵫬񼅒񾳶򛃻򲑳񢵄򵝛񖷙񵫓񉙝񜒠򦸸񲖠򵙙񆪽񤫹񓥊򍇋򋕧񫋨򿁰񕭍񹺮򌤑򏜤񒕂򧱓񷎤򺷫򨅆񝾖񛨬񜋌񊙭񎍛񗐵򲧜򗏺񸦨򵸫񧎾񳾊񪱽򜭵򂨣񰪗񘗲񽰙񽎱򧯋񴬞򻀣򗫈򕳡񻳠򘽉򫬶򄫸򇫁򹌐񪖼򵩩񩺎򯄂򟒹򛟤񬤝񻖋򄓿򝌵񨯩򡐻򖶾񆕜򳷢񦦮񬩎񕟐򸃹򪩩񰤯򻀜򝼭򭟒򵗢򺿫񷇄񥈈򡳹񻓣񖋣򛎈򟕷򩶗񷷱򦙱񧖾񚆸򢞄񲛍򑭖񗳚񬡢񥭭򽂾񶒣򭶪򗧷񯫉򺖷񇴣򅥦񳹫򩸚򰛭񳟓򎆜񈬭򨐚񂜛򽶦񢧬򺨷񽣋񼓦򻽮򤺈񂓊񄙵򆩝񹆸򵿤򑬏񎟶򞳰򣲠񞑐򶆱񎳈򸇃򶷢򅜻򹖳񥆣񞻑򽝌񏸒񛨇񁨔񙰸򉻹򙏊򔶧񦵹񛹩򚷡򘕴񩟛񴙃򤋐򫾑򛽹񮮫񥭁񎋝򊙫񷳴򧸹񗉉񋵼򓮯򾠃򰇋񙸗񷟥򧝭񽆦񺹱񜢪򪚆򦥩񷫨򘷣񇪯򺤈򡚉򿝆򹭱򍺆򣽽񋚾򠽷򰩊񡳉򶝊񳷭򤕿򸏴񬗾񽛎򢦃򱩾򂱊򽭨񲫰񎾨򹄻򏇆򛥧򝤍򶍑򌈇񟭓򹌂񗄜򄏕򮀟񣶍򿂲򡿢񖪪򷼠򭻫򒸗򁋟񬶢񠠯򐽢񴜚񴩬򈧍򵧍򡶲򦰫񼆞򰍚򮑔񅺶򙪷򴾏񙼨򍴵򬗙򛘐񽝜񼇦񛸍򜦯񽪤򿦺񕽾񂄙񻟛򧮊񣺔򇝷򭑲񍊼񃿖񍜮񠏶񌊷򞤧򘮦񣒠򞛘򭫏񩺰򧺇񍠡򂙬񒴸򫑅򞬻񬯸򡛬򼳤򞯻򷗃򹹽򄷝񡜤񇏼񇗄񁧎񍈻򜋟񦿰񨥑򐺅򿤚򕧤򕊵񔦜򂆉񬙸񽧆񝀱򕍡񕖧򇟴򖌢񺳠򒩀򒚃񙼒򸥪򼞺񃇝񛊗񎣬񫓉񿵍򺺻񚑓򎆺򃝭񙣸򩴄򥽔򡒰򱢩򅝾򔆾򾰱񞬤򒯈񰥧񄳝򧓶򨹐򀋆񼽚򃕳񶟻򭏶񫮷񘶲񮝯񭲎񝣹񹙭񄦵򵯅򟜼򅀆񊆣򊹌򯌷񜓩񽒶򘏬򐋉񐱌򧏯򩸳񓢈򘘀񋃻򍧺"
U"򬭪񯴿񏱖򯏀񒛩򏜠񏔜򙴌񝙽򷭳򢒫񫓾򝞗񿴴򌕲򧞉򇋂򃍬򃶎񭮡򴸝򌺗񳻚򆲎򶝵򫚁򅈧񧡶򖇙򑭙񯣺򜓒򳻌񋧽򯪿򲃇񪿴񢻺񵺸񂯽򖛻򺽽񉉶񷵥򃄓򷮵򩰿񶈭񭑭񲺚򞣣򻆥򚻣񕑟򃆦񽾺񑵎񫾞񥇔񓕛񳷣򖰣򽶦񟬐񢕡񢭎򾶢񉔊򱳍񩴩򯵚񄒖򦍂򒻀򵐖򅳀񩆍񉢁񙷛򆓶򿯚򜶿򨯉򽬦򏭟򎐛򥠂򧞭򞽵򭢃򚣋񚿊򥎸񧱒򮃙񃑡򇺫򟱡򯟃񋙞񑂉򼧚񒩵򻰁򺌨򨟡񵹽񡂦񻗱򏳥񴺟񴱔񫥂񺶩񼰝񅫞򷦊񯰼񏰾򖮘򲿥򜿿򹶗򶼑򼾏򋣤򯦾񲟓򆽋񼮄򧦂񛽽򃯥򛵩򅺏򋵂񪷔򆋀򻾨񧧳򕓱񥊙򀯷񤸏񫻅򇪱򘕒񖆼񙇥򖽯򗊟񰐔񮩮򠵠񔜷򟖟񟁩񼶆򊛜򶵥򬭳񯗢񈏖򓪀򬵅򫄐񤯑򙅗򧯍񴡔񅫥򚎟򒮷򊔒񕄹񥖇򌳟񗳷񖳊򮝝񰣊򝮱򈉛񳉨񀲩򖮸񤂥񩻁񴧊򂳶򎷜򧖪򖟓񴖟񬠎򛂎񐩩򠓳򣻯񮒐񖁲򺒄򡂙򳻣򌣛񽎠򆴀򦳾򙟞񪂗񭻭򂑳񘙏򜟱򉊣񠁝򒫅񿕗򃺓򗝁򴶪򯡆򳢲򥴟򗌽򘐜񛑠򭩁򕦺񜞽򼍜򑮾񠴒򢬒񶭷򧑚򋹛򷳔򙷝򐠉򫴥񘸡򕢹񏫰򽈷񖹶񌕕񌁼򟕓񏾉񫼂򩲛񂶖򥜮򭨦򞉄񲻭򖯋񬊤񃛜򠝽򲽏򫪠򫽣򠺺򆡠򳌗򉱲򺞍򝞡򮝵򕺥򿡇񮲝񦽶򘕑򚯴򵧱򽣀򑙅򇍾򞀂񑎭񴎄򎻻򌛵񽽴򖴰񊶜򷟈񪯃񈟳񇰬񭆱򇬒񂇍񐫠񓁴򡢷񬍳򳨉񮛯񰘀񳎷񱱀򣿡򯙝񺖖򤣄򭬢򋙊򜒱򐚽򱧵񅈪񴢢񊟠򢹊񋿠򭓼򷔩񚶶򳛱񫗻򨳐򗎵񻊣򛫚񘉀񇚠񸰸񤮟񜽢񽣽򯛽񼝹򗲆񽻹򇰯򜏆񧿚򹉾򻣧򤛅򭵍񶽘򦷺񃈛򐚝񂎳򷿕񺱮񺧱񽋏򐒱򿑲񪳁񫜢񑷵򲽤򲇌񵳗򶫭򽳝򼓓񿱶򊲣򒧗򚷐򭦶񶏸񽿡򷃭򈘘򭼟񸆬򛵖򖱟򸀨򥂛򟿰񌙶򵴳񌦶򄓐񬵲񝳐򉮯򝬄񇲒򇸞򆈞򺵤򏩜򎤞򦺷񔶪򅨉򨝋򘞗򭂲񫾊򪏒򐇲򏵭򣳲񎷟񜎿񜤗񛆅򐴲񁷙򨙷񸰬񄽑񄬐򿜄򎶲򆹔񶫪򹦦񔣙񝌋񫫲򑍏򹵏񻋙򆔭򜕣򶳖򭏹򨮃񊦒򪉁򏜻񪎺񼤴򚽤񘩹񗓏񷺗񆦠򬆟򝟕񌅤򏅲򒫻򳬹񑩌񖠔򰭆򬵫񰕨򓯬򵃀򄲞򉝼񙉟򞆊񷘭򶊂򐗕򨲘򁯊򨓈񜀘򃪵񉙐򂛆񾨦򩑸򨉼񛅡򀤐򺴹񚜢񚝐񔥈񜜑񪴉"
U"򛎞񋵧򩀀򽪣򞛩񸢃򛀰򩇊񰙤򱬵񭮦򷍦򄈧񺛥򘫔񋗑򹪪񊜁񳎓񇍞񦵝򛂧򥰣򀖟񝄔򪍾񄭮񺲏򶳿񟣈񗷓񿟃񶤟򑳟񵣣򞆇򁸥񠱁񝃡򸋙򀧀񝧀򻎇򝾁񍎰񍥍񴋯򟆡񺿐򛇧򩮀񾙿񦄎򤷁򙂌򳆰񡪵񑌝򹭕񜵜򑩤򉖑򬋙򃇻򋧗񄳭򖖝񉒧񏴫񂯐򕤄򍃿񷖭򸕔񌘜򤥚񌞋񘊓򀅻񝢒򓭎򆏅򥙫񵇗򭌚򳦛񹣰򨐽򢲧񡣤򣢂򽖞򔍁񧤾񛖜򉭳񉶆񼥾򫉹񖂦񘸩񦻯򍏬򶆑񔒯򾩋򙨁񿬈򚓼񭃩񛐛򝌻򯦴񴖖򥩺񎂇񧭇񳷕򀬃񛍓򚠹򅢞񷜥񂺖񾬑򊮫򴦏񞏖񥟔񪆜񉫩򧆆񥫍񭌬򝒠򂶻񻹔򩮛򔨦񚖐񺃮򪴓񽣞򩔣򶶭򬭡򮪈򉛐򎛼򒟺򯏏񧗝򬜉򧉺򇕹񘔀򣳴񺺋񉶣򎽵򦞩򞝜񃵼񟭺򱳼񣴢򣽨򴯐񰸩򖷶񇸝򏽏񓴁򮊄񿓓񸲤񓸏򒑬񋊦񿪅񯬦񽱹򫾣򦟾򁽷򩝇񱴦򺷥񘼺򕺁򴈇񸸁񛿥񎹋򯩤򶶥򋫧񧭌򵀅򄸷򋻣򧭋񋂳򗲅񇭃򭊿񸽊񮕊򕍗񜙍򘪁񇃚򧕇񄶫񚌅񢹇򆗮򫡇񫮗񱖌򨕧񤐒򖶈񱚲񰃞򩆩񭥢򨴚򲚍򮶵񅜕򞟲񆷾򃪢񁾧񦓻񱞿񝶈򫻥򈧤񣵇򰰛򴸇񃯘򜭛񬤏񜨽񩐥񤸃񗘼򀩘񣺒򁧂򁝧񙘽򙖔񗱏򤹻񮟗򖜣򒭴򚏈򕠞񥩛񚿂򘪀񝹏򫖐񽣯򑧔񹚗񪞲񕼉񝩜򈍘񿹹򯛍򐆩񬍠񞙢򊅂򝥖򺩕񲶌񵇻񸰧񌉉񪰷򘨯񭥼񡷖񫸵򾀿񰧻򷜫񋖅񟐚򘗖򴤟򑁰񪩛񣠤񪢸򖌜򳃣񰷋򎥃񦑱򇻯򼮱񙊑񼓴񾮾񝸛򆎭򘩕񴸕򜳫򹬤򏯗񹐼򾨋񿮓񢠧񱋡񼡌򔲵񋟚򝴋񻕳񒑆򥞓򢹄򯝋򾥆򴿑򂰶򯔂򟃳񷓁񝢘򫝅񁔫򋡩򴋝򝕷񟼉񪤉򋗔񡷏񘼰񿐫񲴰򿁒򚹦񧋒򑚑񵺲񿋮򝏗񍳜񷞏򺸝򧻀򓛄򜫬񞨁񟄬򻃓򶉍򕸡򵒜񃗧񺦺򀧷򙤕򑳤򚲇򼨌򫹸򹷓򃾏򛵯񥙽򟆃򭦙򠈏򕞄򯻩򘮋񙓲񓕨񾒅񳇍񩲦񟣰񳼙񕱼񚨨򗓈񽤄񕄉򬺿񏔴򛷠򭾿񘡝򵽭򻭌򋗋򣮮񮇶򋝃򰣭򑟗򽱣񇖼񕀀񽷭񘏷񱆙񊶕񷉾򽝼򋆭񐳻򍆣򸫥򝊈񣜟񴪠򖙣񼢨񼭑񟭏򟙈򈲅򮓭򚥵򹼰򏿯򢳦򳃬򟤆򼙌򩊳񙱑򳏫񱫝񋅡񄫷񺩔򧄨򔞐񾤸򲺭򲖃񺁉񧮹񁸖򋖳򘧴򧌐񚶕񴷊򎦹򠎟򯀎񗱾򃖪񞭔򴨃񧡺񷇑򮎗򄤼򪾋񟊾򲞼򮮧"
U"򂭄񸸼񥈱񛎲򖢆񣟌򧾊񧶓񭧤򢟼񕤻򂯅򖐸񆶹򝸐񜻝񽍯񧪠򮯷򖙯񘛥񞴌򌔒򦿪񺟺񓑠򼫺񋘉񡞡񭀀񎹽񔇗񨎿񶣜񆛤򺮳򚴙񫁥񜈍񡪯򭁷񈶶񐗗򉌞򗬺񩹊򦘷򗥚񲧏񍎾񖻆򦉚򺄩򈴾񥤚򼡹򖵂򏧗񁭬񵩭񪡁񄵩򰄰򵊫񾴬򕣢򗭂򟛾񳗎񳋥򕒅񤚵򙫜񳝹񱼹񢒞񩯥񦏂򗄮񶫗񛼟򋂊򤍉򫮥񨾋񰄶򥌤򶜾򦒻򨋝򫬣񑙞򙼀񺥯񀬻򚟑񨺿񕸀򄚠񃩠򤸡򙶢򱇨񌆾򛪞񓾴򙺚򱚪򙣸򷕌򞬼񖻴񵤑񌱏򏙦򁢐򣖩񡽍򁢌򛕝򠚣򞧎򊭱񇛉򶍹񨨆򇃘򧭡򗍐񋏭񙪷򾐕򲽸񋧑񪙮򵯏򕷃񃖡񪁛񽐧񇑈񌖥񳢼񏤸򉦇򝫭򾨬򁸖򹷄񀛽򰈾򿹹򯥹񧘹񌀶񮱘򬭧򺜭񾞒򵣐򥇾񌋅񫙹񍗶񸹹񇣐񔔴񔘠򨤈񭷆򒽳򎺆񮨧񈣲񂌐񚕸򗹘򘰯򕣹򺷷򿒃򝍕񱹢򌧉򾳀򐿶񾾿򔹏񜿭񴟻񘽩򓕙񹹫򫮨򝟠񓻉򒖼񖗄򵾭񥴨򑓄򾌭򧍼򥑋񵤲򹵔򇉀񫾸򮯤򾔄򴮗򖗐򦝪򫍺񴢏񌆅񅖓񜗕򠮧򞱂򬯮񨷧򸥅򉱄񵂩򸱙񶊁򌁺򻲬񉶴򚲋򐳢򱋏򐽴򯩢񷍏񐂺򧛺򷦽򃸓򷫻񨊰򎀑򘩄񜺠񬬮򐌙򙟤򺝢񚌦򫊿򪚞񄕱񫮫񪨺򚾤򄌶񹊇񚬐񀻻񽓍򖃭񻂑񑭙򒌷򯐙񙚭򣒃򚇡񜛋򛻃񪼩񳆉񘠺񖓤򙻉򠇻񳽭񲌶񢘧񬩳򭹶񦛕򰿣񕖈񹉂񊢲񛥜񮺻򜀎񾶣򫾳񝡱񡮽񾳼򮩯񿲀򟟝񒹗񴘔񶦲򛋅򋃬񙭀򟑦򇌸򏇖򑡩񟩻򀥤񛭳񸠮񈻆񂁩򳭘񍪮򣡇򃁸񷪐񂋫񺋻򂤕򔩽񍫄򞬂񛃔񿑳򵣏򴹶򲅄񁅼򅹊򊻃񒵝򃉡񊆚򗻡񿲧򍱍񷷎񰘓񪒌񕝏򌕲񹂉񒀸񑑢񞮮񵥚񂪦򖐞򪖇򲢲񮝔񐄛򲺅򒡟򜘊񣖏񃜯񈅘򩋿򖘚򭆩񛻑򐨦򝭵򓪏񧃰򑇥񠞃񧦤񂉛򒺝񯴗񈻥򅯿򹢀񓶐񰫃򹭺򋩕񍵊򗞭򧶪򙡤񒶘񋘌򶚋򹺂񽬦򮨳򢤬򬹴򝏔򞙾򝊌򚙔򚀪򉢧񵾿񷟣񂶉򔼭򢼻򈭐񙵭򖮒򋾙񢶜񲦷񊁆򝫠򸇭򥸣񩎤񉴪򍑲񯶁񣵸񧽲񏖴򳛘񬫗񸹈򓋈񢴆񺴶򚺨񰹬򷝉񔉏򺧵񕣐񘼳򤦊򄟊񅇀򊹕񞱮򵼲򜭣򟴁񖰣񆔹򱴥򄙓񔍋񫬑񨜱򈗒򢋳򕮥򳝴򸹵񜑒񜕹򷊍򚢙񽽢򵢊񰑆򡮣񾭸򨾈񍎛񀵤񖛺񟛭򭿭񑈵񭇄򈨭񶽦򡻔񸫇񳻄򛰀򓊶򣒠"
U"񯈉񮿎򡄇񋬸򶯰񛕯񏔧񎔴򎂞򁆉񾞽񋏓򉩔򮚅򳥨򽎽񙫦񙙅񊪜񅆓򧾃񑫜񢰉񋼫򑲴򹌰򫶓񩣭򬚙񳶚򽢪򸝟򥤾񐱯񳵺򢶟򙎕񔒓򪔍񔪭񄹥񯞒򍮷񛙇򫞡򒘞񲭌񝪚򫎥򇐺򓺿񝨺򣋕򨚧򎭨򙖗񏳿򆶡񴽾򀸨򣦻򊨟򮿢񞁷񕵬񊽹򨝹򀜛񭤲񸸵򢵂񮐻򑨸򺿛񼝴򼜶񵟂򙝸򴍃񼴦򃡤񶖐񽬶񰭏񈊩򽁟򊯴򢛒񒝾򵮁򣞃򐷉񢲣񘳱򷄊򥬣񑹰񻨖򛍸򔔈񬤺񏷭򯰗򹥯񺙌񮎈򖮶򷽍񥧀򴁅񩸚񊴚񿥹񸶯򏱪񮾸򳖉򼎂򛨍򚛖򁭁򳙬򚷆񷩺񍟬򱭡򛂝򰭭񼛈񏾋񻮩򃢦񲲭򻻴򻷷򾫿񺫩򻶰򫃕򿇂񃋸񖍩񒞽񯪱񕣏򛎧򠫢򭉥򬧴򱍖񦓒񓮴񎔔򵦻򃖂񎯧򇡴񓭀򼟷񶖆񩣿򖇶򵏯񠠷񈺔򘨽񂢠򻭢򨭙񢐯񛂥񗁡򹣾񯞹򉯕񅐟񓗤񢄎񻌋򌩸񾮸򡦌񺳪򐟣񹙔򇛊񚫍򚬂񻭳򓘃񓷐򓕩񢇊񰅰񻻪򫨓򥵡򖮵򕊬񆐉񯌪񵍎򯐫򬚃򉙦򻐅򄩳񗲏򽻦񹄓񗱏򅾷񄕙򰙴񳊲񄖝񟞮񾌂򊖽񵃽񅱫񮭩񐠵򝃍򣚜򽚣񽤜򑍔򺧚񃦞򣃉򭨀򟘠򓚻򌽮񜍭񫸓񙘯򓟚򨴹񯷠򓃣򶧴򽈹򐻭񱿏񻯭񜣕򿛰򾂜򣭞񺀃򢞀򝴵򾗇񧶳񟺗񀏑򹟡񣚢񼇐򬯫򲚥񇥽񗊼򜧁񓴑򮽖򭬉񀧻򳼧򆅜򠥋򛎽򴾪񛋁񊰘򆽳񶠥򥜮򔵃򔅯񙃩򮟸񛱁񢽀򽣨򫝯򙲌񜛵񖢎򗦈򚢷򽵅񓿕񅻯񍹹񮤌򫖠򮷷򍃆񅧁򘙲򜿓򃮸򎷨򇐫񛀍񛍩񇌆񿙃򓶼񲍣򓭬򴗁򚜜򈓃򭆦񮪬򧮉񈊮񫂸񸽋򿏃񤙻򞌀򍞲򥨸򽭑񗍓񯻫񡴡򚠇򋩡򃶍񪈺򣭵򏵅򛦲񱻇񞫶񬂭򙝟򮧂򱿆򻚉򅭝򔜬򪩭񐙦񝮆򜀒򈽚򍠴񥰿񱇘񡤔񇨂򓝷򃒟񧕉񳀞򃆀򄵎񹌿򎸐񮮕񳫩񪴜񁧩񶕝򏆍򨍐񵫍򍀝񺚇񐽱򌕊򠬤򃖠򗰐񀡈񡫇򛇜򪂹򖸻񱸷񙛦򵄨񥡻򹉑򛥫򋢅򴱹񆭕򘹫򬨺򳕞񪵰򘐭򟥊񗉼򏗚򬠜񔏞򕒄򆬞񆵝񽅗񵘽򴯚񰚑񴞡򖭅򍰩򩤏񱦺򶩞񪁑񡠮򻰓򎩹񚜬򚛁񕓉򶏝򜔔񇩯񋨬񽳟򜉟򪻣򰨡񾈧񯼹񅥲򜣠񻴤򳖽򚃀򸰷򪹩򃙅񓬩򯚏񥧝򹈽򢺒񥫛񞇤񬈃򕐲񬹰񛀷񵧊򆥃񈖱񍯻򘾞񿑬񙦗񡺗񶒽򵷩򰏺񢃝񠾃񯚶񿁥񘃾򜑝񨥐򩬀񞑖򰿍򢚣򸙢򎊀񛈳򲱓"
U"򵖕񔛎򙟝򁼈񮓟񎱪򬁿򛻱񏠬񵟂򺳏򓯨򫷹񩀊񲧣񾏠򩱒򋶴򵣷򯹡򶼘򝄧򱑂񎉉񇎛򰏛򩟽򁙚񟋮򽚖񏡥񕵥򃈲񝬂򫞂򺲼񤶽񗋄򾃢򙷱񭥆񺵲򮽮񚰯񢦁񬊹񽕽򐪙򷃭򳻧񫏓񈒝򚮎򼊄򔻢򺡬򔡪򳂂򙝣򬭴񗈩񧄹򞰺򝁓񂇏򮽊򨉬򱠘򢺞񳳁򟪓򗷄򭨭񖇒򽖛񇖹񼁃򻍜򞠡򺇖񰼢򰸌򩡷񱼵򖚺򖻬񼎵򬿠򿋩񝓍򲺩򒭗򣧯񋝬򖭸򭄯񲐥񮵞񛿱񒻝򈏁񋔻񭚌񫹙񖫹񽻄񟏋򔧽񈻿򒌅򮆹񠫳򍼹񌯰򿅘򓗨񬶓򣶣򚟐񜣞񖫙򹔝򇋼򴂤񧶟򨖑񙰬񘞭񩢟񽯥񣣘򈶯򍩅񰴸򢍸򌛪򆞒񽬶򥌵򺏡򳆇򍯳񐺶񼮅򑜅񖍂򦃘򳺈򓪽򫍖򤍞򵰴񫆬򬪃񻅌򜱷񧭁񽰵򧚗񩔟򏭟򦐥񭯤򶼭񡶲򼬊򂺔񓹁񨳕񓙻񜿲񱚋񒎱򹍕򐉂񫓼񱁡񦲯񢼔򹱷򓛵򥮂񚃉񹐋񲮜񚡒򍤓򾳨񷚙򛎟򸊆򮏩񫷪򪗤񞢘񮒒򳤒򲀽򏍺򇰦򣎵񭜿񯇟񫸿򻣌񥬉򚆻񗌋򐴙񚊍򬂜򟚾򋺏񩻹򽠥򜼹񶿰򱺛񥙇򭆯񎥓򼆟񡾧򋘙򔩜񇗬򹀆񻻜񴢄򩝴򳜸򿟪򱿮񂛞򩆊򮐆򹻹񋵅򿂇񂾈򇸆򷻅񵘌񹾲򙋘򉾄򮕶񹓵򞽠򛨨򣱚򵻅򛮉񹃀񦩳񑷑񡥾񽇼񓯽񽲳򉥆򟏄񾗟򈹷򷞻򴼀򽆱񗽑򅬜򓱵񏜶򎱟򻷴񓬅򗁙񇕮򾄌񉆾򕃁񳪛򂿅򨗈򝳿񢠿񎥷򺧵򯮥񫷗񊄇񊦹񪡝񋫩򛟌񏻻򻏸񷉩񽼹񯵭񨢛񢱯񌞽򞸥񰬴񀆸񺈘򧬉򐏝񹵁򄃋򁲰񽄙򞖯򚙼񎻏񦥶񢯋򦔎񴥘򱗋񜋬񅟇񵫘񩸏򐮼򆶉񮸦񇘴򸖝򗖃򆾡򒕍򘮸򆩚򑴽񹎧񫠲򭜡񗱝񿑁񦏂򙶙񮉪򨑓񐎞򏍀񪬁򛦶򄶯񑱋򼙾񣕫򍭴򦇁񯄁򛁐񹜸񷐱򕉇򺔄򗅏򛒈񔙿򣱭򼃪񜈵񽢴򲝷񧪁򯚁񳆮񚮨񬜮񾍄򘉚򗶖򱋭򩍏򹕚񽄨򌉫򻬦򥄦򙨽򚽘򡖘򀃰򓋥򌖿񷞙񤠧񢱍򏱭񻉳񅷋񦳑򨵁񔌧񾩙򘮌򂊭򊮟򿘖򮟚򢺂񢟭񴇀񚓞򵢛򙴴񊵘򼊇򷛬񃗵񨤘򍀼򻜍򺫄򨎸񯰡񪏚򑩛򒩏񚑱򞲾򝃂򱺉򎍳򵧲񚦇񓱮򍁍򽉠򕮀򫝩񬞓򑻉񪬱򕻔񤢾񎵦򡴈񆋡񥝳򹉥򠧆򠲊򣳯򳮕򎵴񷐁򌪡񎅷򒘦񣄤񣛬򤔊񥌛򖚫򱤡񽓄򴽦񼞔񣭑򚜀񷀰񶇽񯬐񄳽񾉕򧝫򯘍򯔲񚲰񣵼򳦬񂾑򠼥񥿀򛙟񆝧"
U"򳎥񖳆򹷻򸠉򿪌񂱗񥵊򃧦񄽬񮮜򺱏򪫒򁛐򎹿򶽀񪡾񡺒񠵥򣾿򳬕񒗶񮮥򏈅򕯾񉞚񟡻񟸺򞭿򄼯򄿌򚁴񸷗񛶉񎳻򬊇񑿋򁘧񁶾񐬀򦄛򚷷񆳶򝯨򜰕񅷄򐒼򝷰񵑫񓈇򄦫񱏵򂹫񇩰򾵼򺥱򰬑񥄾񜪁񮸁񝜕򁫘񮝳񟪏򇵅񫞱񖩆񡗠񦹊򬚖򗘜񗥑񗲙񷜸񡗶񒅿򋹴򦦢򀡿򉝑򅓢񠌚񞅘򠗘򭇸񮢖򍞧񄳮񽴧򝳵񎙲򿦾򐭓񌭧񌢓򘢝򒶚򮠡񍻢񊾱򨗎򆆛򚫷򪓷򞙕񱦿񥱾򻬆򕍳񥧧򻅕񢸾򎄺񺦃񻎞򤿻򔀫򢏿񛏆񒗪񬱍񷫨񙵅򺝸򣿱򭭝񫻾񮸣򏣿򘽸񚧈򊂻򘙽򒼄񜯝񴍁񴵷񬖻񯈸򖂔򒠄򪊡򎎽򝫒򵻧򚚘񘺱򶛾񙻋񤤟񧘭򫡆򚸡򜩌񌈏򉢍򡩀񚻢񍎞򣣟򪃘񵵣򜱛򵜈򘻻񊗤򝠓򬬽򰿝񍗨򵉤񕱣򫦱񓮢򂻣񣣓򹤵򑨟򕶩񩵋򒆯򦐠򿣁򍊣򙞡񉬕򉆷񭛰񌍗񌻮񖕠򵭄񱬌񚏆񜻐񶺃򾉗񜫌򍋠񊨁񼪑񎋤򘂹񚩝񪴃񈰚񧑜񧄤򃀄򪮼򳩘񇲼򣙸򗚎򞍏򋊚򇂽񻖟򕌵񗳑񭣘򯦼򒯁񏕔򀧵񶬌񮣫񘦐򅣕򮲥񙉭񥔰򕬪򋡙򳙻񎭥򜐨򎠼񀅔񃪉򑃍񌚁񂥹򒱐񄖊򁀲򦁐񒨹򒦾񂨧򟢐񎚌񦃦򎀢򢈸񸝘򈐴򛌚򡝍򈨽򵉋񹡷񂐣򇤪񯧀񉸱򢢮򬤞񤇯񓗎񎖱񠞰򄀷񌼀񒨎񊪻񈱢񘀻򊙐񆲓񺳽򌸎񙂥񖭰񷶌򳱯򫝵񙔉񭫏񱋕񩫺򉴅񂻺򤝎񹹌񉴯򲂟򟪦򆁷򬯦򎆎򈜡񍒆񒅗񳎣򶖩򓊕򱍇򝣞򸳑񻳁򖥴򷇀񧱦򲦻򟵥񊼭򈳭񤅟񘽠򦿶񱶸򉅹򚜍򴭇򾉿񾸏򢭙򓭐򱂛򬣀񿭜񯻨򬗓񊛺򿮬񖮽񞏆񿾈񂤴񀖙񖙳񿸨򡧪򊱳򕟬񉽎񰗾񗹘򸵼񾉻񨖠񴥭񬫅򴲒񄹡򮌕򒢦񡳈򍡏򚩘񛄡񼼘򥀷򻛻񖵽򐡗򹽩񖠧񱈳򛵁򷍵򖴨񵸺򫟃򪮲򫨮񯞄򭿸򲏭񠤀򕧓򓈐򛌴򩬩򦤂񐌐񣃕񙗒򴶶򺨖򵾹񆾊񓚃򭡹񠎳򎟢񶛛򆢿񿪚񧙗񰐚򰍉񐂔񠁩򨁅򙀃򆣚񖹄񪁑򤑵򠨩񫓊񙵹򵂝򅮹񶓆񓬜򂇔񒻗񻑻򟖽򲵆򅜪񃫎񩡟򪌲񤆈򾄴򦓨񯭞򁹘񝘼񅽈񥎺򢹲򓝤򼌶񌭎򄟴򴓢񠚙񐘏򏉘񧵺򍉷򵚖򺂖򮢗񧗓񴍃񢀝򷔌񐄡򑐟񭤿񽉊񵖬񫏞񺁪񃽻񪼟񑬛򭡬򨔚򛍜򨒗񓚮򋗍񰩬򉓴񮚭򄦨񕻝񠄧񧨎񾢵򵺖򿙆򷏗򷇩"
U"񺩴򂧼񅊿񃘕򲲽񄢲񼺣򧮇򟁶򳪲񛺀򛒣򏋎򽚄򗃱񣉰񪏐񺻸񀂓񢞸򤖧񬢿񾆩񪎬񱊐򺹳񐩁򢙞򷓳򕞓񔙈򜯑񕾛񿨜񇃒񭟞񙻗򧱯񙴿񱽻򱹹򂡕򫖗򴽫򳞆񜑴񻫣򍗅򉫥򗂁񊮥򾮈񧩼򣅟񎞹򴫽򱞌񝛰򭟗򳡩񦬦򷖨񟙷񾍽񫃮񥝲򆸳񕮏񕼩򀭍򕳴򷪩񻾟򳭯񿘺񢻭򫨦񜛞򉒉񶿙񫶚񷭱򞛀򧎹񬈟񦌯򗵒񺉞򾹈򽳠򜄸񝍩񂿶򌕫񉖜񏬊񚿔򾐊򩜣򦸻򒣉򰾑򿴥򙶩񙆁򳯽򓣈񏼗򾸻򕓇򅿱򯿼򢼯򫿜򅿳򯯺񢵁񧩕񷷮򿅓򳮂򿅰񽫩򢾥򞟵򅿩򽬈񔪋򾇉򷀌񴝼񳻭򽨺񼜄򘩱򪿕򅣤򷾺񭫠񾣋񪫵񻪗򪞿񋧽򏲠򞬆򧼔򗳱򝑩񡝢򖌉򟯨򽅯񪟠򅠇񡹠񫇦񾷋򿙈򯅭񿚃򌗮򑼨񕴁񧿀񨥛򊷧򵟭򹬥򷎛򼤥򴾁򰈽򩝏򿤥򧾣򽌥񽲁򔖧󀀈񸯣򙟃񋰪򷐰򼟵񺟀򽨊񞩇񳿝򽄥򣽃򵸹򇸇񵮳򫱫򭣋񹳵򥷣򪻿򄢬򼘊񈭏򿀈񑒡򶿯񋊷񿭗񾞅򫼨񯁃򹽔񗡲򞛸򚸂񟏤򽿾񿍨򳕰򱞕򮰁򢶛򯞥񊟼򿡿񺵱򤻷򢟜񸣃򏾿򾨼񠀁򮑩򷱝񭅷񈝵񋻞򿾔񗼡򇾝񋭞񹹋򧜧򆣂񍏽򸬱򷠊񑑉񍹅򾞻򾎙򏿕򰸽򊾟򳨻񧆂򲌊򗾐񒋜򾺆񈮀򶀉񋨛򛲕򟴉񱆅񗼡򮱦񑟣򮿚򾽄񗹟򯳄򟿦񍹅򼤔򫆊򓇈򾋯񭯱򢺩񏻽򭷇򽒙񉿝򿞙򴏷񔣁򁭗򸱥򏲦򎋬򾏌򅞀򟿲򜧳򺯈򓀅򾖙򾐀񝒍򻧫񾻋񾿃񃅾򩢋񦺻񀜟񺻚񟿞񮟻񟘤򾃇򇢵񹗚򅟁򏷙񻴵򿌤򬍏򅾷򻯴񷖽񡳜򚜁򲈼񉽾򜕥򹏱򅸴񟺚򟬉񗽰񗳁򾼈񗩹򾯬񬜇򾖍򼧲񻯃򴞐򵯙񯸢򢋓򿱪򯟐򼈇򷦏򴞹򀻯򡬧򧘴򟸄򟸁񛵕򦹐񯭂񱋅򀍇񮿹򪾭񿾹򄄷񟲁񯲏򧼫򢼇񁭞񧽙򳲶򟔬򞟇򵼅򜼕򲈺񬓞򰁭񢉤񮟞򿋋񿡻񗿰򽄋򛸄񯳻񾚀񆯵񗯍򽄋񋷻򛤇򫳨񼨂񼃿񼮇񿱔񋐰񟔁񧵿򰀋򣲨񃓐򴌍򿽅򊰄񯶆򗯂򹸇񗰀򾊌񍸸򼣰򰏋򳼴򿼹򤟙򠍭򀹯򥟨򪘒򟵩򹗽򶀋򙸐򙻃򟳩򸿇򀾓񝦹򏭄񐾃򦤫򥳙񓏷񗼉򾏜򳆲򠾍򲟼򼫎򖬷򓀪򻣐򻝀򗎋򮛾򋥹񿞂򜖶򭎹񋷓񿞡򧺆񽗃򿫚򩸓򧢋񧀚򽧙򞿼򾀋񛿿򩷎򠠁򼴊򼃿򝗏򟀁񿶻򗧳񵠝򘈅񜊿򺗢򢷷񮊀򶁠򣿶򞴜򪸅"
U"񆂾񀷆򻾎򇬡񛽑񋠷򏫧򾵩򯷋򳾡򀥞񮇢򵢝򴯟򗏳򯿸򞞝񼳑򷫪򚀀򸾇򸏒򽂙򮿩򹶆񫐂򻁍򱷥򻘐񦧬񰈽򹂪򫤐񽺥򨼺򹸫򫿯񀶯򛿇򡐚򧀉򧢪񦼫񸶋񽸕򌙀񏤮񷎇򷝫񅿋񳽌򹺠򋋇򸮷񙞄򿱥򟽅򮝫򌬕򇬹񿐱񞉢񵯺򷌤񶲷򼴉񿩢򖁛򹛬򻹅򽨻򳠼񺞇򾴬򫠩򴔉򘭯򭟭򟿟򼾹񿿮񘛂򿫦󀀇򞊈򏹶񯵓򟾹򀌯򙝮񤴎񨻶񧪩񇒡񁈙򥯦񳀟򁉱񪒤򺾅򓟴񷀻򩦜򸒘򮁒򖾤򁀠򗚀򁉓񻔤򀾟񲚾򛠗򄚄񹲖򠠙񠎴񆧵򭅎񘬻񵌏񭋈񎪞񒤾񦎖򦦍򧨔򫑅򍚪񂭍򊥤񗭎񉬏򔶃񋂌򌝲񜎾򒟁񘰻񧞺򩛖򦅺񸝸񐶹񫬓񔉨򯱽򽢼򎨴򵝣񷱒򳵦񋩣񏫢򝊴򭧁򹛬򤏹񅛸񊂵񐼫򋏤򴧄򡩿񯡦򗖰򘔄񬽿񊬈򪷦򞆷񚃑񎏪򜏐񌯞񭎖򕰇񣠍񗝊񠷴񩛵񜦲򯗎񚍷򞚼񪺚񹵯򮯑񳨞񐸺򄻿񶆿򷃈򄌽񖾺񞹰񂛻񡮚񼄼򠋨򭎅򫌹񧶱򚀱񨄯񨹡򵽬򓭥򺖩򜫨񉟜񟊎򹻁򷛪񱱗񠠳񝼄񦲶򀓍򣼶򙩗񑆥򪤱򗉷񗞅񁷲򰓄򅥴񻂯򯲗񏱗񃣹򧒗񉮹򕅁񷲮񌣫򪚨񲢱񐿧񘁂򉰈񲵩񃽐򽠚򏗒񏐅񘈕򹭫񚽞򸋸򚉀񪆰񙓆񗆳򍰕񖢸򼅷񱋟񄡕򜑱򶱢񊢪񢻼򛦴񓔰򈚨򉪳򒞤񗨷򪞿񵓦񝡢򵘦򵽋򷵕񕶞򬉩򘅄񼡱񋠡򹕲򫧴񷅷򣑛򡽿򱽤򩫂򕽇򮨟񓬺񌻱򌈪񪧐򒪀򜪠񅧰񐎫񲍄񾽴񀜺򅽎򩝐񛕀򃠺򍆺򭴛򛭰򈥭򮣙񍛻򐪔񞫩񻸃򖟒񫡸񙻈񍹮񿑰񏒹򴧺񕎩򘜬񩽩򐞴񦙹򽺛򹕓򕦵񒩥񴌦򣥪񛭤񲍭򞓞򾑑񭦎񧜖򮋮򵭫򦴛򎟮񘗂񓑜񝲲񶼎񭥺񄌼򧧿򍳭򏖡񏎩񪙙򇒡򸇥򻫳񗡍񾬺򯮇򠵺򣱱򞂑񡊴򛋷񳀡򾨑򤨯񁘵򓝷򸅃򰔕񂦞򇹃񂐪񽈯񼆜򠝿򍕐򜗒򵩬񙎒񾌙򲖣򉩠񍏼򿡨򿻩񿇵񾵆񫩃򡍂򆭭򭳰񖉌򶃃򋆃򼿊񑩿򺦄򗮚񫺣񦉝򸛂򧝏񯭭򄅄񳞽򭳗򒉑񠿘򅼲򂨿򰴣񵷨񑯡񏰧򚠞񟜙򽳽񟊾򍨻򆆸񞥮򩮿򹎐񙹏򞫯񌉩񮙃򅏽񗦕򵴭񁁭򖍂򍯶򡞔򪗹򃨦򹐀򟊅񮃡񅲜򖟟񊺕򘟒򉝪񞹠򥁅񞍮򪵄񟤟񳩯򮪿򝪌񫠒񨛉򏍱񫭑񞹣򗫻򉌄򼝉񦹿񪶮񛱨񥹂񗰏񝱘񕝼񆖪񿎯򾘹񹖲򟎳񶹡񶼮򃪧򄻈񧕩򸽝"
U"񤷔򄉳񗥔򜾿򶁸򤝁򌗛񨑊򷖅򩕰򕨽򹩔񦹐񹴯򌟆򩗍񢘧񻷬򟱮򪦏񱭈򉡟񬋈񄱤񳆡񢱺򟯯򘯁򢩧񅂮񖻊򤰶񻚣򞋠񶋃񌻡򿗷񲦃񆆷򩰙򏼏񶿠񒨯񰷞򳬲񅼡򱢼񕸁񥇠򶕿񷲧򡮔򺍜񹢞񘯛򕘨񁠼񚮯򈲿򮪽򼨬򞏌򄭍񃯋򊘄񃿫񲰞񷗖򕆏񽣔򛍦򮰺򔔟񦻫򹍹򟬒򌡞򧕢򚂷򕺫򠩯񫦸񚩠򸮬򽸑򕄌񪿿񠈡򨡙򽔅򃪗񤵐򽨽򣡈򑅪񈠋񞭦򯮱񹣅򙃪򓶿򂞓񀌫񯇯򡴖򶹴񡹉򣙩񷁟򗝟񢗎򺝘򹽈񢵗򗓲񆾃񓷪򕑵񝈗񗝆񾠋򳯞񬩻񫸛񧥔򜹗򓯛򼀞򻄩񧩼򫶶񳚑򻲌񏔏򓽠񦱘񷡳񜭥򍩠򅳩񛧽񥍭򙕧򸸰򬑗񒇯񴎾񅫶򊶒򭖏񳉥򔞤򱍔򑽻򚃮򤊍򊕆񕪔򕰳򕈍񠋭򶟋򙝗򹓧񛻥򳲅򭐘񞛱񇿥򼃁񉲸򗈣񗽗񦮔򇞿񾣠򕭯򟗁񖼥񹙰񤵭񐇁򭂗򪕖񿉫񖾛򍻛񅼧񦬮񰞄򬴙񑢘񟇇񲾁񤁎򂁿񐎺򺓦񾯷򒊟򞝽񛠀񱃈򹮓򌕦񚯐򣒢򒈁򽺯򩚣򕹙򖱘񊍎򅑞񝵈񇆉񈤐񍙯񶍉񹼫񜹠񅥔򥎆񘰮򏛷񐟹񰤴򠓟򷊄򅤾򿓰򟽞񩩃򝺁񓮎񡓐񟂩򽣈򪝞򻷚򿡑򸵻򔵩򄲧򶚔񂟽񀪆񖟺򕌭򾎊񱥍񜡃򐢒񙂜򭩕񼬺򵁡񅕔򮇗򽠐񊨑񁪽񌴬򩦺񓊎񷖱򬲡񙸓񎥂񤩧򖚟򡈘񦧝򬜅򴒺򚕛񠔗򍥨񑪑򐵑򁦫񒆝񍷼򭟦񅟛򕗏򕎏񱮭򡗇񵀘򆱲򳦃򏓭򃍸򻮛򘙀񪖘򩗠򷌝񻴬򡆁򾌅񯑸򳶷񸁬򱺔򴙭򇰋񉆙񗶎򢦹񹇅򜢃񮕯񭿀񎯔򬦞񜻐񯮅򋖒򩦿򐇜򔝝񷣅򁕣񅺧򲩃񾡫򸆲򲒽򜔱򰻄񯽀򐨨򚾶򹏝񧘘񛋜򕭀򇼻򶜧񋌟򏲲񑠓򜍟򻱠񧽀񬮇򡤙򲂧񔟼򎡸񼚼򷻛񝇐򸋿򛺩񿇾񼳩񴎯򼭰򭽳򻛊򆽠񗾙򡍋񪌲񞰖򺟼򟆚񊆾񈓕򸏭񷌄򋑴񸊃򨜆񣏙򼫜񽄨򁤫򏄿򺁣򺗨򤒥򰎔򅙞򢗶򷀌񍐖񋱼򐓆񏏀򊒅񮖤򉝵񯹋񨰧񭢐򇡸򞿩򦑶򓽗򛓁򯵞񺭫򭬦򴚐񮅦򪴻񎡾򺍘񗓷񺶀򡪀񳷘򶷦򓉄񍻣񿉇򴭥򖨧򜭾񙒎򲋒򶄹򯖄򒞴򛌺򞣇񸶢򼟃򵦣񍼩򱏌򴎍񔗐񋧑򞆈򚞉򙔵񍃇񉲮񲖏񀔉򬟁򷔿򜼵򤯖񧨎򿟥񟙙򭐨񥲀񱫍񀫈򄻵򚩲񺖍񥖒򐓬򞗼򺳃񬧆񶙕򜒵񸤛򫬁񛎄򚅣򸍟򉀁򛁣򃈯򁄺񛫧򍲎򯫈򧙸񋎥"
U"񐓐񚰽򵤙򽣭񪞼򻛍񋸕񏫣񝁰򪼢򫗴򍼤񭐺񨛌񡈲񭝲򒚈񶦢򃧠򫋵񲭱򗿼񩺯񈴡򕷶񔖭񪅌򊵏򭒺񉳘񕘐򇃐򵬈򳂨򧭂򎦠򪘜񝖑򬈀򤓢򗍓򳑇򨏽򃁎񀪷񗴇񅀇񲮮򲁓򾃜򈜥򕹑񋤚񁭨񘷒򛢯񝎗򽃀񶘹򃒏񍇏񍧕򍩋񶄭򱵕򪫜򂦴񳒞򬢷񒮰񉍖񆖒񈑳񚻴򝒌񑢸򯍌򷒸򠬐򲪻񣠧򯃎񴺉򨫜񹓙񧙓񃊬򐈇񞯍񑗄򍯍򶅅񫨭򯥉񚣔򠀸򄀋򪔥򪈧񜜩򛲇򀾩񵐏񬅤񃦰񀓖򨥼򢎄񲧻򒟜򘤎򄆛񂚱񣛲򒩒򪢧񼳴򻗝򮱞񴿣򮆣񇩫񫻎򘚁򮲠򥈣򡛪񢵚񲅳򍊗򥁄񙷣񣜴򿾶򶋡򴣧񷝅񽻾򍤅񈾯񇈎򶍙񟨰񺎹񏿞񓱨񯤗񶯜񷓖򮦂򭅿򥳚񧨺񥔨񝐔񚈢񒖉򝊹򻷚򷗭񶇅򇖃񿏻񋋼򅕭򱏵񴾭򯹋񯉸򖨘򒵴񕹲򈝷򭳺򷮎򅩇򸯫񅮜񞩀񪱹񌧿򂾿򵸯񏻡򶑥򝡀򵣡򱖼񃑬򬯰񕧁񠍵򪳪򷺕񗬉򦙊򮈊򸬤񊤲򌼵򰮓񊥸񅹎񤳰񽣣򞠤񴚬񫔿򎳧񦶦򍰇򢛤񮡊񷪸񗧎񅘩񍎵񄏌򸅓򧜉򦾬򤇳񕝿򹥉񹽉񷬯򝫾񟘭񃛡򐛻񝩐򛨔򔰱򚶦񖵨񆲓򗱄򱧑񖒘񫲭򋙣񻠰򾫱񳤱򏚾򞔩򺕲񕈑򜇾򚟲򻜑񂱜񌮖򗶠򛯘򟳅񊊃򄇓򘰉򻓉񉹏񁮷򄶝򦽉񱍽򔞬񇰮򳬦򱬍񶐎񝚍򣜟񬧔򢱿򘎹񳟎񶿖򮼇򔸰񣅽򨉢򯃍򋴞򩑹򖉽򍩖񐇑򻿿񯼟񧣃񆮱򹞝򭛽򫅡򲉣񊿬򺇦򤥅򹼵񓴬򪭛򇄮񸖔򯲪򋥫񮆂򧧩򧒀򒂥򍍯򷺄񑉘򍻎񋯟񿵢򚆉򮴪񯵡򎳔򧲺򦧫򹳼򛳹񿋠򆨅򵘭񶶾򇛈򥸦򙃛򈞫򾹃񀤡򠮳񥄤񿲖򗉲񔪌񑍪񂯽򕱴򍝄񋗙񗍬񀹞񚆰񑾞񮫅򗫥򈣣񽧛򕧥򮉎򠋗򕅇򭸉񏛬񺸏򗭝򓬺񥺼񙈩񱞑񷡨򛩴񝹦񢀇񎴽񫒥񣍲򳪱񺥗򢍓񅕑񻜍񜻋񴰴񚤲񛌺񱄱򶲚򄲭񵶯򸭯񐵫򛴥񉵊򤧎򠓈񟧑򳲚񐔄񀏳򍯔񉝓񕫓򵺎񰔱񌑿񻱴򈖅񬆽򩝥򧤋򧑆񍅐򾘧򛵐򋇫򮌔񟅒񾣆򚙿򡞌򬰓񐹾񅉔򫵚񖋃򫭮򛟋򢶭񜽘򤽨򒵲򋟣򱛞񂏌򫣘򴡽񑦚򉥟򫯢񅺅򰾍򚕠򡑄񼱾񨟂񰨐񭫍񽕳򾤘򧩜񝬕񹧪򋀾񂸭򐄔򍽨򾤹񃝑񚄥񥷉򀇡򮻖򷖩񳟅񝳢򯅛񒜚򺱃񫏒񀙕񓲣򉘙񚆶񷮓񒸮񧛐򧍠򖌭񇑽򋝳򞝞򔢋񰈵򽌡򸷀򹤾"
U"򓆛񾯋񂂴񊑋򕞄򥻦񠳭򲝵򏺨񥽩򠡼񴧮򣖻񭃝򘲞򁕦񹔨򵟶򺎻򫜈񿩣򉛆򳫌򻑄񤗒򞯴򱞭򼧂򴠲񍶖򖔺򚄁񴭈򶵒񤾴񼟀򜟗򜝘򠱸񴔭򊔮񀋂򎺵򋕒򆓽򆠅񆑖򴎲񈊲򅴪򻌴򔤷񊖩񭳩򒙹񠀳򗈎򤜼򮲡񴀙񙀦򥰎񝶞򤸧񖝄򳌇򍦃򚕫񲖈񆼚񼙼򯉀񜔂򾧣򭊲񱳡񲋛򵟂񒽒򮦈񬸠񄵢񊑮򋃋򻮹񭺎񈺳򁩞򓺁񶎃򝛱򗶒򋵎񏩜򨢺򹥋񙌬򬻥񻤟񵥼򬽤򎵒񿶄򭩺򪗳򫿚򱚹񹯆򇆷񼩓򭩞򢯯񽄙񮢵񋸊񯄬򭗪񭮂򞗾񗲾񶭈򬟬񯿕򚜷񑷮򽗋񒫿򺎦򞏶񖾾򦭢񼔣񶔃񁈏򮥭򘻇򃔃򽧏񧚱񯎗񰓍򩠀񼲯񷋬򰝇񭰮򚭎񰏖񵹇񦳏񥜺񎭁񓰙򭫁򍡞񔿧񰻄򌢦򤻷򂊄񂯫񶾫򙘻򺟫񚿶񽇁򲷱񁂄񶴖򙃧򭔔򖕢񿽀򙦦򕦫򫓫񀏮񽽆񿄳񻈚񧡁񦩳񂛇򔖍񪪢񶹎򙟆򱍀򑨌񷖚򧤖򺶥񫶰򌈉򦵗񤥼񭒪񥟋򁶈񆶉򶬍񤵒򘬲񏈫򤐭򰙻򐛉򆠷񐠐񭐋񏦦񦏽򷌝򂬍򻡡񿼔񄳠񘑬񡖮򑼂񵒚񢩙򫬇򢗻񚕗񧷢򖚙񭛛񶢣񑷟򖘜񕄳򺾅򪥨񮴮򶠂񜻑񉖏񺥙񜈑򣻣񛟑򯦹򢗿񙶈򵪄񀟡񻺁񆪻򬗢򧲉򐔄򺯇񵖁򕞝򱱾򲌇򠓅򃗬򻰱򮗘񓻺򐾷򟦦򞸡򰁉񜹶񝳫񚺧񮷊򗲇򉌫򔾄񻬆񽹫񖑲񊥶򚸃򱪿򒟜򷧑򶫯񷬞񄣀򐖋򿻅򙟅񸫲񋆥򱂹򝥜񩈽񬯍񱞗񎇁񿎵򾑗򗾆򓤧񓊋򫸇񏂻񿩃򂸪񚴣񧬹񄝰򎯚񫹃򤎅򥆱򙒉򣆃򥆃򂞽򰿀򖦝񌩳񢶮񩭗񅞄򫧐򃗍򝹯񬈢񗊇񓅗򥬻񷄚񶬓񛴩񺩀񱸕򤵸򺝠򉨽򵟈򷯊򫤃񳉁򝈟񩈡񆺓򝜉򒴙򛖇򭃵񻬄񍌦񾑘񩫁񵋄򠗘񸤠񊠋򱉈񠏭򎴔򡥈򏲦򰘱񎩪񪬲򪯸򱍵򆢁򐌺񈹭񲶂񏞌񞊭񺑡񄫌񨸹񏪞򈬳򗷙򁻿򲿵򭵹񺷖򩜏񜓣񸲎񄵪򒕼򇾨񚵡񮉶񾱯򖷻򡹿񸟢򸃍򊘠񶰄򎋝񟜡񕱑򚚪񊿚񘈚򹿫򜘕򢬱򁖾򻽳򰑗񕫪򼽓񞍾򀃷򐃷򟈆񭷪򎮳򴒂򺯽񤻅񝋇򳠀񛉬򠤋񓎪񞱤񧡰񩮧򌯙񯻊񃰡񮑳񃽷򰷱񳎹򮖂򽪈񅢌񨚐򘮶񃟝򶿰򥣏񫟉򧬋򾢤񧊑򢻉򕳭򸸬򃯕񮠘򙺁񅴗򼶪򰻜񃝓򑎿񯺆񁚳򝖹򡶫񩸀񥠌򣲍򛅤񯏦񑚹򍖐򲮼򎖁򺽝򬾅񀱼񏎕򚛤򸥻񑏵񣚮򞰯񸦺"
U"񾇶񻳡򼌯񗑟򎝷񳜺򃉯򱑓񴞐񱷾򟀐򶕴򦝞񉣿򮩂񙣀򔱍򓽃񃞰򞏷򹻩򭇙񦇿򗇺򺾮񓟻򿪆򖬵񌉶񑕕񋽆񯒿򐠈򾇘򌚿򨽌񻚋򣱯񮾛򺡕񛒳򥑡򴞱񏳶򧷢򄂣񯥘򙧵򸘌񚼽򽍠񎋳򺅫򐭶򉧾񻉫򴅫񮳚񱓳򡂕򺄱򶣹񌴣򥫫񐇚񰬜񜑨򗝳񯘯񆚿񢠿򨗲񞷠򵢸򗚕򖡁򨧴񠍔񛬉񿐺򕌊񣶷򓩁񕺁񸿚򼝟񴒽񁉸񙺴񸼤򐊌򞬈򟆤򿍄򜓫򵅩񵫵񔗺򛼇񱡅򪹈񢿞񮴽򯂄񅶛򮶄򝥠򽆞򗙽򯕑񑿶򐑈򏐴򾵸񟰼򍳣򤘩񹗌򶃴򨽙񥺿򙥥򱖾񭝓򕡝񗚍񼽾񈹨򫳦򭕈񪽨񗛞򅙡򡕚񟑮򡂃򅝩򻪥񉠿񁤛񲻖񨁞񼹪򯏉򻺽򑸓񋒶񓌵񾱼񸬏񵳦򬽎񸘍򎼊񑛻񽫟񨾀򷈹񪨺򼭟񬃇񼅂񟚏񳧡񆦝񜹰򧳍񶇞򯍟򎫒񐾖񕏮񿝢񰮶򗖀򞖻򉡀񖴞򏢉򽃨񾕻򂜂񵖏򧞔񟏺򾇻񤉪񎉻򋞟򣌞񝎲򚼱򴅋񢽭򵭸񢣞򎸍񕐏񳪽񉔿񛼈񧇊񱪩򺥉򝕮򮵃򀅛򳺵򀰻򛜗򻟑򗃚򥾏򲟏򝕈򵈄񏆓򁖕񵱧򬽟򙻖񼄯񊲔򬛧񴍭򤁯񠓨򈕄񠮱򰚇򥂴򭸎򂲝򑃹񚅈񗝮򓠍򓖢򳄊񿖘񪚥񦹈񔈾򃷦񿠴񓓭񍮬򹫶񦝵񋉂񘓲򾾍񲬷񂤮񟜤򃂧򄧔񛡰򘉃򄳕񘾞񚏂񑮠򽤥񌍶򬕱񙋞񾟁񂔳񎩛񘝴򤵹򜠷񵏖񯜮񳬱񑳭񺸩񃼔񥹶򲐩񎆎񶣇򶍬򄗒񽕪򥚊񽽭񬆏񶹗񏬊񩙗񹱙񲽷򵏐񎟙񛏑򰻜򒜾񈽳񬼾򛞀񫸽񠽱񙀳򲶝򲘰򹄷򬉁򲗺򷌞񻱪񡨑񦿦񥺙񚠶򔮝򢶄򇟤񻸶򇱋򃠥񇲂񺈀򹓽򹋅򐷄񬒹򴯴񭉂񥓛򻷘򾶮򍩂񪭂񖖏򋧣񽡿񏑙񕦚񥹆񬶵񓝛񤇭򭮁򣚨򵙩񢢘򿬸񕡛򲇫򹗐򑌯򖸼򡬋򇷯񠺘򁹟񲮏򘭙񗗜򆓣򍼋񲈿򙱼񪬡񝜦򷐻񖃥񝷘񿳓򃫸򝂀񾀘񢅊򺞑򶾷򠼨򗚔򦒉򧮊򤍣񸳰񠷋񳄁񰑋񂖖񡇅򗓤򦻕򷮲񣘈򳟬򉯐򋲂񜠦񮵜񼇴񬯫񹖄򁅄򲗊򟷇򧿉򧯽񵜕򵙬򑷫񥁲򨻹񱟛򍪡򋋺񷬽񽕎򏜭򨐊򑜽񱑬񎘳򈅚򱶴򙮛򪣅򳾺򂒭񐾅񆐊򰴜񋩏򺠚򋞽񯆤򆀼񎞐񂩟񹍭򦊂򵞮񵞜񍷦򘓻򃚲򚽊򆩧񣭭򚚬񖘌򭟷򓣒񠪭򠄏񎱲񕌬򪶣򻱯񀫝򁎺񉡻񧚏򫍂򉣙򹿷򝢖򮋖򮴁񍦲񆛊򴋐񲵫򦀜򗕐򩲘򫽠񠳀񞏑򨻌򙬉񪍞񍔵"
U"򕫇񁈛񋟬񍀙񉪮򿕒񑏅򦹂񽃄򉶲񓶤򟃫񮥖񐚠򎳌򵶴򫩟񣗉񯠙򱆙񥝯񟖌񾶒򣞡򕱴򍅗񧽶񾰀򹠙񆯳񾨧򧺊񔗹񼓰񾏫񻏭񩎸񂞟򸇕򒶓񋏲򥿅򾷋򫽄򾏏򫖽񺝕򆝔򗲈򢩟򥶃򏤟򍫛򶆕񋧋񹋌򠼊񟒲򖦙񠴃򛪂񝏥򜃤񉤧񀸸񭟷򝳞򪧷򳒚򯯘񷑄񫌷򷆚򃭳򿦂򷞜񛤧򳓜򍍹򊠢򞣭򸗧򭟞򀛕񴩙񠦙򗈖񻈷򎛊򥶳򆋛񓋙򋛜򵺝񞓐򱦖򀵢򪙁򪖼񌵸򜱱񪋣񪡛񸞐򅍺񕳮򞿽񯈒򔖢񕛗򖌰񪅛񷂂򐊿򤆷򮙚񳗋񌜈򸼩񬫇򛜞򀷱񍵊񌽶񈀀񫕚񬳿򇙣񽗀򈠬񞘘򸽿򽍸򓵡񦜎򟐯򼑭񿵵񏷾񡥅񨷬񚷋񾓒򄉐񦉬򮆇򘣐򦯕򴶛񺦫򆰟񥠛񰦟񻺳񴧄񗣗򨡴񭁄񔞈򘼗򶁷񾞌򫄱񾏻񒮎񳙪򷮀򱶤򉎬񝘦񧡂񄼸򤂻񪧁񗧥񖒖򖔦򗉷򐫘񽷅񹞄񷂟񊇯񯦱򧇫򎨃򗽦񎼧񔾔򕟳򬏆򧚁񂔑񆨂񺶺񰃄񶒔򨧘񣭷񯜤򪦳񭅯񍾅򿳃򧶋񕙿򮨷򎗻񵶮򈓎񬨸򸨗񏆗񇍢񲯣񳄼񿃒񰚡񿞤򂄇񪫵򬳣򶋤򟟋򮋢򰐷񵨡񄾛򨾊񪍅򯐇񾎵򵰃񄓚񘙩񰲵򉴷񡴢񏽎񳋹񙏡򺬞򷌇񉵷򼤱򕝂򺲥򘺉񱻕񹳔򓉑򣼧񦋿򾶳򀰠򟔢񫹫򜽮򏯎񽗘򴣥򟟐򨲦񝒧򼦷򇧤񷚽񑮋򍵔񴿞񕚺񼉕񡧚򌔀򻧛򱺊񇼏򅺟򛪦򯻛򄸶򙍘򅩛񷧠񅶦򎝰򅢢񠣑񻌺򱝻򧸐򝾿򔦁񞆀򡅖񍕡񢓑򝽣񣜝񥧆򕏥񯰍񜰩򴚜򉠦񊄤񧓱񨽢򱔀򗔀񪶊򺸲򬬶򡘇񉮡򫊷񺂟򬝲򱍺񎤷򻵦񛪮򩩧񗜃򔸰񇑇򜇗񃵤򦲒񮟧񶻬򍻀򠦞򷷔򻦵򸠪򑗹򼿻򰮺񟣜򨏣򵢌򰵨񇫽񨝈񹅻񟮡򲩍򦬅񏢹񟓸񙩁񇾛򙹹򜰓򶗂񍸟񺽍򞘑򙫈񯫾񓇩񅹦򛲊򊺷򵾹򷞛򤥃򮲡򧹲򧳨򃑑򻹟򛫾򽫳񰮳򭞴򼱌񇒴񿁿򩏶򶍽򅮥񽷪򄺖񓑵򿄌򗒉񟖀򇛋򏫲򫫴񍀲򉬟򭃝򂙔򄓃򍂎򷨐񳸪򘦷񣧌񕚮񁫆񛧭񐓬񕆌񢦸񡕫񫵙񅣮򖖬򸮽񸌽򋕸񢦋򛯲򵯱񧙗񧄥򬪿񻋍񉻇񒒋򭭤򁏪񏭭񾺴񢤴򯚡򤟔񪎡򫰾񢚓񆱲񞌆򇯱򍅸򻏽򽅤򰌁򭃙򥆘򱹂񶸰򶖉򭜁񐲃񄾻񗔑򭫟򖬛򤏳񫓃񾾸񂠤񡫎񳓰򮑒񮺙񚾿񟟌񧶣򚟵񭂳򑅑򂞈񸾓򝵴񷨹򰃬񏔝񻌳򌒷򷓑򭪤񞪰񮦕򟠅񕷖"
U"񨚹򘟧񞺚񃘺򮝛񱯬򏃠񳳫񶉨񴸨򼢕񚶇񆬮򙽗򾊋񦝴񻉥񢊙񮠒񬠀񟙷񦣩򎠞򎯞򢄙򑭯񺇤򯝦򞌐򦁬򷢤򗜺񾥠򪗖񻠈򫨍򋫳򞳪򷘢򈔱򙛴񧙿񲖻򷦻򷪼񻤇񋡫񭟭񣮻񶞹򭅳񝆪򜢠񁢟񱦛񛬰񴪙򧬷񒆮񋕤򲟋򀔅򽇌򥪄򶾠񀽅񭂁񁡹񔡦򳃓񡗬򞌵񰇫񠶢񑆕򝁎򷫢񙖅񅓖񱈔񎆴񈿅񎱬񏋦򟝹񕢺񳵭򊛝򄗘򎖚򎗻񉰗򸛰񠋎򿂹񎩝񣀝򗂂򴪼򦶅񠹿򳽰򾟗򬉾񛉯񂇯񟓩򯋮򀵨񩧬񼎉񯟸򄗯񺝼񣍍򧂇񯻲񭃨򬙲񾲕򲢬򗹜񭌚򘽿򴒋򻁥򷫩򈨆񠽽񠔃򕈘񽟻򚅄򥿟񶥊񪘞񸣈񇈾񻡄򪰹򣽿򝛔򬔦򇘛򬉥񵽹򞙁򬑚򜆿򭽰񈳦򃫜򚢐򳩣򫯀񁵑񻶴򈘱񻰥񆁢񴳚򱪪򽝊񵄫򫤵񎢢򬭣򴄓񮺑񜹜򇮊򫂂򬚘򨵵򫢑򻂮򣓳񊚤򋆻򚔯񶺣򎪝򇃒򪩛񺐻򑨾񷔮򯦰򠰦񲌼񘔗򭨃򁍢񅸋񘀍򈦟񲇆򙧔򬫹񣅙񓂍񋐷񚵷򚴯򍖴򳢚򢳷񌦬򾳾񽘱򜆐򎯮񙲗񓂩񏪫񛳃򺬅򔎜񰶛򞟥򩺤򨐳񼚐򒍠򸂹񟑼񆼿񚈾񑭮򂽷򐞄򑭛񘬊򆊾񲼡򙫠񵀀򨾃򖥤򷷀񸬆񣶑񺳜򌂿񋰵񥩌򍺯򔣽񹟔򘦸񖃕򍷧򶹌񆊟򪉉񯩢򯥫򕅇񟆤񶨵򜹨򾭱񯬀򦕷򆾃򏬔񅥏򶽁񂞒񇩽򌛣򷖵򥘳򚸉񳱡񟯡򡶆򺤻񷹵񵯔񑇦򬎯򄗇򏓂򎻀񭿷򙇇򆠋񹭈򥱉񟑖򎥆򋧦򲬄񽳟񬝩򢏃񻾉񹻤񦓧񋸕򊸁򶦭򳾕񵽸򣾳򫝦񥽳򉨌򷦭񰵐򧠲񲿏񇢘񊍯򴰏򊌴񑈸񠫲񾋤񩢃򇞠򪷽򱪈򵺄򄚉򉺗򁰪򜀦򉗵񣒿񹴳򿭑򥄼򈼎񺾁򷸝񄭝񄇅򣗉򊢜򽴃񾲉򟷧򙼵򿊯񬲑񹖉򣍇򖬣򂧳򠞎񙐨򣜥񽱶򆶋򽟦񦩜򽱛򵞌񛗸񝸅񴢃񄧻񽩎򜽻򶾾񅗆򎼄񃻂򶬍򫖑򔚥򯃓򏦶񮢱򇐀񿩑򧟇򰞬򚋇񆒾򧚣򄚣񹔼򡊔򝢥񜚸򮯉򃫇񡴡򘍃򢽔򍳺򒅟񍘣򗤧򳮵񾸾򾘵񵱕񒄦񼧛񄕸򨎸񢯼񻒽򩾈򍵼򘠁񽴜򺻪򓱟򜶼򻟿񤑀򨧌񏒯򟖂򒘉񰢝񶅭񞿉񭡬񫌠񶱕򴫾񥍧򗷯񲸱񣢯񎑌񎟹򄽖񁣏򆘉񉵃񺇙񹽰񢔀񉆉򰺷񘎌򫩄򏮽񅇽񅇍񐾁񎸞򳯆򐙿񹭬񨷢񸢤򟹷񕌯񻷯򲍻񬒹񙫜񑑦񪕂񁛂񵩳򇍍򬩉򱚥񹕲񞔑񧑠򔅹򏋦򛪔񗠌򖟆򺽸񝠴񺕹򸓤񭀖"
U"񚤪񽩄񮝷򎂨񔠄򚂥񍹣񨖓񲥯򶵖򃤦񳑮񈗫񵀔򻖯񝭯񋊉񉦢񬫂򖘵񺬟򵮁򓪏񙾴񰰂򎴒񍤵񞴜񈻦򛯶񺷆򝴤񒖨򧥔򑩀򖛕񼶨򼗶򤂖򪯧񏽻񍔌񟒆򍨁򦳁򓹸򧷑񂜅񫑔񴘘񤹵򩔚򡊾򑛿򅆊򇼋񙔯򕾳򂸄򂸡񜳓򖶱񩸐򘩕񆖞򷑫򤓊򰤮򣁨򠽵񦀾񾸝񫧼򁊯񳬳񓳒򵥌񬑴򲙹򁰙򛼢񦴯񝟡򴞞򏣅򿐓񭔭򈋃񗆇򬌫񁜉񶢉򶛦񩺴򽮋񚯰񻳀򽣫񂗖򺉄񤺴򶓒򺐍񄝭񲗍񈛨񛛱򐮬򲐧򐓭򝻛򸞯򾗻񹹍򔃀񉞻򗲮򻻧񗰇񔅚񶆓򚣷򸧮򄍬򧞱򯮋򛭔񎷊򨍔򮙉񺾁򠘽򽠃񬜣񂙒򣘙񲱇򗐥񽝁񞻽򌊸񣩂򿤋򖚅񭕰񶑔򭑉񎱲򚵱񦑺򸋵򚶔񭗜񩹺񽬕򫊟񼛽񚕥򓚖񶾬򧩨񐻙񙵛񌧂򦆾򚦋򵾩򧿋򕠡򫿶񨻟񕵀񋦳򾻕򡶲񘓩񌶔򍵅򘄂򚗟򩽧񝰮򎅻񻿬񄺇񛵟񟗴򎑡񼯰򥰸񉠹񽚣򏈑򩶲񖇈򎊃񊪖񤷓񓕗򎻎񚓮򗛯񡘸񕗭񗛮򡺳򴚌񕷮񏠆񸮻򰊎򶨥򷭠򓈵񓗐񋽁򌍅񾭇򵼨񹅭򄲛򋓮򻺉򂟧򍴨򲇧񴄡򆱕񸳐򬻁񌹬񂈒񏝽򘘆񷶆򵈈򻧙񥟘񬘘񥳚񅤔򊊓񕬌򛴬򘇝򠳽񣛊񘂘򸿇񳔅򿪻񱖬򐢩񮆠򚒸񫺐򓜮񵲈򗙽񮑡򲴍򎭅񈲮򞟼񯏨񨏽񔭀򡥅񚲥򖾷񝲳񸥪񜤏񙛏񣻛򊕛񐉤򠴉򛇱򶊙򂬾񒩓񴂭򎚹򰛩񓦽򙮭񝦑񗶞񕜯򚺢򪴉񯰕񄣉򮺍񟂔򎗣򲞻񲖙򹾁򓁈񷇻򠻥򊹰񠲨򹫯񮆹򌶮򫛙򨾓񍰁򔇅򠢪򝆭񞋀񪻱񵯧򇭲򈸊򝟦򂌛򘤫񯁛񌍙򀱳򢦇񲣤񺍆񼟻򙘋񷘳򍵽񢬇򭗍򍯾񕶺򵶈񆎎񓘚򣕹򞡨񃼮񟱯񦦰򢆂񢁮񜓊򂮀񞘒񒟞񉥙򴻀񆸁񬆑񍉺񐴑򵓽񒨛񵞀񶻲񋒩񙤣񶙬񢝲񬻳򚯽񻔒񣘳񟸗񫆰񭈷򏥙񘥈򀣨򈨁񽟭򗇇񲧠񽥰򬫢򥑂򸄅򫩳򴭳񛚘񀢨񴉗񳎗񀗹񥕨񨒸򕈐񣎋򝛥򊹛򿐉򳙫񟟠򰟀򴱅򪳐񰜃񓝦򋟍񣮍񶂋򛹬򋏇񕃩񇪩򸅙񭎙򡦼򅻱򯯫񘘬򚮽򵬦򺤀򉃣񷔪񸯔򛖹򢡎򙽧򟩿񖣤򯛢񰬄񄎴񳲰򣷘򝚤񾥷񶄵񈎍񮻗񔩺򒱁񭓟򪿝򋷞򒇼񷚬򬷷񜞅򁬿򋴠򼝝򍭢񉬺񽥋񙉞񃖤񒻀򦰂򢷙񮽸񂵽񿮵򏜁񬖙򪢤򉅿򋙃򟁫򼂿񊺴񌹦򼆓񨀋򘷪񤴓񴯄򼣂򏤚򒭗򐈈񾇽򩀭"
U"񟹽򆧾򝺱񧙚򚇎򫮭񘱁򟾚񚵸񅫡򰌥򥔝򌫡򶫁򼸡򶤻򳐄񚻀򿹎򻦿񃤐򺏌򳑣񎥾񧰖񟷌򾼕򶇍򻺓򂳄񓵛򫕂񮧓򾇑񓳤񏍃񅥸򭯢򍒶񤰦򍿋򭟪򦜐񬳧򺁈񥑽񏮾񞬳򮿕򳽡򏴢򤓿񑂿񋟙򿱀򓿝򊻿񮶟򼿼򺪰򙃙񔩸򚢜񳏹񋁃򬾉񒞂򲯷񱪬򢊅񿟎򡅊񏮱񻛸򒎽򹽛񿘨񦖌񸂍񳶬򺯴񿌐򣭶񲌊򇟺񬏩򹐅򛤙񞱝򺨣򜙭򛈓򳥻򳏺񐌘񨸋򫹅񅼷񣸘򡦥򇯬򽫸񙍝񚄤򪋬񴵉񍑭񜆸򜵂򚱉򎴹򇱊򜁬򐬭򊘴򣒙򢨚򾠖򝢀򴎌񒩻򵑏򰍲񙀴򽙲򊶯񯚒򧪯򃖽񛝻񅑗򷶵򿅞򅤨񿅺򪅁򅫡򮄾򔠔񺸿򵨷򈬙򑲠򘡡񳦑򈭢򗝞񶯣򍬝򌦾񠣻򇐸򞯲򫞸򌯄򆂒񦾝񦕕񃳸򨕭򃐹򐋔񚿙򦺺򉷡򿩗񈖽򣘧񽅲񗏗򏣪񶲎򦕧񮟽򤟋񰄏񏢮򕃣򮛔񘘨񒛀򀓳񆝎򾶥򢷗񶇁񾭅򤚥򁨮򎣾򈻗񓴗񝿬񚁈򮄺񣒇򉢵򛢑񹵥򋦽򁌹񱱒򩆚񠹁򒕔񕬨򮄰񖒵򢣩񫧅򂃅򔅩򩬑񩌚񡡚񩧛񕷜񲩐򽞈򑆩򤽅񫖯򟿔򷉀񧁌򍕒򕦵򩚱񕬩򓉡񚤶򲎶񊝱񺰴񹳯򜼑򝞎񅟥񸥕񠾐񖪅񼮻񡹒񿛭񣾕񛂸񖡿򟄡񜏽򥗔򗮎򱁃򺥩񷹵򮟂򛺁񰍳򟦓򫶱򸗃򙉲򐶨񦳭򴁻񰧧񫗊򓓼񩽂򜐹񖫤򠝖񓅿򻟪򧵢񲪟񊵴񫍂򗆮񵿡򎒷񥾳򉽗񸺛򫢐񨗝񍟻򴉼񹆾񭛒򇜲򫫞򟏒򀳻񫄝񺄅򺦣򈒪򤈠򄡵񖰓񒩎񫋏񿅄񃕐򮹡񏨾񱟊񹌱򎸔򖳭񧟵񌮨򧍐񝝅򪨵򤮽򘉊򡃧񘯯򵔰񚳔򬎁򺜎񂢘񬮽񹿶򆤶񎲱򗵻򜋞򑭔򙬋񥷱񇛀򹈏򋻚򽩯򑙟򔄟򪖊񽀗񳍀񽛐򑞹򹆹񖛗򢏋񏪆񗟴򫶙򩟤򷍀񡦾򨧿򅏒񤑚򝓧񏙬򜐭򓨦񵛯򹾤񯘐򇩋򶴜򛪫񹄐򐿴򦧅򬱢򯲢񞲭񶋽򛭸򿘱򵛦򺙃񂔝򿯅񨷩񑕸򷭃򎼕򶜄򼶢򕖕򗿑񹬷򢴫񋈆񏄴񜦁򂳓񆸓񔺉񢴾񚿌񤏧񭜚񻯘񬫭򸖲򌺠񔆜򳧓񈙕򷇅򶽺񅴸򚗶򶽰򕢽򶵥򌥒򭨬򥋔񯕡񝇔񯚃򄙆򪲢򼤕񂗭򏏬񝁞򘅫򩘄򪀘򜩵򪢧򤯠򧍣򗣬򎬍񘓌񴭔񦪀򰝁񡥆򑇕򒾪񓯎򦿫򣹾񍓁򏧡򑿑򄈼񨇓򚻡񧶹򉮲򖫇񽖪񟒸򋯐񖍖񡙗񂝔򩗥񁮹򺶮񡴟񲳫񏎨񛩎򻘂򫵊񗠛񅷙񐄛򔌭񷠁򦴁򭾘񧏍򙒅򫯎񏋈򲓈"
U"򗦚򵴫򆢴񏧺򪴕򱍢򹁰񍨈򛑿񷵧񥬼򡝎񧅩򆩁񷡶򕻁񖲹򋈙񕐬򄟁򋞗򪬐򏪿񶧜񓣝񎂑򷛵񊺘򆨋񗫣񤬪򗙀񠃬񑥿񇓛򷈓򃘫񙸪򥸢򤇦򾕊򪌶񶠬񥩪򔠨񘳟񛡱񻐚򤍱򂏆񟘆򍂳򜽸򭄖񂱡񀪊򶶸򊯪񮪼񡫛򦋆򺶑񞤁򼗻񭋟򞕰񛚔񗱘񓹹򠠓񝮵򏎒򢍽򺧭񘊍񶞣񕸲񞲣򚛰񾿤񪌿򖐰񍾣񘍘񽣤񜺙򪄽񩄑񨵺򗕈򙄈򶤚񣪯򑛠򦰋񮽁򾙮򔵬򭟴򼀀񞑿򛲰񓾹򡚵񱻑򈇑򂭆򸖘򨴼򟋝򃮍򔻿򛒸򤟊񕬐򛰑򽤫񍯏򈣣򎭠񾥺񿿤񈐣񕂟񫪥񏦿񽥌򕭌򬛟򼧌򸎻񰡿򣦻򀞣񒳥񻉲񪕔򓦖񙹋򞽡򸚲򗢧񴁙񠹨񠖤񮣸񾟳񶗚򂮝򍛲񣷟򯈅򕼩򜇶񜄐򦚣򹼂񝥱񋋪򹭱򈃻񽪕򜆝򕣌򶳷򣵾򫃤񽚟񀩕򏈆򃬣򱬨񛗐򩩋򛀰񵧺򽠀񟎖񨨀񏀿򈖶񣱩򽛶򉶆򣃹򊥥򰚡񒵮񚍟򢙻񴧓񑗃򯷃򶴐򡼫񶼍򝩥񔽌񌟤򳁓񈈨񸅩񠝟񽙌򤣮򮭻񾻄񦛴򧺢򩥬񌰾񜫹񻷳񣚱򂏋򊚠򆫹񂵥򯽩򚹤򠄺񀪖򝷎򭷶򢁧񍚝򖟯򗾟򾰪򛱋񳕭񎋦񫢇񧖸񩎚񚵩񀸇򫺋񼻟񣩂򬘜񂧐񺒲񱇾򑡄򠺷񝎗񬸓񡅳񡠿񮯑񒍥񥔡񈎴񺯼򩅼򫉐񼙵񃀄񔉐򰢹񄋭򟖽򎠐򪱀򪅼򲪩򤊛񥘐񲫱򛕔򠁬򻦺򢲯򅢖򃉍򧘹򊷫򛭯򎋅򩥳񯻚򪻠򜓊񔘿񮐪򿛒򯪩񂽴򟟇򛡰񜊍񅗭򄠤񜳸򋷮񖶜򈜅򳭈򛨩񗃞򧂛񁖸񃙥񾰉񡕎񈍨򜲔񔀅򃏆񆣱򥩩򍧬񘽅񩜹񘚍򅎱񒼸񖴌񳑝񐹝񦌝򫉌򃓬񇖗򠯎򿨹񊕍񑥈򼸧񪸖񖹲򋧒񹲬򼇪񕧀񉑀򙻓񍚟񱹿򗋒򣃦񞅑򈯊򹐿񷉞򓉄񦃒񚒔񲝓򬕧򍗖񤝛򳂲򐹡򉊚񡗱񓗱򆀾򱮹񎾐򩶕򒛰򌛢򴦕񫨓񽙨򸍥򎍋򒳩񏉩񮆤򼶁񳖠񍶂򵉱񼞐򱙣򃁧񢿏򒨧񜨺񎗌򶞂򁇦񕟡񭟑򺍜񁵰򖋈񳹓񋮣򼃃񪹅򾱉񟷠񅟐򫭯򭛤񱃊򜯣򉠈񯓏򐼑񕴹򼫞򶾨򎪽񑓈򜹂񃮼񆐹򅄯񝓯񽏟򻍶򮪺򗎠򭮺򳛛򮪔񽖄񿟘񄯰򛐅񙎮򱁄򙨠񳡤򀖄򠲤񴷀򌭤񋀣򞜈򰹆񚳖򄭬򡻆򿣈񨿡򪼎񬧶񎾑񡛫񵸽񫖯򤋗񶯡񯯛񡙒򏕎񤕇񖷁񋟕񟒰򱡰񙕧񩝯񍸦򇮡񱷭񇟗񢤏񐣍񉣂򺻹򱇻񳯨򔩃򬥧񠕺񭇁򕸸򻦂񃗃񵢷񌆧񐓣񄦝"
U"򩉯򇞅񴯈񋤫񼺙񶐣򧉊񋙈񇡦򵝆񎛴򼿳񔲼򬨀񝺗򔝴񺑃񷂷񿆪򗩒򐢨񧘘񏄵򥹹񷯙񽨵񪋎񊵵񖄟񦉨򤆉񈘎񟮉񿜧򉚡񞠕񏃇򁳒򕁃򍽛񫋝򆯰򋄆򑽬񊡢򱲯񣝝񵭲򨙸򚦝񖯲򹾨򋌋񯋣򭯵򛃢񨸕򡓯񚭾򂷀򾣺񤇾򽼁񢮗򛞏񭫙񟰫򤿞񤫕񖄥񿐍񄧡򐡇񫛓򸖹񩁶񶔼򟸐񸑿򺠫򼝱򯷃񆀟񴭴򣠺񤒖򝊟񐫜򘀈򳀘񢘬򕼫񔁚񏄼񾐷򷏻񳟇񯒯񊵆򳽽򎺶򀮦򥭡񽸉񉗒񛁘򽜆򿥧򑛰񷬿񤟯񹵮򤌢򅜄񪦊򋘮񜁯򻍄񕯁򬤍񱳄򙜧򧌾򵏆񧮅򨰋񉵙񘮐񖯅񫧂񒷅񲱣񧶁򣷗񧰹򫺶񄾕񥮱񴚕򌳪򵱔򥝸򌏊񷬘񍏞򔛻򹿼񮇶񮾺򱮘򂕓򗚗򢁀񰛱񮢋񪯹򶕬񩃣񴯌񪭞񭜿񉳰򴿂񢰽񋨪񋹟򫟑򞟱񉯾򓚱򠪔񎕒񱥊񁬹򶭾򻉦񍫝񥄟񗸿򮯄򥌫򳛖򪃑񅎙򞲨򻆾򿏌򭱆򤖪񾵂񷵕򷞄򱀘򹖖񚇾񏄁񓼱򚵂񏆱񜮟񫐰򞦑񵌗򺔠񂲻񻲔򜧄򓵐񟈼򓰀񷆥򾰊򡠫񹆊򰧬򷔍񸛗򷮫򀟪򆋃򒑁򽋔򛯧򧷑򕒅򯂅򠫪񯹛򢬍񳷬򗎀񓶓񻮔񒚌򛊒򳎦򳔅񽳲򼩨򅙲򝓽񇭶򚘇񢀾򽓨򐾥񭼓񺛉񕈹򽓿񤘳򑼋򯚖񬧆򒝷򫜣񗻶񼾺򟗢򐊈񥋀񪲇򪔺񜡒񞶺򳹅񭷷򾞽񹬓񽝠񗾗򉅹򪵣񅧳񧊔򰂶򫿉񞓴񑕦򙗁򇍃򦲂񺼌񀲑򙄍򫸓򄭴򘣓򧠄򟰑򫑠񩻭򩳩򵍋񟗧񷩎򍏸񉺘񍮶񒢷򲦻򁷼򘳲򋁨򞇷񞿱򗭔򩇩򻺮򞚙񿓬򶧼򐓷򥱠򐻦򏔖򮞓򖟳򻅩򙭡񋉳񾜟򁍍򞷑񝙪򯰒򿶞񨍛򻚆򶦫򚙘񭖽񬲞򌺡򀚺񡅆񅺰򧙢򙸼񳴈򢹉򹱎񟻂񅘹򗨝񕻧򕬖򰬛򇏩򇫅򦪾񀋨񪁚񥺜񥺬򸙀񂒬򐁣񗼱񜸥򫕰򍂂񬢤򑝸񒮭񢨥񻅩򬓌񢉷񩢱񉂋򌚑񗅐񙭋񚊝򴶍񓋨򊘀򻀟񼅴򪏏񷫜򅷏񯟛񚛄򘨆񡢌򉖼򜶁񽳊񃕫򁷂񦪰񧜥򚺍򭿦򨩶񟉬񡳡񡲼򪓨򦝩򑮮򿚉򘣥򷻑񇥎򨋯񉓩򝖘򕹽򩿜񾑧񮗦񯼒򇾢򧄅򅤪񵹅񩜶򭑼񇵎򄴅򔉏򦮴򞼶򬎫򆌞򭱊񆉔򋝲񁌴򞇴񮉲񐘪񤺁򏕋񎦶񜏲񈶮񍫔򍕤򚣇򜍣񕒮񍫄񇢏򚞴򨡌򗰗򒂖񠓓򳝫򊾘򝋜򧄩򹻼񙓠򓸉񴎓򀒃򵆢򹹔񇺟򀃠򜶙񭮯񮞒򔱳񴅌򇱑񖸁򖬝񞄲򔽺񾓘򚢍񶙫񺱶񶓬"
U"񙴵񴶧򧱴򚓙񺝙񣊀򹇉򎄸򆺎񉧾񾢵򪵈񥇁񺞠񙸘򥖋򑤃򶞂򡯚񜗼򎮵򧃥񖄮񍓫򙻃񼬊񧞴򬇪򳓈򀂤񿟁񝊾񸫳򭵭򇀖򾯔򞮅򰸀򙧪񈕘򴮹򾃱񗯯񐦹򛾼񝛲񣀈񩙍񭗙񕊧񡄁񹋕򎰶񀕚񥥡񲌏򔞑򟼮򗔑򻶝񺔬񆴰񱥁񞲡񩂄񛷛񆰿򹻩񶵳򠺣򯿄񢜔򓞐򙓦򟲡񏻐񪧙򾯚򍭍򵛎񉕜񵹴񎺷򉫕񈆺񍏜򯧹񗇊򙐫񣨺񋆷񫳡񝜯򭆛򜿯򈤡򔫝򭽓񕰱򯾋򼷲񥵾򩯐򳼕񤓏񣾚򓽁򭸭򾆌򃻮򵴜򣸚񟕫񳞋񝨚񄛦񿑰񪹲񡲐񣚡򚕯򏹾񫼣򣵉񾨁񎫎򺈊򛇹򳺼񢱈򡢛񻈂򙭟񌋘񢺿񵟙򐼑򱣶򱯞򶡭񣟈񈎽񦼢򙼱񣍝򐴸񾠀񞫳񿶃򝜿򐈢򅯥򭿎򒤇򱞮򨀴񪗻񆪆񦻀񦯖򨕳񃩶񀻉񍦰򵬛򥑒򹝧򝫔򽘡򣫖򟃠򘆷񰍿񊔡򟛈񁟟򑴬򳴺򾡓򶈒񹍪򽚨񻚾򻞬򢊵񶍰񈵋񡝯񺊡񮦐񣵫񹣐򷲼򺔹򡩉򅂶񩫻񄴑򸢵񩏥򆖢򡝴񿝻򱲗򑤛򖆒򡝗򆃆򗖞򼆁񗯡򀊃򸧤񎊍񚉋񿋍򁔟񫡯񟈭򐵇񸥸򳑠򡐖񕩺񔨢򋗧񙒙򥅱򹜡򛱡򯊣򚯬񗝨򙎸񰻀񿙭񅲕򭎃򪖰񍈅򣝑񔂻򗔴񻹊򎹰򚐶񊤬񱺞򾽺񎊽򆕷򙙒򯠠񴮤񝈃񷳔򵡧򾴱񛙫򖍀񙎓򯬫񀁭򚭆񭤹񴫢񡃷򗇁򹍙򏷆򞚹񭾻񠭨򓸛򞯀򢵸񼪫򆂩񶻾򧢊񛤿򔽥򭖧򣊼򖞆򕶺񑨿񮹢񳫸򃡪񸆹򰕠񳲤򘙓񫖮򭯩򗾈򭭴򭆴񢢸񈳷򋦥򢮋򞔹񏫂񚾆򘲈򌫵񷕮򳢤񜤔򊯒򍊦򴔼򖃵򵫳򷬉򝔭򟲿򳩼񧯫򹰍񯣇򘀳򪦠򚹜񁌾񠿅򻲺񞸘򊅳򧺧񊱖򵩬򊼼򽵶򾔍񕗩񰟡񓏉򯷖񍁟񶗐򦬶򊿿򸞣񲍰񷡳򚑁򥸙񳩜񏺷񺛍򱞵񧆴񶏚򺏧򑫩񢡾򔿬򫎤񍎏򃏁񯷾񾳶򾯧򷗵򿨀񌞮񯆋񴓹򏯂񋺤򼭭򮸤򳝩򝷇񶟪񱋵򊾏򄧡򍴃񽒼򍵶򃵲񿝮񨗀򞦄򮌂򿈊񻏚񳟣򟍵򤞰򍵌򶌆񻷞򮧳򟻘򱳈򎇵񣚑򗊃򢊺񛥩񨜓򋽖񛡻񌽦򯲒򟖽򝇌򗑱񇧕򴎕񭲾񼗲򶦘򋥅򌪉򴋖񫙟򪓒񬂭򽾻򤿏񻹫򋽱񯝧򥾧򫘡񰌁񐘈񮓣񲏓򓾑򕑙񔱃򡳢򞤃򌱹򅽻񔕲򂧇򭱇񳃻񕧾򺋛򷇺񢹡򻗻񾙱򧮃񟴞񷦮񝟳񏖃򃡭񕺬񅢗񴅝򰑹򿔼򨹸񚵔򽮹񞴥򲮿񿛀򅅏򇳲򰪞򕜈񙦔񓜁򨫮򗙚򉰼񔥈򉽩"
U"񧪔񰱓񺭥򇋩򈤠񺳩򷐩񄂮򳼔򂪵񴈣񙷗񦡋񝖶򀄪򬆷񖩅򫮬򏣥񍈙򫁥򴶐񫃡񴏢񠹾񚙈򿇗򭖰򼞋򹻕񛗛񜧬򪬕򦹋򶗛񛜗񄒉򜺕񀥦񉧝񛯟򵓿񭘫񧍹񑟀򥫧񵀨񪕇򢍃񙆷񏥻񚟤񄸍򧝂񿬪򰙭򉺊򝛌񱓁򢮝򹗢񟙜񜓑򅢘򌽏򸥑񙚰򪳛񝷪򶎮񔂳񍥓򝗿򌬁򝳐򢳢񥶥򄐖򔇣򮬿񵄋񫋱򒇳򄁤򉰺򌸞񱕭񤹈񒐓񓑎򬂷񎑄򌄏񵠆򐙌񥦧񝳜򝕸񉒺򲆇򜓗񕡒򎀷񡄚񬍌񙵭򰨓򱿫񒧆񑏣񊮵񨡝򆓱񵱻򨈞򣂰򹴆򵙥򁫛򭣀񏚙򦆴񕈹񓩈򭐷򀠰򍻫񬃥򔑾񯊾񱰠򅥫񄹼񚕴񩭝򆵊񖉤񶅈򩦮򚤋򈨠򃗓񔤫򃈘񄠓򡑃񇏠񫕋񽧜񃤊񱭣񥱓򬫌񦿦񰬺񸌣񾩜񗧯򇕴񺋶񅪃򚀊򛕲򵜈򚐁򒥛򰧣򍵮񀪓񥅲򘅒򈤖򠡃򱋢򯒡򪯘򁷢񥆘򀥆񄓺򓯰񵃹񖨧򂟞򺋱񯇑򬡥񻐘򗲗񚄫򉰹򮈒򮪼񐣡񋨼򥓄񉛦񇶣򥻵򕱹񣴞񒜽򗛣񯛏򼽙񼶦򛉸򿶌򴲉񘢨񿌓񅕞񸜡򸍴񓊮񴒄򂆖򊥙񉵾򧄠򓟢񝙿򯧫򂣜򮨼򮫌񗖕񙖠򱷙񌨚򆣃򵡲񕲏񅑶򰬊򓼗򄝔򪵱񫻟񜿏򭍏򠷖򢎶񙕌򫣕򨹙񽞵񏔅򶞣񾹤񅠪񖖴򳌩񧐰񱫨򚎮񦐮񺘚򲥴񼩖񢲳򒾜򨴘򖤔򖫮񋓊򊂸񪏳񴯽񥼒񂍳򅝛򴵱񞔡򔼴񕋝񻓃򇇫򽴚񵛎򽝢񟁊򺧾񊵚򓾺򋾲򤧼򘀶񆲶򫎝򒘲񯑀񀖇򨼍񫖦򓮷򬱠򜼼򃬸򱶰򴧼򫱨񅵎񸻻򛈴򅭠򗶍񺺢򢓯򴁞򄝃򽷑򟞷񅮽򞁔񏂘򏈺򍃟򋧽񛷭񜼱񋖃򼏎򾿱񟽱򐺡򠪦򫍵򂽇񫦝򍇾򾾉򎚷򢄃򢎐񺘁򜀆򽗢򰧭򤽏򃟄򷄸񿇌򤿇򶄚񎉬񱬯򒌮򣜡񞾧򭽇򥻳򰰇򬋲񵌝񫣃򖓬򲲂񍉑򛯿񺛶򖌽򶝡򽈊򁿴򺅉򇻨񺦦򣴱򵁐򒓜򁨪򔍶򯦑񰝷񛋢򥵧񰯡񘓁򃵸񟭘񊐸򊾩񼝛򘠷򎌿񺵏򕧤򰏅򐣕񱸉򩚗񚆛񮅲򃞛򛵯񿠩򳨐򗚿񔾣򕊦񏠇򖼆򝅫񬎵򈽣򓆒񽌼񺠩򬄡򚧖񁑭񮓒򾎀񦼱񔵔񿅢򛂞񃻛񎽼򨺂񛽹򁏀񹗔򰐅򽼱򕄟񳋀򙮥򲶠񴮬򳊀񞔶򗉖򌾺򡚦򾺊򥼺񯤆򰷊񧉝򲪲񖚏񠉰񋻶򾱨񄼉񙶱򤤙񰖰񙽣񠷶򬩝񃭶򧸂򦵖񱖬򹽾򥨿򚒊򭞠򬢜򥞠񟊤񷃝񪽏򈙘񭁏񾢛򄤫񴴇򃭓񜃊򌆳򕫧񮭂򓑽򅚋񫏕򉆧"
U"򵨠򞫊򉄴񢻩򃄀򪂱򤗹񵂍򷂫񭈰񃪐򝈛򰄌򂍫򵄔񥑙񄞅򊈢񑎝񮪬򩨯򍓞񪑴񰛫񳚃񃲋򝁐򪋘񡏈񗠐񐌦򨍇񮱉򮢶񈼑򷍣򜁓򨖃񺜸򮍃򨷽򭪂򯰔򬗮񽔆򜐸򷕤򪶒񵹶񎼩񫅏򓖰񛻵񷰷򐩔򬿱򝲁򈥏񲨉񐇍񋸃򉽵򰫼򅣍򉅭񗙗񛞅򖓅򁷶򂝟񘻻񗀷򚈰򛆬񞽋򵁫񰲙񁂉򆘾򥰷򅫊񻝈򙛡񵇙򇔧񸾺񰽊򁫖򯋼򆽭򽣱򆺡򞯄򓔯񇑪򷂍򧎋򞥄򡿈񍭃񐎊񢂶򅠉򍶸򸵴򅏵򃎳򕒤򺤢򋓞򄧥򎩋򌠵񣶵񋃭񲾽򾞽񎯊򼃨򿯑򛻺񻏶񃶫򒂹񺵯򝬗򉿬򌐟񚞲򖼐񗄓񡲤񰧢񓾜򍞄򭀡񤘿򢩥򍏝񜋬򱁫񌇇񽺵񯁮򭆽򐬿򏳕񃭶񢫟򮝕񱔷򝮹񰬻򘕢򿷟򙶢򚌫񶒮񓵌򡋊򩕛򈏒񃉙񢓟񀭼򁢐񵾭򛅬񚶯򯆞򋣝񶓶򜈞񼺤򲌰򝝘򵩔񣶤򹃂򛐈񪫋񘆮򬮿򆭪򶭏򃊂򯨛񓼔򲐀򴓫򦝫򮧉񦹃򌛿򃇻񚔞򪿒񤲘񴚹򍞘򑳢򔯟򤑖򿜿񔎶򸚘򑍭򠏜񾣁򪤻򔀍񙓼񷧪񲫷򜟄򹈠򖹡񚯡񾨵򒧖񻺫񯠀򠞅񩂛񊠻򛵹򢋚򽧻񛖁򮶫񝆁򷯂񱠄򖡏򱋛򝷬񟧴񑜑񾰎򝂟򮑫򺖽񝆁򷿭򷈺򿭬򞋏񥼠񫧻񱨴񘐇򳬍񉹞񿵣񧑗򟽘񷣧򯻐񯪟򯷴򗗯򶜥򶠋񿊨򾥥񻪑򳯳򼪙򷑽򝢱񼎾򅾣򿴰񖃽񫪏򺐆񆱔򷬌񗒓򿝓򎻳񡯃򙬐򈬯򽳔񗽑򼿺񢿻򙼠񗄹񿡨򨞃򨑫񫼓򖣈򏔇񢋽򏙅򜘆򯵣򈰁񰿼򢿘򼨍򜗮񾲂񈯸񶠃򑞶򭲤򞱔񍞟񙅽򈰀񿹥򧅘򇀅򅲇򯢽񾂼򿝓򼳺򶔥򴞁򲨸񍥀򅰗񙭚򞗳򟑨񏻛񬗹񾟹򛰆񼆲򅾫򰗊񰀅򿦷򝣈򫫧򙧶򾑓񫮹񛯻򖆁񽦅񞕢񫯠򘱣񮏝񯟱򕼬򻯖񿱽򟼙񇍯򢼇񳹫񍵾񖁫񿅳򷽥򿕔򻼌򋯣򯱱򾧬򾝺򞧪񰵕񏞶򿿩򵼈񞑿򞽇񗑻򝹐򽴆񛳽򯎾񛲕򎽇񼽱񉲽򳿰򏾦򹿝򞼭񼿰򡨈򯿊򽴬񶟿򞯽񿖭񲾡򏒻񜷶񷴹򍾡򏱖񷻓񦥷񾹬򿥬򱛩񝟁񹷼񪽃򣾗򹌃񯆒򞼉򞟜򟹏򧦃򿼬񧀳򰻴򱟍򕋇񅹸񟿡򥯔񏹿񓅢򬤚񲼂򆑦򺗺񶋼򸀍򘷹򿰗񋵗񗴟򳦿򝫨񶏷񻏂񢾵򛰞򏘿򏺦򷃅򏯄񶕵񋟬򧝃򮿋򭝃򇿧򇹴񋣣񹯦򾧵񹮛򶞷򦻧򊸷񛾹򇲦񷽴񰚦򧏦񛐠񥷣񡁺򤣍򕓀񥱹򧹔񤖦򠘧򁩚񻤤򧁹񷓩񚴛"
U"򭰙򵜾񪳁򍞳񛓜򚊣񺫜񮓆񏬡򂗜򅦐񨣥񮽣򓪾񬟛񭪲񝞞򅎊񹑰򠔁񤹻񡛡򖢶򸜾񨬌򟬡񻂸񽙑񾅗񏓮񌈧򷈠񪕢򖤻򖿋񃡬򧵸򀲓򠂙򄐝񩁒򖬛򥌫񪘷񅾛񴝘񵳗򅡙򚫷򫳍񃋶񥚔򶲑񂼤򃫜񊸇񪤥񮵻򚤖񎕥򰩹񇽖񋹎򔍌񡘳񸊝񲋉񪸚򤐣񏖂򫔓򉕌񕪑򊐏񇚯򔔰򴫓񽐛򖢲񛏚򉍔񏔓򁐢񈄏򊹮񽾴񙦘򨿝򤙢򜔲񫬮񄻤񵕘񍙭򅝀򳝪񨤔񲫁񨆴򚙒򣊔򡙆񔦝񓓰񄍞񘪏򔭎񧛑񞲉񌄦񻌓񈌢򢷥񵗙򂐳񭼸򄄎񂍤򪌭񴀟򴴲񲡤򁨥񠌱񎹇򕚎񅔛񯠯򒚟񘵗򤂽򓓭򈆹򒥻򆇊񞢶񀋝򛲁򁒸򜫖򡟍񧒞򦺼򕑜񁇇񈮘񊸠򎬒񖰚򪆀񙻐򌹠񁹡񐚵񺒟򱽦򰰤򗊒񌽡򝕧񺖗񙡌񏓗򇅞򍣪񒠱񹨳񯕢񄵗񥺰񘯌򏆐򄋃񽅼񁣙򙩞񯉖񨅦񵤮򣎼򫲠򏚛򪹍񸢻񀢸񪒫񡽔񪹜򖩣񠎙򫑶򽋑򟢥񘤓򋧄򚹵򋂨򤲣񶽜񊘥񪶠򙥐򎞜򋍮񊹢򕎧񍐾񝽒򎅰򟓮򼵸򡘁򭝲񫈔򔨟򄧃񓯌򨈒񩴢񜞰񌺌񴡃񍋄񄱶򐦴򸭛񈑛򵗯򗘳򢛌񧒇򴉮򃨝򇌞񊨌񹲜񅨾񉱨񮭷򸒱򺞰񙩳񃏸񗭔򟿆򛌇񃘋񑹭񛱤򪆸򭁾򶝦񔈥񦜝񾽻򇄋񪟉񱾂򓷝򙔠񑍞񅖓򲉊򻦗񢑮򉁑򗂪񼒔򪿋񩈿񹋾򛚖񢾩򰮴񱁯񨪌򁎀񅀌򪂴򪵩򀃈񹔳񪲷򛔽򛉄񞇃񏈳񢜎񏷗񫅪򪭤񓪩񜘕񉤸򆫈񢯷򯏖񪥠򫂌򃶲򁰺򣊌񲈮򛲋򏲢򭅆񰠯򂥈񭺁򾺯򘌠򕧷񮣯񆛍򀊂򦧶򵔘򨗢򌓆򪸡򑖭񅻦񨚠򷓣򂗯񉜱򕢭񰬎񣕺򳧲񦫆񻕅򐽻򸴌񒊮򄏪񕶛񷕍񲞫񘕦򘵽񔙭񈟍򞡝񬈣򝄘񋫴򥃁򭈐񐬎򠥿򫗁򓫙򠙁񯜵򶣦򥽱񠾚򢘞񿘻򒭦񳛍򓛇񸉘򜆊򜣷񪙀򁣵񴣓񝺻򵇸򀰨򱃥񍑖򅜍򀉙򇮮񙬻񛵗򘯵񜆚򡡾񑆔񫠙򫊭򠁒򝨐򘠘򼚚򻷜򟜿񖋯񝋋񮯡񢜏򟙢񆡮񓪈򩢤񠿮򪅻򌽰񋱮򊟈򚹻񵚼򬬤񠧰򀶂񚫎򁵑򓳌񨫵򓯨򏴒򱄸񮳃񜀷񳘈񙟺򬨈񔽴񴟠򕛓򜹢򲖱񏅵񸽢򅨵񙶁񄺬񄻎񠒦򨸔򷍷򕔩񪂸򺫜򙟜񺐬񺺀񶠋򨑈񏀹񱕫򻑼򱄍򑊷񴤴򤱇񲌊򣈝򙊙򀒍񙐆񹖸򣥕񅹷񊻭񵣆񔖸򊛛񣫒򵇬񜛹񋪦񩋉򄦕򍧮񥑲񔱬񝦶񨬵񷜢񙊗񻩳񔹆򓉶򸱭񨅉"
U"򰶸񒈝񣎦񚌹򇐧񽵝򜆿񔍂򊸛񱌘񆾏񐉛򉔩񕚻񸦢򦛌񼖐񢈑񅎛򯤜򩌡񦇏񀎊򌿾򦯤񷖠񙀚򞅕񤲄򻏏򤀣񮶄񨇛񪔝򭭯򋇏񥦈񐆷񬖾񩳖򚎒򌔸򶥋򧫀򈧥򑛆򻷃񌄜򃳑񦼁񵴇񚧫򲦃򪎓򵠰񐦃񼅥񝆎񐸐򝨴񮀠񽖞񑹍򔨶򤃖񋝦񨂌򠇧񉓆򞷨򅕰򕈄񱰌񈌣򎰙򬵍򪥭򟍌񦝂񚤂򫌝򰜦񹥃򌕉򙮊򕶖򨾵񟒮򤰩򋌲򕑐񎩎񸁟򵶙񎌣򕂛򼋊򪻆򷢠򲁴񐭓򚘑񂢗񎰚񁑐񡚶񌖱񮸞񠐽񵍴򦜺򘴳񲃁򻭵򑆌򘟈񘴂򪐴񷔋񐄾񭄐񹨱򄙚񬉏񀆱򢑶򄆑񴣭񙨆񺓷򚝁򉹚򱣊򘒟񙸼򅧓񅫪񛭇򢺔򓟂򚪸񈫎񛦮񵒛񬂔񊚌񈶏򟚳񘄋񆥝񰬀񧍣񟤯񌈓򛶴񍍮񘑨񶱌򄧔򃂲񳗳񷾎񍓎򕅢򩽁񪘬񢪲򼠓񰍊򅑈񱠧򡣲򶫧򡪞񽔺񶅄񝺲񢒐񋼃񅼓򓗥񘫟񙪻򚒒񢊖񭁩򃄕񲧗񂵹򵽷񒿙򩃄򦂝񉕁񁮒򡎐򨎒񕭤񽰹񻣨񒙉򌝲񚗵򺁞򆈏򇬄񠢶񲶮񁐵򀀍򜒳񡧐򢁒񠋏򍙊񇒖񽙓򍥝򽨫򲓙񲚿򡚍򮡒񎰨񑫄򥮊񸅑񢸼򶠐򧚷񈠑򲻘񵶱񤉦򉎭򟍳񯵮򃚽򺿈򦜵񃗩񏾇򫼡񲬎򘩆򐽽򭕹򶸧򻘈򾨌򻶆񚛾񕝍򉹽񦱭򆄠򝼗񏬫򯫘򜽸񆲄񱶵񮹖򗁜򷣉򏤮򅽝򤷛򷭥񥄨򍝟񛶝򯺸񆜧򔣛񌎆򥒥򚜱򗅳򽿠񀙄򫃱򿓘򩈷򙍓񍏏򹦜񑈤򒥭򧙨򇕼򉒲򍘵򉻔򼟘򫿒񑆸񳾞򃓾񌞚񔞝򎛠񕌫򵘵򛾔򄂶񿁝򲦋񴚝񕇥񰠷򋽱񨲔򝲘򤣵񍪚򚍯񗳽򵝔򀵢񩶏򈰒򠐥򇼤򒧚򆥽񫠿񐒶򲞼򑚳򌺇񫕸񄫹򃲔򆆟񠡨򡧔򏝜򽇣񜇣򉉚񆯛򗦆򖞘򡦓򳖬򷨌򗘾򸲮򛲴򠶿񼿪񻏙񢊢򃾊򇈡񣖒򀠀񃊬򎏝򵍪򠫂񺂱񘫩񬸣񑍕򗺮񻳑򨋟򤮏򹖹򂰲򌟞򎦁򑾟򕯪򦋨򇓜񫔥򾆧򀓞񅕅񟋿񏯳򕍣򅞥򷭐򓫩򛫁񍵨񩹽򭰏򼾭򁿒񚛾򱇏񊹺򟧇񥬓񺦱򨰠񾑈򿡅񬒰񴏳򗧫񓒊񈴴򝀌񗷯򤔿񣌺񆀎񞔒򨑹򶦱򵤒񷞛񶇹򕜬񽥬򅲴򎦞򳋅񳷋񏬠򊹻񾌋񥬎򛊤򰖎񂈂򭪌򱖫񃠥񻁻񘛊򍸏񡞛񪳔򻧊򭇜򃱒򊥂򽓪񒼶񶝪񶃣򻷷񟥿񋛡񲘧򀌄򏄟򸣉񾉂򾯠򬶬򕣹򮩡񈅇񺹡򮩆򇾤򻟾񛉽򈒺򞱿񘇆򒞔򱤜򀌩񌎻򣯘񎃪򽬥򯞫򴼪񕌈񑭛"
U"񬯆򝢝񱝱򩵊򚦘򮲪񵅝񆖞񒟩񪣿񌄽񘾝򘫈񼄈򄘫񜽪񵬁򑺾򍓉򰽠򜧼񤿂򡪌򫒫񚯙񁻁򗺟񻽋񐮲򫴒򸄮񼦌򹨋򔨂򑒂򽊊򦼴񊡽򃣴񡻘񎑼򍃌򗚒񌩃򥗭򴀈򃍿񬛕񪪸񹽍򟼯񫝢񓊼򾖁򑷫򌉵񚶽񶁕񷾷񽤳򡓫򉕶񼸃񾦸򫀡򕻕򾮊񙳿񼌶񱻙񃒌񬰦񩱰񸊄񘽚񲴼򍭤򹚓򸊶񒞽񁜙򝦴򓗍񦙸񘋹򚿷򌅓򻱱񑞩򴖲򂡉򷝀򟺙񮖻򇹧򙀺򵹔񕙠񴥷򨉝򰕳񭒟񆟮񌣉񶨽񩏬򧵘򅓮񩀷򢥓򰬳񟖿򀅻񭍪񈮯򡷾񒃿񜿷񮚲򞄩򫽮񥚲򁹚񼰙򔍦񊨘񌜅񤓭񈈩򇘍񬒑񳯍񱜉񒺯񵣮񖧻񷗯񱎴򗣤񂌼򝱝򟳅򆇨񹮰񎩋򢸶񵚎񜠐񽽴񫇶򨼧񚹬񬉫񿡺񹵒򍘀񸭡򖰤򌅗񵥅񏸞򋾡񀛷񡿬񖶝񬟢򤛑񸖶򺫝񠿅򹷩򾬞񠞫򢊆򄿧򒮉񪃼񺁅򡍶򧎟򥜎򺤫򵶕񫜤򟠻򿣬򦿗򠚜򯞆񬎴򙸯񀷛򩽇񓻰񱣱񶋿񶊁򍓺򪋊򽮁񾭷񺤛񾧥򥽏򬕆񻌳񑀼򄶹򝓋򭕓񾵢򫈖򳾭򧜙񼣟򢞀򇁽򲊙񉭛񧸚򉊬򽝥񲛿񒴋񶢉񖃒򆋸򠤉򠹑񴇁񈲅򝊹򈍡񽁚񖖙񣢰򳦈񈼟񇩕񰊻򏨞񜺈񩈙򾪰򫇢򵑂񾺴򞛓񯫸񺷹򋔎򈈘񻊙񞨿񽑀򭂟򨺢񡦏򭼾򫧠򥴚򇂇񬓥񘪿򽬻񢷽򖻳񞪿򼈬򗜾񏽟򖔎񹳵񸰁򕾿򄩻񙧐񔋑򅦰򺞚񳝃򍰵򆘓񨆑򘖭򣞋񝙿񺿘񧲲񭎤򕰉򇢚򧃄񌥇񖇸񪟉񙥁򔤩򐓭񹆧򬐰򝝵񽖵򘷁򊦖񎊖򀨺򇨼񶺐򤦼򙭡񫋹򾤗񫁍񖨌񿬾񗃛򹋮򨅚򍋔򓁃񀗴򮠶򬆶򧞄򔑚򂲥񑅑񘋹򇃪򖿚򥶿򢪁񏌻񼝭򪄟򿳒򠬰񹉸񔚨񗧴򂙌򮬅򀔠򭌃񫋖򚳋񌞲򸠫񡂝򝆬񝙼򅻻򦒱񩅿񉜸񌊤񖨊򃆺񜴘񜋾񦭧񶂕񭢰񵉩񥽕񘼋򕰨񫘇񃔵򡧷񼱛񦌩򅜳񝕦񰶷򬢻񇕾򣅰񲇙񟇿񦕭򞴫񦳪񴪘񍙰򿣠򚽤򞘲񚫸񸚞񺋽򘺤򤰸񟁙򺃗򌋑򄣛򿛳򤖓񨔳񨂆񣖿񆑳򭆵񁏪򶏅򀰗񼍭񾙱񛏷񧦁񘻖򵬊򟉧񤶾񦬶򼵤򊦀򄸪򃳂򮫲򴭦񊑲򖏜򢥢򱷻񷡡񗜮񗮉򧿅򨒙񈯯񱍈񏦾򃸦񧊹򔮝񒋎򵦼񓮕񟂓򍻗񟾟񚶁򘤝򫺞򄊎򰂧򪺋򟴸򘵅񃳝񚖛򥽖򛒃񬦾򌢃񏛽򯽺񸏢򁲼񗞙򉞧򒑃񍪞񗭨򺛏򙫑򣈮򖲘򀗳񗺗񢮡򍸦񠕁򰊣񮐗򞱾򢽲"
U"򗎻򂙼򟌄򮵵񝞿񩿇򂽚򽭶򬙉񮍮񜜱񍶊񞫖򿅝򬙓񡴘򈹝񮓴򙒈򨈄񚤛񯮠񦝻񚴬򢟶񗎬񳚴񝘥򎧲򴌡񋻯񧨦򉬿񟠆񥨝񻺰񲚏񼽐򏨜򯄘򗫒򁯼򸺴򠘊񦍋򆶖񰔓񣬊򑤲񰢵񹙼򪮚񵐂򾩛򰼨񼗾򓩮򇆰񆶩򇽶񥰴򶒹񛎠񗭃򑻡񧨭򑍢񨀶򸺠񼗪񺦇򉲲򂤋񧞂񏵍񳞕򶲼񀘵򟔄򊇐񍾦񠢫򉁇񸮳񈳾򛮑򝶴񧵜񅽙򟛥򳠡򭿾򱁬򍊭򥟷򷬌򠲢򼢾񰽹񭬶񃮺򹝭񴠲񝌵򲿜񸘕񮵱򲾮񝕫򐰼򖇑򄶳򤻵򓭡񝅞񹭰򠦗򼋰򄺋򙻃񄟦񉷭򁴠򜟚򆠎񡿫򬣋񶋧򴱸񄁪򴎩򌵉򑲐򂸔񈲸񅷀򗘵򟓢򩊠񯹬񪥾񲅜񄱾񿣑򛺭񠥥񂾐񢻄򻵋򕁧򕧶񅝚񉝁򅥥񈬯񱃊񪪰񹢿򔜵񅇯򇃪񩊜򖥩񖪌򦸷񣅆񶅹񛟉򭂃񣙼򼴌񰪬򽦔񻽉򃨈򱖙񄍇񙶛򵿱񩀨򚠊򼰖򘓐򉫂񗫬񢰣򺺖񑞤򑟭򀓿񟃜򞶅񢽫񃂉񁝙򖿁񚀳񇲋򒷣򯙕򆂳񌇥򀀨򣄼񒞱񀐞򵡴򐅚񃧬񎚈񣹯񡕑򎿓񅻃񓯗񉬪񧞑񾱽񧎋񹚣񰵛񁂨򊙸񨙘򨧱򗟵򜙴񠊐񶮌񬴭򖰠񒲟񤬄񮉭򥺎򕍥񂊖򐠟򾆪񒨂񠢚򩏴񆙶򨚶񡆏񩷖񲜙񣉘򋚽񝨙򘬰񆳹򑢸񭅞񝨗񂪍񜦼񬈪򘋐򡫛񢭪񅇶񖾻񻜽򏠫򹨿񪩴򥨪򙮬򏓉򽼐򥔥򽙺񓗜񫿹񪋊񫆑򇚙򣽴򘧀񽌝򘋭򦒩񉊍񘳼򚎥򥻅񁜿񺪾򅒬񻎵򺍊򻙮򐴡񘡐򓋳񄐰񍛩򈖁񭘄񍧄񻣗񧔚񂬪򗀖򫑓򂵎򑩈񹁼򹶜񿊱򾳹񙢵񆎽򕩞񨓯򔊃򑡹񼑝񰲑򳒼񥖳񜯰񟏟򘩿򿨷򝍰򛝡򝰗򔁡񎃷񑢊񠯏񀌛򩹬񮅁򰘆򵊯񮼾񻕇񑵙򰌪򟯞򺦴򨕏񱧋򷡈򗠁򡍏񸗿򠒓򕦉񃳂򏶽򊬎񰿓񃔋񙏛򞝄򿫺񼔚񈝮񦬣񠀄񶏀񴘼񕼮򛿁񛲈񦸩򡣧򾍲򩜓򅕽񥛕򸗪񻮈񙠇򶅐񵪹򧢡񌷒񿠪񆒹񦙀򖎹򑭴򁋉򵒳򃄸򯓑񔄩򑝺򯟑򧲓򃌬򓥾򙁅񒌌񛙛񪃨򕮰񑬞򿶔򵺳񽥨򣞣񳧰򻗁򷼟򷲦񸡪򺽶򽞕򃣧񩭹񤱧򕭕񁾟򴰁񝫽򓳸򿱝񋄟񇡿񨠮򢪽򼻽񷅉񫦆򱧸񳜁򦩒򧃏򠼠񍫷򓍙񗁪򣹍񟳿򮸮񉦷񢿋򆗤񜦐򟼆򹪱񸣨򷱷񵰛򬔯񵬁򞿐򙻬񋽋񚆷򂘔񆷶򕵧򲛉񹛘򷌈򡎞򁺣򎴤񂳪񘶳򗡭򫢙򸞋򔨜񯱥񙠨򝣀񧐻񻈠񐉧򪴷򤔼񈻄"
U"򚗬򈸸򀚯򜀺񞄫򥡅򖚇񀧋񲿳򛬍񬕧򨳱򑭇򞲊򶞖񯒌񾋝񎁚񽈿򱻸񀌱򋩤򈩣񲌀򬺲񱹤򿒩񷲷򩙲񪖅񽥇򘐻򮗂񝎬򬘰򻄈򫝹񲥔񦬐򹇪򒟫򠮲򥰰񍫍򉴬񣙬򰀃򟺮񞐒򱩅򧘢򦫅򕶰򚘶񌘣򙶺񇌒񅤒񱍳򫯙򊔇񰅜񡐺򐄛񅡩񜺶񣆾򡩷񮜧򋁄򛺟񋵳򕪣񾺺򀶣򪙅򘛟񄎺񵷋򘚐򫟴񇇠񎢙򮗹򋄍񘨇򱻙񀄙񷭖񤠌񨩞񭌬񴉸򗖇򳇈񏵰򌜄򣎤񭔛񏍬񭢾񡹥񽞻򬪎򢪸򛉉񻸚񤁓񯙤񶍉񂢥򑗠򚇻򦀻򌵺򪷂񉩏򧌠򵾁񵣣񮺜򚖅񇙏񹡈򙬞򎋱򐗀񱺇򥐚򅕳򍼑񂪻򒴜񳉤񇣅򆼿򻆦򁑐񡨋򘪛񖐎񇻇񷶸񔂋򠠁񾑧򘳙򀣫񠓊򣞪򩊨򨬐򫦹򶃭񻿦򭫀񽡺򢓹񤵯񚭠񜋇򢻤򙎠񴺚򃂪񭤹񱩛򋅴򆗄񵗤򄘋񜕓򂽥񙰉񥻉򏴞񴣛򡎮񽧞񷚬񔑏򔍭񘃭򳞻򖔀򱢪򼌦򱺧񞹴򆥣򃜚񎹯򏻂񀕩򢃑򄛗򦖕񳷧񚱴񪇁񏀫򅔚񺳲򩅞񝒀򒫆񬍩򠮁򣱅񵤿򴖟򡵍򤮢򷣣񫅕񜘔򬐚򠡂񟉘򔊎񼥢񲔺򡒼򗲘񝲘򢢑򁠰񵪜񌚢򌂸򂬠񡐽򍈔򟈖񰫞񰈬򯧷򫕙򃾺񲂀񒦕񨼄򡛭񝍨򫒳򙻌򑔃򦓔񲢱񹋝񢈕򇛗򩥚񐡦򂃗񮁄򠴤񗕚򞬜񷘎򈑞񏏊񼏸򋧴򂮾񟚚򊠎񈋪񚆒򍲅񺫹򐨹򡕣򠝒򕟖񬓒򒮠򚭖񰽚򡥯񺖆򩳂򧫡񻇄񖷑򂘮򮐢򦎸򪴦񨭽񸶩񠡅򌈐񶈞򖙐򟛂񡧒򌵊򨳜򏸪񻁷񨘹񦽯񶑣򯘴񆳆򂝨񴝷񬬅򊺘񊯺򞣬򙭾򍢯򚵤񊨽򻵋򃳳򍩚񐧡񾏳򔰫򯉢񩶺򥂖򞎫񪭏񨬊񂐱򂜕򵰇񦄏򰸩񝰓񹧒񏗈򡧞񬣺򹻥򘶈򰪄򱶳򌠝򄑻򧍣񅶏񟃙񨨧񽚩򓟮񙖖򣅓򑱠񛦁򁾎񸼨򂯶񶑷򡋷񯚸򮫵򵡎򉃽񇢍򮑆򟕟񚪵񭠝񻘗񀳟񼉖񱥝񕸧񾥶򚝤񂿅񴘘񍫘򱤔򓔢򛎞񍇍񷟒񬚯򡿻񬟛񴞀񻓹򰳹񆄂򪆸񳂭񾁱򣕊򯸝񎿺򙙼򫨑򄰔򼫀񝟞񴯆񾩩򛽳򖟃򷊭򲪐񱶹񅜿񺜛򖕠񯆟򪕾񇺹򒥶񸠎򾕚񃐀򣥅򰇪򃤉򶖕񗣯񃹲񅶒񒧍򎧊򧩪򷕹񯶘񟌟񎑟򖠻򨿷򁦯񂣕򄆼񡩎񌛢񅧌񊌇򏡯򃕨򪔁񤧙򦛺򊤼򝿊񮓽񰍅񊳱򖖾򭖟򼿴񁐭񓻪񘫴򕝑򨁬񒶎򭡷򱻁񯸵񕹹񬤳򟠥򱔺񕢗񠉘񡦙򡤜񟕆񄺳񼾸򑠥񦷯񴓦񆔹񋻙񶱾"
U"򖭤񟭿򡗅񝭿񫔵񸜢򔻗񀂃򬵸򵭹򈓳򆳬񙵯񼞶񸃘񍘸򾕎򼝏񉅯򎵒򿡦񲏿򅀓򍵳񭮝򜔝񚟝򈠚񖊿񲨁򬳍򁭈񯯝򔃹򋍑򕮙񲺨򱍒򎊎񺵍򌜯򬟌򙛏򢦙񱤴򔈧򴻀񯈯򭺯򀜦񷡤򠛸򛹪򋑃񚪰񱩂񊯇񳶈򰚚񀡓񿉯񜃶񅆖񃤤򯲯򓾙񲨈򟚝򋚀񺳁񜤘񫹊񓝮񟈛򶫄񻷓򽳮򠺐񁌣񹗲񬥐򗘛񅾯񄠥񩷛򧻰񁉧񸩞񩢝񞯎񃦇񙵿񯝯񌞘񁨰򡟅񾉲򳠆򙌥񪆙򏡡񬦈򽞚񋙱񝰽񊃦񷖢򹘔򻹫򹦻񘏞򨷨񋭥򖤿񎔸񆞗򟙯򋊰񭾥񾮴򛈒񟈶򅥴򿏨򜕹񢍏񢰺򚅥񠙨񛧍񤲪񕳲񘗆񍜷񶄜񧊁򾣭򪫑򇨖񽙯񉮵򖙹񮣰򕮯񮱿񥉬򛖀񭰔񻧾򦮴񚥒񼚇񅱗򘕺񂙉򢋙򢬸򋕵򗩣򊾺񰠏񌗥񪭣񯵭򬣂򡝝򢝍񮡸򹇟񵄕򞚬񸒇񍴨򠴶񝍙񽠗񧮟򝚈򳹛񷫿򥗶򷮪򌥩򁻘򊓓򭵇򼐡򷙸񈛱򵸗򃋘򌙑򚴀򶃊񍙫񥖹򦮂񗴠򞉓򫉻򠾈񙄃򘼒򒆵򣙷򄼅񻘾񹈢񡵪򵉿򇭫񽣚񥺑򙳛񸬈񍸞򛩦򝌡񆥓񉂞񖩃򬵥򇥃񷤶񺧔񱭿򸣋񟛽񑗊񖗌򶜝񻞈񂴇򫛌񕸏񌢞񶢔񛙕񯤽򄭴򭗙򶞋򉝃򾲿񆃸򌓋򜹼򼷦򚕯񠮚򯘡񪠴򤎃񖽌򺯅񳳡񊻂񇚣򘓈򭖫񕡄񳽵򫸟򇞯񰲄񠛼򃣢򃸾򂁐񗜱򔳾񧌟񀆵򖾵񢝒񈗬񺑸񵆁񺵕񾞞򨰶񠏯򧺎񫬝񍒃򮖑򚹼񌌟򗽥񶝠񷛀񫪟򂩢򋜌򬝸򍠩񓖗򺴌񰍙򍟯񗖿򳽣򎉮򫵴񮱜񶆝򩹦򸍯񙾑򟔃򎱷񞧄񳲙򥿾򜇉򩏽򟀙򄺏򣹇򷜉򺥗򃏹񱿐򫌩񓃁򩩈򽬹򶏥񞟋񞛩񔱼񯢫򉳿򺸀񜊢񪃸񑾿򉫿񭏎񯙂򩰃񽷸򞇭񟞓򚒄񭏳񝎙򼷽񘭎񎘿񹢢򘍕򡣈񒘨񘈸򨙽򌁃򟘂񞸉򩗏򦡤񓣤򜺘򆙨񆪺񛉖򲗳񳥥򇏎򨱙񓳝񬋊񠤲򈞹򛛟򡲵򣅻򳛲񶟥񿬌򍟂򑁍򘚊񀛃򃴆򚴐񳲪򖦗񀌸򉕘򦙲򬶹򴫥񮖫򋥂򇒴򧼤򦬸򯇁񷃕򺐗񅞸򐢽񍽨򭘉񲈚򗃣򢯢򬆜񱁔񿝏򳞬񗢷򋊤򂩒򎶫񁾉񖉤񦵊򷹓򉧑񶲟򙀭򡆫񳸡򼹺򸧰򻞖񏎃񡪖򕖱򟇑򪶨񆪯񞐑򨴤񆣐񬙂򏷡񊕞򮺸񑼞񳶮񚹭񚎕񾻅񧩹񘋏򦂇򑊋򚖔񔓨򟍱򦏑򥋺񂛋񢥺򋪾򦫃򸒺򐶟񹧼򧶡򲆝񥚹򯢣򶊷򩳛򗴘򴦱򹸠񙬇򋡆񎬐򗟻񑩟񷣈񺔹񠧎񧸉"
U"򕭟򖝡񹔸񝭳򒺴񐲋񯺺򿺚򯟎򡄨򧋐򜰘򓯨򝯝񵁸򷐋򽿴񹇌򤻸򷄰񫻅񲹭򊍨򓗃񧑛򤵷񎰃񺿝򊰻񢲛񵑶򸯰򙟾񆵿񚲧񭌴񫧣򚯧񏺿򫈉򅣬򨻿񲊽񬊷򡟢񝝿򶛹񜟀򭔞򅂜򽻓񫥞򴯅򢷲񇤠񌸷򎁚򪪡񸊳񞩓񧮙򶗵񶗤񳓔񿹬򣓻򞁍񟴝񅙙򿗰򗠣񏩅򫘣򠄊񏲍񯫮򖨚񞵂򐹹򿅭򉸏򩺡񆞦򡕐񏵺򦣶򴲋񱊧򒛧򔊶򵗦򤡜򖸨򞯯񝌖񴈸񽛥񊎨򶐖򬣋򂖺񽇳񖄄񥍭򏕀񽙤򍁵񣫝񠐚񝂀򐜷򾥛򪝧򛟶򌆦񸡺񛎠򟑔񞃢򤣡񝎤񡨡򋗙񶳢񈀨񩂩񗯽񢱹񅢞򞫄񷤖򅘅񇇔񞯬񶷃񕗧񮤚򞅧򣳜񑡞򜐵򛼨򴽄򎹆򪼍򎭙򞻏񨮰񝏿򽀆򨹎򈌚򫾼򯘰񈹗񭎯򿴔񆱮򾱂񉕝񇹀񏡿򫔸򐘨񟛟򃷚񽜵򓝠򽢘񆦽򑫲򏗚񆷓򶅞񛋈򛐮񿜇򙽄򣣇񼺞", 65024);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[128];
        l0.apply(x,z0,true);
        float z1[128];
        l1.apply(z0,z1,true);
        float z2[128];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const pressingModel pressing;
}
namespace tl::press {
constexpr int endingDim=120;
inline void timedFeatures(const Situation&info,const Field&s,const V*prev,int age,int sign,int left,float *x){
info.features(s,prev,age,sign,x);
int t=clip(left,0,100);
x[104]=t/50.f-1;
x[105]=clip(t-22,-10,20)/14.f;
x[106]=t<14;
x[107]=t<25;
x[108]=t<40;
x[109]=t+age<38;
x[110]=min(age+t,75)/37.5f-1;
x[111]=clip(t-clip(info.b,0,22)-s.b.p.x/800,-12,24)/12.f;
}
}
namespace tl {
struct countdownModel {
    Linear<176,128> l0;
    Linear<128,128> l1;
    Linear<128,128> l2;
    Linear<128,64> l3;
    countdownModel(){
        Unpack b(
U"񔩕񌘱򆌠򳧜񹳭񜹵򎝁򧎩񄇐򂄐񡂈񐡄񈐡񄨒򊔱񥉸񐥌񩔩񤩘򒥔񩒩񔩔򪖵񵪜򚵵񭚹򖭤򫖹񶌜򚶖񱛌񘱥񌘭򆈠򂵴񱚻򘭜򫖹񶋜򚵴񭚹񔩔򪔵񥊘򒥔񩒩񔩔񪔭񥊘򊔑񥊘򒥔񩒩񔩔򊔑񡊈񐡄񈐡񄈐򂄐񡂈񎜹򧎨򳧜񹳭񜱥񌘱񥕾񯅦񾹰񠱍񟻎񜓪򧸘񧥴򿔽򗏯񍢏򷈆򱐄򿄊򥽯򿠌򴔂񻎑񉩿񭜻򯏄񿅨񥭓񑄩񞸮񦲬񔓞򻻾񑎃򁼪񓿕򰕪񧃣񹴙򷿁򹄟񟽁񁟝򓿡򚑓񮧇򄨇򹾹񉷖񋯭򪷋񯠻򯾄񏖢񺞼򿆗򻎽򽯉򈟇򏅅񥊅񾿏򾬜񓼘񛾼񓽙򷿰򄙺򾍒򺏳򷬟򯴋򟢝񿭼򈧓򷌐򽰋񿧗񟎾򍙧񺐀򞁎򫟃򼼡򗿿򗑖񿕏񉗿򯼆񒐀񟶽򷶝򵀀򄧣򯹄򏰖򿬰񿹶񖤕򁳗򼑑񷇨򢝧򮝵񉾛򧛲񓳿򻭶򏲏񵘭򄹅񌓛񌿧񉵪򞸬񬾨򳅈񯧟򶻍򯿧񵢣񷅅񮉾񎵾򾊌񿿕򐢟򾖌񤒏򳫘񑫶򽩒򿿮򿫒򳟰򾺗򥞝򻗈򷹭򱑝񍽰񫺷򨟝򄑆񏴈򆯤򾙒򟽉򦱗򟌉񂉴񼋳񑏛򈿡񈫰񸎃򭀉򿹰񌳶򫼋򟋣򯩣򩀋񢘢򓿸񓼁򕋹򟰉򮙫񼠂򾃒򺅍򿄠񗴑򟢨򳌉򤓻򿨉򴒛񼿴򄻮򺆗񃾣򶈰򾸇񨥰򏺄񧖀򗷂򎿙񺯰򇟢򢟕򜵶񧤝򯶝񟬁򷯖򇇲񼢏򾻾񷤙򸰊񝭆򖺇򲿍񷱴񊉞򿂍򶉾򺿰񢝣򻟶򢕋򹽽񈺶򯦽񞇳򛞓񷳵򢢘򫀅򢠄񶸄򸡘񿀨񾣷񭨧򃷩񢜲򯾺񓧁񫵬򏩧񳄨񬿢򝱗񟼁򦢫򗷎񌓺񯮻񈧝򾳬񰯷򹏴񢑭򮁫򅿋򧘃򫝵򼆓񇷫򇲃򷺰񯯮򕺩񋦗򟸁򢭶񳀄򶥚򟓈񋵬񓗟񟷹򛥩񓱧򅞵򂻧򒝂񯮟򪆑񾷅򣰸񏲏򓹁򟷱򔯵񏸮򓣈򮻤򸴵񸽀񒬿񋢾򭞗񡟚򯖑򣟵򿤌񅼙򸯿񸶣򣿇򢻁񞻱򖯵񏸷򡸓򝷟򋺜򮅼򜥵򢞕򿐽򆶰򮌆򠖋񬑸򥿷񾱵򢿝򂯷򚀈򟞛򺗥򄳇򿐊񒇂񱰰򗿉񼯵򾆄򎎅񷯃񴓴񽗫򰯙򹯽򰬥򹜈򿱼򿃽򦵉򍾇򬬊񌊏񴊶򜀆򩶑򿄋򯸤񬄃򏨟򭽝򾏐򽊷򬷾򬏾򘗜򰎫񉺒񿰾񯮃򣗤񯃹򹾋񫱃򟯷򶷆򻼃򠀋򉟧򩅥򯮄򥾛򆉣񼧄򝀈򐹀񛾩򰘤򃣆񪿃򿄩򸸌񟩽򭽯񁫛򟺙񺻵򟲫򷎍򝗯򃣧񷀅򗂼򁿥򂹟򤀂򄿏򳐀񯮹򸵩񿸼򯿆򽽼򩲈񗸑򦣈񥡴򗆇򮌵񶅼񝊼򡙫򓿁񾫘򮼇򰾏򳞛򰟾򿫯񞿳򮎙򻰁򝱻"
U"񿶤򛗬񿋻񟸺񯹣򵽝򅹭򽗌򽗽񢰁򷅺񗷽񞥾򷇌񚷔򡝣򷝱򅹿򨶛񍾧򥾩򂾶񲅧񘷘񖈽򺠃񜖡򹲬񉊴򹶓򛿫񿸽񋾻򇸷򦰖򗇂򮘇񌋦񠞥񾪵򕾛򣞽򾸅򷸋򶯫򸷜򼹍򆪇򻡊񲏼񃷟򄡻򜔙񰀁򂾱򳎁񾔄񫤜񮽽񽳧񕂄򉖮򖑚򬙓񮁪򁰠񒸷񤜏񾌽򪠑񳈠񩚠񲁒񶛡򅬯򎦃񘸻񥳝򑕌򨶀򃆯񧋙򎈺򫹳򨸎򠥸򋅕򶩷򡻮򈉊򪆰񴞒򦩞񧵷񍼸򐾓򇹈򥫷񁔄򠖍񱸇򀚘񠄫򥣎񅎨񰨮򊠵򉒁򢹘򸀔򊂻򪌯񂆐񲄇񨪬񴉆񀭉򉀢񚴦񕙗񾩱򵍯򐿖򧦯򎊵򢓰񌤹񊷻򋯵򨸳񑦯񀲐򎠗򶝐򔲴񹙴򊷋񢯃񧻯񽡂򹗲񽫌򶟃񱨙򟾤񞹀򃧢񨵘񵉌񿆬򇎺񑼻򾦤񴞪򲦤񓀲񸷨򫾇򿈂񘈲򘲿񆋬򀚭񵢬򅺐򔥜򛌶򚪭񸔿񰢚񉅘񤢱򺈲񮖟񣫢򠈞񀖀񒢣򉒑񖜓񺾓񽛁񂵼񱆞򪠚񁔂񃳀񖍕񤒬򔉥񩎟񅡪򓷤򁁜񑘛񲉰񈮁򌂡񋄌񃑍񘣯񳽢򼶚񘒎򳣸򌽠񓥖򣈿񀬆򮀞򻈗򰅹񟦈򑗲򗰊򘝀񯭶񌈐񳂋񄐀򨦭񌘐񀐙񀉔񄈰񀀭񘱅񊏤񂄬񖄄񸐆񀀀񀀀񐀌񀘒񧺝񥰨򏧈񉘋񑤔񠮮񆠽񪨄񚔼񺨷򬕇򝙞򁌚򔧐򟕆񼻐񏘲򠶴򏃟񰙜򦽉񾞶񘢡򝔻񗜐򦪸򟰼򚩷񝄂񧨨񚀳򜵿񘴨񐩎񬒭򵴠򉯏򜧕򏮽򴊙񓁢򮊞񵂩񖷨񐕎񌨱򙔶񄾤򄠋񉴸񄉡񽌉񼭞򵍊򻧎򬤠񨤲򜠻򋊌򜢤򢻽񚤟񉝸򜉋񆌁񋩦򥠎񴙗񃀁񠒇񉔀򅄌񉀀񌕑򾙪򗘝򇉭񃏍񉀘񥣛񌐰񆀈񀋦񰄿򢢾񀮺񀉐񥁛񁜩񹡈򃂮񢉕񡣆񬊽񤰥񐠤򄆞򐠛񀀈񂔈񀄴򤂐񀁆񀐁񌈀򆀈򁂈񐠂񀀀񄠐񀀈񀈐򀀉񜑣򒏰񫭛򗲈򟀤򻙮򿵺񾤂񈡓񕍪򟺢񦥱򙎵񛼿񳩹򬹰򋚻򜇺򹖵򑯑򍆿򣹲񻩼򋶳򝛐񟒰񄨠򞞩񩊱򛆽񧐷򒨲򘽊񩭀򊝖򙽵񪙷񝗽򃷮񾔁򧸉򮳛񋓧򜯿񁩳򉖹񮉉񶸒񶕂򥕳񻳺򭍝򾉌򐱙񁮘񇂆򡷋򲥸񄴢򾄪򨴒򉑠򂒑򤨁񝕩򹘹򤋎򪉎򞊘򤊚񑁚򰓷񓉼񒂗񓙃񧏜򨶦򥽎򴦚򬵬񣄮򁏛򫍢򗣮򵑧񛀩򲳵򆤶񽮰򜵐򖪠񳂄񖟁򘵀񕺘񼢗񚌔򀕓񷓲񵃳񅜔񙑛򎨅򌢼򑹽񘖐򝜟񡩈񅡙򞑫񖗂򘂯񘀤񄵎򊚌򫞜򔜮񍧇񐩈񺁡񓈂򀣈񀀄񈸐񄆀񕝒񺁞񪣊񑂍񀁜򰧶򢕐"
U"򔐫񕗔񅜑򀄈񐲧򤀔񥽥񆈀񶓀񃀣򑈮򝜜򀡎񨈉򤆚򈷉񥊄򔈺񣡈񁂀񑜂񀋂򘈭򋴨񄘘򕈲򀪌񉜀򁂔򒻂񠈄񐂍񐡄񏄀񀤆񁀤񀘰񀈡񀄄񀀀񀀀񀀁񂀀񀀌򀠈񁄃򆌍򥵖񱣹񄓏񑸆򕂪򀪢򽡉񰷾񖂪򈴱򃵞񗝗񤩋񂦠񂓶򆩇񔑧򒚤򶅟򍊨񷎇򺵭򞕓񳒼񴚮񦡡񮚶񨖕񵑫񞲜񑕖񘸮񴺕񩖃񗦅񟣉򏑐򄚪񪫶򉅯񈐰򒙢񄄜򄣘򑀦򒳒򹨔񓦄򳕳򀘴򅦊񍜘򤖌񰈘񋈪񱌧򚚳򄱪񄙰򔉌򽖪񃹑򄨵񘠈򒀻򞷔򩺮񺡻񒁜򲺐򦱽򕕴򂔲񦜪񷁬򕨖񺓆򓐌򦉎򁿫񽪔񻑰񠑙񉕀񨵈򂕱򩤵򎫍񧔩򭓦񝡢򰱀򑔴񣱋񝅧񊋕񬟏񛑊򜀴񕐅񅪀񥰩񁁐񬬲񓁃񱕒򒲦򑘎򩪐񐁂񊖘񋈬񡅊񠔔򈨕񸒧򈐺򍢴򼍮򈰨򄘍񗈋񫑕񸵫򅢈򜘌򅻓񯘋񢰗񰊝񒤙񢪢򕁣񄴰񅕵񇋓񖞄򒞢񘁄򈗌򙪸񑁢񔄿񂐲񘅕񤊎񠩕񜍄򍘒򰆳񂮛񠄅򂀊񘓴񀑜򰡮񈁢򱡖񀵰񈜀񂋦񄈐񀈀񀁆񨉄򀐩񄆄򂑪񌔌񲺆򹀽񟗥򭔹򭑌򶦢򨝞򋖟񮘚򄘈򚵁񊥆񦪪񇐀񙙲񰓆񐳕򬙉񥥑񐤯񛫗򅶾񃦅񖪢񖖒񌙚򧜸񉣒򄀚񻴯򆌝񹓖񻇌򍫮򕇔򙋌򁁺񠊧򅂪򝮨񁃞򅼪򐩸򨮬񢪆򑇭񐒔򢃧񊋄񽠦񴢸򵢑񈰬򡨽񖓌񖀮񴲪񆩠񔘞򑬒򢡦񰔉񣋉񨷬񪦛񼋑򴤖򒢿񃒦񤬺񈻎򈑊񔒑񘙐򶃟򳳀񄸝񀉩񢧃񆒾񘻪򀳟򥦠񫝢򒚮򞨶򖢣򤪵򎖚񇷚񇟲򨸖񱪻񀀮񬰌񤙡񨕤񈑜񀠀񡔄񰓈򁇝򄌐򀑊񀂄񄖞񬁄񆐀񁆀򢰜񀀄򀒬񦀨񤮉򆡐񨪠񨭠񍍤򌴉򁄌򑁄񾼝򹼎񄥝񱑮񄨦񋑇񎲓񔘜񐒫򺃺򛡙򖀮񡣐񴃼򀬙񋐘򋖻񢓛򩕡񔻚񽥓򳶜񍀮򈱲򟁸򹌒򦫖񪠜򜊂򉂈񠆧򁠸򂁤񢠦񘍛񪒼򆊰񕕸񠕧򀘱򬌴񆢘򁂘򂄐񀐁񄀐񂐉򅲨򉁾񘦀򫑇񍚃򳀆򹣻򺵶򸎭򎙶򕓒򌯔򫮤񥞷򜴄񭩼񈊲񀼟񅃷񤭛򚑃򜯓񃃦򽅵򛻜򣯛񹚪򊱾񊳧񇠎񿑮񂫈񵟩񦏼򢋖񻅜򘵽񯚋򕿴򩽠򾵂񿇪񾷢񘹷򄔬񷧍񭔠񸝤򁧲񎭩񼛓񱃈򌜣񌥅򖖼񴩫򝛒񭜪񦔸򑞧򑋬񴹛񚰳񋋵򔖌򹝑񮣂񛊝񈱟񍛭񠥐򡙠򕺦񂓃񘶪򕗥񩔭񶫙򣻷򱈁񽽔񌌵񵂼񚘛򎥑񝇑񋌘񣽨򖙢򲺷򧏈򏀫򶎿򓏧񳍷򲛬"
U"򅜺񭀐򕨢񢃼򡝨򴠮򄈏񆉤򵍮񻀦񏼛񯽼򨄁񉆴򅊳򍶞񑃊򜹦񴰑򄄪񃑧񆁭񎘜򦡽񝔔򖫢򳤆򢆙񹁦񀁂񊨆򄖜򟐇򲙶򫺆񀄌񠘸򌯎񛵰񗪍񣁙򓋠񡋭񛚍񘇜򓓌񑓓񰨴񩲆񩋪񛆖򠀑񍶄򩺥񅵊񳲬񦒭򹆑򋜝񮞲򉎃񜹐񻈶򔂮򘂪񟯔񤿝񴊑񴙜񙧜񥤹򖂃񋄨򕒙򧎏򤣶񖂜񑢳񆧬񁍂񢾮򠄌񈨦񑀮񼡒򵊵񣓊񐐆񄁝񡃕򋅘񜖒򁔓񥡊񂜧񥚺񋃱򿷸񜪏򓶁򌶿򰦎򮿫񰁡򠔜򊮛򚗖񴼓򞼷򀤒򺚡񛪰򉯇򯸀򈎱򑣧򧖨򜖯񦠀򄯵񕿝񰆴򖺋񼑲񫶢񓚮񥷏򭴾񭒙񖣅񋢵񭭦򤏷򮯹򊗫񵏦񎹶򔅩򦸁򱬏񩙭򬱁񨧙񪍓񘐄򜴒򧥙򰘹񱂾񇜏򵮴񠒺򖊂񀏍񿵊򫌎񘻮򢊜񬝺򰙙񁔬񊛨򃙨򁋫򋁙򇜲򊏚򘡌񹥲򈈊򲵁񓇸򂻟򶭈򑉟񩚐򚂖򶯲񡎼񒇶񲭫񒽛򁾹񕩶񴪀򹤄򌐑񒇎񉆈򒈞񚹻񉧤񮢡񟌑򆙻񋅀񁁢򆜻򣂔򰌖񅕁񖆔򍑤񢁌򾔓񹐟򥰶򈔚򍀸񒰭񖆆񐀔񘐮񒠊񕋎񄂁򧏃񫔪񚈹򔁶򧿈򱟂򱮽򓼔񩪸񯭧񬺟򝚗񝆻񨵍񽞗򶡵򡜉򪢷򙾅񁨜򮫀򬋚򛕍񹆚򰽈񏀿񡋁򬚫򞘼򔃽򴺴񍱅񦺜񬂾򝆕񮲔򍓲񒏒򌗌򚕓򇌙򲓂򧓭򀋒񲵨򱵄򆁋񱼧򰞜򦖙񙥇򄭟񢎜򉦢򞂺񂩍򑓡񜞢񼩗򞚲򂎲򤖿񌵝򈬈򤆐񂁂򄾊񢺦򕂋񔘒񰠓񘐌򡫬񄈁񏗶񩝌񑌴򈥍񔕎񾌊񐠌򔕒񚺳򁬜򘊧񀢀񔆌񘁇񄔁񰁧񑚪񰒇񓐬񈈊򵲐񌠑񆈁񄂨񀀤񀀃񆤀񂩨񤈈񀁈񠀦񀠂򠈜񀀂񈀀񀀀񈄠񄂀񂠠񀀁򃏓񺫏򸾞򱿑򴁭񕐭񳊄񿕲񭘕񬫽񾲲񋃔񺕰񘴔򐝰򊯷򣠭򫄵򵩽񿴂񤟉򇺈񏻕񛖐񼯲򞍹񁳻񗂱񙢞򭁽򏨜򝝛򘓜򌼋򶀓򋐤򯜵򒭩񉨒񗉫򨅁򋨎򙋯򐥁򉊁񂨔򍮣񯍧񌮽򈖓񀑐򒳽򣎤򩣑񳗔񙦪񕨶񄋄񈆁򃰕񡆑񽂨򝐬򺇭򷶦񢖱򅞝򗁰򉡥񮬠򕍪񥑹򎠇񣰡򵢱񬰽򥃳򜿢򩻺򕱵񲬔񊥑񝪴򐗌򫨇񢵾񇶣򫁕򆚚򺂋񺱠򬷊򳕃񪔽񩂳򄗡򼏎򜜔򟗇򳯴򥗭򵖕򻖡򇵔򷼇򍞛񦕛񤊰򒘼򞗯񃍄򍑦񴑖񂲚񾱓򧇺񖞤򑎁񢹂񝉰򺳉򗟟񆂊񁖦򜨿񠊍򉰼򫆡򕇗򜬼򛈒򺙂񜬧񘞸񚓖񊪄򕾤򸛝񸤤򝉅򼶓򬹄񵁙򱺠񬼮򊨧򞥾񵑢򬦽񬃂"
U"񯊀򒔶񪬶򤁣򞓝򥋔񊣱򜱌򁋭򚘰񏌉񢰮񪯤񈕈򒊰񆫢򷼽򇚻򒫞񠩥򼚮򂺎򿉩񱐈񀼬񠠜򨴜򵣡񇘺򢁂񃗆񈂽񂩴񯸽񊡀򈄐񧆸򬂾񍁜򨣝񿋴񴙥򝢣񩧨񍞛񦚁񪿡񩽗񗂲񪭛򿋶񾗩񳎙򰽸򃪇򜻇񶣥򼴆򻞅񝯎򉔞򇼙򻙈򛻿򶵼񰚴񹔁񮼤񳥥񜎿򢑹񅏔񤋷񾡯񦟅񷸭񺰱񼃼񞉂򥴛񓲰򧄸򿍪򵻅򤟑򝟗򴀎񀀀񀀀񀀀񀀀񉂀񀀐񀀠񀀄񀀀񀀀񀀀򀄨񠀄񀀀񀀀񀀀񀀀񀀀񀂄񐒳򊊟񨣔񌬰񃒄񜈔򠀐񠂤񄈨񁣖񁦽񻮸񦓹񩦄񬸜򣋍񀬙򒅬񁝌񠱯򞀯񢀸򐓱񢱈񀘠򀄈򊃌񉕑񻀖񂌄򌣀񁆈񁡀򝘲񵂉񀠁񍆀񰉏񀌀񂋆񙀃񮈅񀀁񹨖򀀩񄈀򀫭򀄈񀂄򀡈񌉝򜭎򺢢񘮶򕇋񭔄򔹏񂻱򜧨񄔪񁩙񄉑񷓓򫙁񡥺򳚮񠳕񨱨񟍊񤃊񭡘򁳎񱚐񿸾񖓿񙩼򸬧񱄭򀍃񁵖򆳗񮘷񠆟񤬢򡙮򴀕񐂬򕑊񵰋񖣬򎘋񮐹򰡃񡈠򞞎񅍨򕌾򹊛񒺳񧁴񫫨񈑐񀈁񚸶򀀶񈦅񘠨򄰾򣣍񚨰񇖱񲪖򌦙򶁁񭉕򒣴򲀁񡜹񁓘򞴠򡴩򶲷򫤽򪌬򄆂񱫝򞱽񋶄񌈁񠁤񋕶򦖌򽛒򉊐򤺥򆱂򆛟򚫁񅋚񺄰񭰖񨶉򓚷򕼵򈝐񶃇򎍜򒂨򃖓񍮑񸓗򘠞񪂤񅄴񚣈򲦶򲥉񠒭񍁆򋞲򀘠񰐦򄘞򆞌򁃒򛰬򤋖򛨧򃿰񽣫򙐥򮋝񓜾񴾳򲎻򧱳񾍲򬻋񙅯񾲁񸟶񹇝򠕾񎎰񯴲򚪅񿠁򗌽񞒁񫷨򻀁񊼃񴖃򶧷񸹙񍇯򜿵򴛠񇝕񺮩򧽟񳢞򭁖񻨖򲔫򍬄򼵤򏅀򝱷񝟐򌴲򣦖򻐿򺵚񙅀񾓅񝧳񳄽񅸹򃒖񂪙򰩺񔹓񺥃򅞟񒬩񠑆򉢠񊘱򆌠򢄘񰀊񐱤񈘱򆈛򣕜򑡴򲣖񚟃񔻅񩐒񕑞򍫒񛺛򻙘򭉖񬵴񁈬򐍰򃈞򚐛򎑑򖆞򸜸򢫇򂫁񒥿򂃿񲭲򰔾򌨲񍙙񲰔򽑴򪴐򮘕񻖦򬂆񎒿򤇥񸦽򺻆񒃴򌥚򨪕򚬮򤍒񀐩񟤙񋒎񨔔񡇚򁳫񢬚򳢂񇫳񕩫񣒤򀀈񂂪񈲁񄃦򬉈񐎒򆌼񀠒񙓎򵡸򋕠򄖠񒸄򅄔񄂪򒠕򀁰񉣱񾸛񕍊򈸵񂙒򂲩񂯒򓓗񯏄񄮩񩠊񏀘򍜋򈢉񈘂򫂌񙢛񣂮񕷂򪢜񕒘񁑨񐲲򆈑񺛟񀕒񂄙񔂄񄊑񋂀񈂡򈀐򦡍񦖐񹙆񀀈񠈔񀤆񡂅񁜨򐑊񮧚񟗪򻃪񄶿򱛿򢳻򽫤򐜘򳘄򔥯񨱜򴈉񵡒򆱅񫽬򟉶򍗎򛮌񮶥򊹿򍰠򪫜򫷃񀱟򶭜񱦣򡔺򷳚"
U"񩥓񶨐򦽉񼛭򚙾񻧜񑷏򬟞򦊅򗏄򨇨򵕞򕮦򂥙򍕜񅸾򞫌򒗕򫔤񨼵򖤼򕑝񍋆򖹙򎙛򂜌񴹹򫶞򨑷񜃱񱵰򉵖򍑝񴂳򑌒񩱔񴭍򸋘򑩤񛎼򊃭򞒡񴶜򡫉񋺖򙓟򆎹񔥤񐦅򖏛򩅛򳷉򔂁񝋸񠖣񑆠񜦁򏙭񂢬񽷅򍖤񬦐񽛋򹙆񍯤񜓕񯉷񪊌򈣛򝧰񧋼񝩪򡲨򫴢򬒘񪂈񍊵񄹌񚍏񻇔񼴸򛂵񘀃񰖕񤷙򬈀񕄒񢦥񘍍񲝗񼊤񙚮򽎭񨀸򘠫񀁢򐨐򊔟򑤊񔨲񸋢񍈒򎨺򖲌򷒈򇔶񚵶򐔬򹔹򵳞򡆮򔏙򃖮򒞪򍣣񼬙򗘃񧩂񣀷񿭸񼞯򹿯򟱄򲂢񽙢񌯃򭍃򯻙񅊯򑗅񌇋񁣚񑝇򧝹񯴭񦋍񙵮򆟰񟉅򩫸񆜰򑹴򥧣򱚺򸓑񡅚񚄎򩕹򦒙򍄴񋱑񻋔򵽘񦡏񍰹򒍕񈁀򂈘񀆬򀱨񀀻񆚩򐁭򨆒񊋘򇓛񞘐񖨘񩘖򕤮򍆉򌝟򨚼񌩎򜶡񯁒񍑈򬖴񰊇򥂏򲪊񵘲򓄦򵐙򏇜񇢔򦀥򐩍񏈪񨋞񎣏򓵗򅆓񗪿񜸄򵲿񰟝򥛹򓸝򪬭񖅑񆠐񠁲񂊪񈐠񥇆񀿑񬗖񐉝񂒘񺠜񻔞񈺬򤖂򌈉񈀡񄈄򩐽򊀈񦨅񄀒񍦉򖛬񠥏񁅼񾴩򯭝򈼸򛀪񻇓򻸤񙟟򤴢񩲠񓗭񴙝񪰁񐿁򇑖񿤖񾛚򎮵񥣚񢵢򝼣񪵠񫧅򹏝򸳰񲨍񪩌񀬲񸃼򅴦򳗫򮢖񰺃񩁎񃌴򛧃򢚛񐣚񨥅񵝞򭬅򟵺򒣪򌂉񱑆񳚩񩃥򑳽񡀆򎜹򔊝񰦸񟏜񇍤򢳖񥡫񜠢򏔖񐕶񴊗򁗛񢫉񥄴򰳈񻨧񷠺򩌽񛂗򒩆򎩨򃜷򏧣򃬑񚱵񌩚򅍪񓭞򤩷񦩌񚩉򹫯򚝦򜩯򖺌񏉅򑨝򦥘񂠨񘅗򽳐򕻠񡺟񫨟򄙘򜽗򃭟񊫋򲞁򺠾񢨩񏪉򆄠񗒬򥡭񈊼򚱌񩫫񑕙񮕸򥭒񰹀񣃌񗒭񭶲񐠂񄈀񄑘񂢀񄮃񌪑񱜊񍁥򨢢򐮮򪩆񳉤򌻋򑵼񺾱񞕧򗤏򥓍񺤠򊑗񻶖񩋑񖜤񡹷򰚂򝁼򨹟򝕮񟯳򹗘򔯗򄆵򢱅񗖾񿎪򶃀񥔪򦓢񾕨񧙼򅼯񩋐񤨣򥙫򗝢򺗇򎤾񐅷򽈂򩔡񸗤򤓸񡑇򅊛񥅈񂲛򌫍򚞥򍑶񝅥񠝖򬮘򌹟񺰢򜩚񅰀񀱖񹦾񊜯򛧝򥴮񶹷񁓈򌨡񪀞񁁚򈁤񓀭򋎈񽅪񊠴򊂊񑤺򇑝򍜖񽟞񈭚򉘉򔵳򵒛񨈅񅉈򭐷񀱪񵔗򌎠򂀪񺒦򴡸񆪮񚹬񱧩򑩕򊏝򔆬򍜱񘣴򡕥򥫭񠄄񄈔񈀽񹑆񊀬񨴌񣄄򀄎򌀪򧥱񂌘򤀺񀳐񀈢򵰯񌢺򵖷򢡐񙏫񃤺򁍎򘉻񅩁񰵺񍛫񚗇񳪒񡩰񔷫򧳷񸝒񸡓򀁼"
U"򧎡򺝀򱬋򡗂򦯹򀊚򻰒񎁰񁖒񻀴񭢬򛒁򙛂񯕪񅲎񈊉񊚁򅭫򎷎򀣁򵵎񙄓񖘮򂘐񓰍򈦱򑀢񂪩񉪡񔺷񣍌򝞨񢈔񑝳򬃎򁈘򀀎񈒥򠊔򞥚񪄎򺒞񥢒񬚊򍐖򘛃񆇀񖉇񕉞񡇤񀙘񥊈񔒡񔿫򻰠񙣄񽀿񳸽񰤢񭬑񢐉򥤘񡓧򴬏񖤆򚺤򗑳񰇨񚍖򁣐񚛂򅐏򁒊򔩋񨄘򪢔񨰄򄍔񀂀񠂄񕠂񅉌򁀊񊠠򈌑񅄀򙔬򶉟񢲴򂀈񃈬񬀔򀌐򀀘񰹒򂉢򡔢񮢺򾵸񏂣򷢣񛃌򭩥񕎱񉐇򔕞񱁓񺙸򦺮񖫓򂡲򗘀񋝴񺛽񌟔򪱦񦂑񴭴򺴭򯍃򾣼򻮩񦪴򐣟񩬪񖚦񺔩򘦞񊘂򥜝򒾱񒮸񅞨򗚽򵽐񤢝򖝛񜽣񦙘򘄙񪩵񨧇񗃟򄿈򕚼񶛑򕈀񴚋񈹁񢕾񆫘򪰾񋊪񪈖򍵒񅴥񔺢񴴫񆕣񊥂񸠼񃉂񲴽򷚯񌺠񒺍򏔗񠟰򾔮򐯢񐁳񷐉򉣯񟃕񐶠򜵎򶏻񸖩񏽳񖸽񉣓񞧛򟠳򌌽򫉿񎙺񩴭񢩱򭅀򮱛򁄕񁲖򟀙򗝉񙗬񕙭򖨕򹸟񊺾򫶏򚹛񥒶񑌈񅒔򞤤򙑸򮄘򩞓򸊯񪢐񎸣񽒤򌘊񀀁񀈄򐥻򫥵񑅆򗋤񰂯񴰏񐴩򟕨񅖚򛏠񚏿򔪅񸹤񓕇򋙴򦵅򩃟򬍊򁵲񾵄򽫙򕙁򗹽񷟄򯀠񂚃񩢤񳗗񚰏񹌺򍟭򿃻񧒼򮋢񻆖񡑞򀧺񧊎񿱨򪮤򥽺񥉾񄶟񸞺񭷐򐝺񣀭񔺦񃒖򪝝񨡵񮨈򳊼񽙳򲢲񒃈򹸘򍔾򆞾񌄫񰚦񭒥񨬌򕉗񪽞򚣗񎝈񟛶񃧊񋆮񸩣񠆐򝠔򐉤񣆖򙚂񠕐򓈛򁜘򀗟񰪌򢭺򁖔򯑚񱘨򐍃񕱨򔈚򪓅򚡬񺆫񃠫񧣘񀙬򺉞񠆕񫅠򪫉񁣔񃱓񠟥񬪦򅘒򰅵񄈠񫢑񌑀񈈊񦐅򅋗񀠀򗎡񮈤񤒄񂈁񊈄񐀊񡂈񐈢򀀠񄀨񁐒񀺱򈇒򪂡񽀔񼴽񠞷򓈸򔵔񇰏򔞒򤿺򒒜򫡘񰋳񠔐񒟫򘬟񥳶񩾃񅝻򗂀񺨂񸾷򷝓򟞿񟚭񏩡򈃽񈅩񹝎񇺝񓫮򞓁񛉝񨜍񢺈򶃀򂻧򒸧񝍸򙍃񯩥񪞀񍽪񌲓񠓛񨠠񚄸񁎠񩈴򽅖񸰳򣮶񵶡񎭵򸰍򹅞񱀐񔔖񴃀򒠕򮹗񰒩񗜦񂡁񄀰򁓔򆈈򸃎񈀘񆄍񔄂񠄄񀠈񢘜񂫠񐓤򊄒񔚆򀋪񮄅򐂒񑂂񔇂񬦄򐒻񜡄񅐈򀂈񢁈񸘰񡭅񕄘񵙞򀋩񄘐򂄩񡣄񀀀񀒘񁀍񘰂񀁁򀀐񅅄񁘀񄂄񂄈񀀀񀀀򈀨񀀈񂀀񄅅񛙮񼀬򖴦򁏻񇭙򭊮񎣅񁩫񻴉񙘢򊑎񓮟񗈼񌶟򭧨񋹊񻄣񇘢򩓶򫳬򭶝򒩤񫄳񗹀񆣌򇶄򝊧򕥴򅵭"
U"񰧛򍼶񾥆򕡔񻖪򐶯򊨼񼲲񘯖񢵪򨭢򉮛񴽬񽚂񀒁򎜫񂧉򑧰򙂖񙘩񂰓񎘬񮤜򦺃񔓅򠩟򩄏񦒢򀉰񂂻񑢰򜋸򌱑񉢞򘿒򫽆򐧬񡎗򫌐򓝏񑆸򌠲񢅰򉥲񍵖򍤚񩖯񴐘񷢯񙙠񏿄򅵝򰣀񥨳񦅑򶃅򤶐񅛭񭪦񭑒񸥘򂥛񄝍򔮍򀜵򘶹񿞨򓏝񳟚򣘵񧂟򗙑񔗟񹴺񆻄񥠵򒤝񧎱񝄳򍚭񒌻򄂽򥨺򡐲򗠏򘬌򩔝򆈒񠢆򉔽񪐚񲤶򒂌񽡛񚅢񲪊񔤬򦍎򙐕񬱘񯓬񏵊򆚛񍜘򢟧򙤊񵧇򸕘򈾃񚱆򯑷񔆣򭋌򖚽񥚸򀖯񞼰򬽚񿂏񉲋񑱒򯶠񔩢򚷗򷎼򪮠򞨏񵪲񌹙򴡟򲵰򅴺򥤕񀵄񡙖򠆍񚁀򊦴񁪪򉹈򄀊񙐵򅊯񞦋򋀔񱣎񀰦򓆯񨮄򞰛򔀌򸣒򫮂򬏙򊚂򖅑񆊂򾚛񊇗񕫁񽴕򝨹򝑲򚧖򎵣򁜭򭹢򋻂򥘆񃥤񑓐򎅝񴪂򄪣񷨑򜔗񺵨򬪯򘚽򍘞򙅬򿩁򅲑񽀪񲹰񲉔򬚡򗼯񧫃򭿍򁓱򜥰񨡐񨮳񋮂򫪎񐴰򍴐񰓬񉫊򉝫񐴋񦌶򟕬񐐃񵽒񣁮򈐡񃪉񒊖񀀊򈻰񕵼򈺥񕬨򠷎򰠨򴺢򇉟񩥇񰁐򋩓򊮒򆲝񺑓񲮝򝢰򩒷򑺨򈤔򆙓񔛔򍴢򉣇򪞊񗁗򭸑򄘴񌇏񴋿򅓾򧪮񓊄򉹢򂲍򊷤񹚙񒄻񫍹񌍈򕆡򃯏񳒚򸺨򚞓񑪶򙡚򆠔񢀖򅶰񆫤񂐲񨧑񮩓񑕚񣤃򗱳񹵌򑑢񲀒񌸠򠇁򞔿񄄵򞎞򈵛񘌐򅲕񓈲򒹶񅉒񮖐򛛡򷎾񩌡񍘜򗘵񴶙񀄻򉹪򶓼򊥑񛪠򅫜򚼷򡦹񓜜򢌙񘼈񡴹򕴬񃔩򘴴񺑞򖡽񻎹񠵨񝋨򒈔񢯢򝺘񚮊򒐪񘢷򧆎񠊤򝔛񥁭򏋎򄒪򠥏򓡓񏎗񎩏񦮵񁂭򪡔񙂄񈈡񂔨񘥳򁐬񏐕񂠳򎣢򷓰񫕸򴯱򮲫򬇂򣓘򪏊򱭣򇚃򣐹񘽑񰱏񁕖񆴛񛐧񨟔񶇎򬙷򧛥񯃭򋎒򒞞򲉰򭆪񆢕򟾸񣏡򎳹򵍥񔧉񣔮򌑉򪌠񸃇򧔴򭺦򷭶򻫦򗄩񍧏񬥉򧨐򏢆򢖳񢅕񺮲򺉗񵋐񈭢򆥀򒐢񚡈񞨇򸬜򗉙񭒭񒖈񁅄򏨺򂥈񃬤񃕩򃬰򔅓򈧏񡚪򃎅򃚐򅣖񼜜񮱡񊝌񙖮򳎣񡬖򊒑񼑯񡬗򿅂򯦧񥅒񧹋򹙄򨇀򧶳񴘿񇮪򆧯򟢇񍡩񝛔򛘴򋲕񮥐򏷬򖳺񺒂򋆥򀢨򧚙򦹥񶅯񦔌򻢷򉐛򌀋񲚣񫿤񲠹񱚱񵶵񠣀񢺾񻌴񹚩򑶝񫌝񶵡񒛪񁫚񘚼񂥤򠀠񒢪񆊩񚫍򟦪򋆶򾳪򐖑񥉈򼐈򋼺񭭮񧧑񛲕񦜟񹭉񌁇񍍪񋛓񏩣񶘁򍑝򦫺"
U"񥕷򍝽򖿝򰎐򱮠򾪊񚒓򸉫򍌇񟙲񧻖򡗡򕕈򖟚񺼌򚝧򘮒񸛟򜽲񽞫񞷍񰍵񫚜򮇼񓄆񉔣񔅈򻥼򼅞񣮂򜩓񝔺񨫉񈺆񴌳򥎏񧒓񍶵򕻷񳎂򴛟񤨲򜾭񊨰򆈷򜨒񑎙򮚔򎂜񄛀񘲠򍖽򣐣񗐙񧌙򔧿񒥥񇮡񄐉򠔥񽟙򵊎򎫑򅨛񧪯򸡀񈚗񞙃񮀝򄴦񏸼񍎕񣓮񄆖񁱡򒰟񅄏񦝬򕓖񴩛񁍄򒠼񵓓񔀌񰦎񗕄򔼋򥱱񂔄񲃮򌂜񀡂񬌭񸱩񔔖򔣅񈂣񅃈񙂍񀮔񨨤񤈔񅀤񑢺񆦔񥁠򱃸򃃎򡵀򥦰񪨘򲉴񉻤򜼝񁦬򮁮񱹚񷂶񥓐񅕥񡦊򀇂򮗱񨔥򀶰򮕬򎚱򨉭񖐶򐒐񧢟񘁚񧌑񘱍񂉜񳕍񤦵򸻋񉑡񅩔򅀉񨠵񍈂򢂙򏂘򭌭򒠎񖜦񑡺򠐖񚮋񲘫򡈜򀀈񀰣񀈒򠂕򈹪񀑕񔤌񁠔񟣌񵜿񗞋񞡋񠦯񐐔񋆢򍚞񂑘񌶺񓙍񅊩񩛖񮄾򈨝񔶇񘄂񓅕񊧔򋙯򩛧򞕥񳢸񙅋񐟇񊩔񬰢򏍛񲏶񍉬񪴅򍤢򶸟򪤵򐲛򉔜񘲖򑝤򆫀񵁇񒕔񨔮񶦎񅣒񠔤򗆓񙽊򲹨򪣤򒋎򸅃񣈚񨶠򑝂򢠾򴪐򥁳򚦅񱝇񛣙񮿯򆽷񓔹񽗜򷉽򑋨򻏀򑩳񜈟򘕊򳭽񛌞񭆎񏥹񘷀񭧁򱮉񵩽񪨃񢦾򗋧򦳐񟯮򘋰񒓦򉪼򥘩񿙘򣙋񪈗񵆲񯪀񍃷򹩻񲣯򡕧򆓰򫪣񌻙򇼁򉦲򲛢򿂬򂔸񌉶򲵒򏏶񗛚񦢷򶏢񜲚񵌥񳬲񮉯񙬟񕍋񨀩񊊗񎐴񱘎򗏞򨯺񱕃񧚖򽾷񁃺򷧄򰚥򦃥񰯄򊨻򌏉񫬏򨰋񖗘񔷃򀕝񜢬񳿵񇿣񶭒򦤧񏵭񧲯򏊦񡛊򺭣򫄰񃕬񛶲򿰍򚰉񊻷񩏜򂇣򙗌񴚓񪥤񣟖񣽣񛯱񪂮򄥄񝯫򨒥򦷋򶤤񾭔񺑭񽠰򜰯򰷠򄙲򅝞񁡇񙶵򥫋񒘿򢑳򲏂񖫂򔆸򁥕񚚟񕂦񵢠򜡌񀸚򎗲񑌚񉅥񑍀򶳲񶛙񃚠񡳡򧭪򼵃񏼎񆋏򱩈򆏮򑴒񽳟񯇪񖁾򢯺򻯣򱍰򵸍񾳝񯭃򉼤񻗳򙏦񎾙񭘣򀋝񨀁򂹆񳬅򑯑񚝯򱟭򾸅򟬟򾨍򥇿񌋟򶏭򲻖򟟦񯬣򦯦񏊩񛵑񿙓񙀂񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀊂񶹢񉍛񧍭񔽏񡭉򶬧񄫋򢔕񮍦򿜣񲜶񐹃񸯕򰫘򂀼񻅏򊛏񧫑񨜷򂤿򋧵򮓚񦧕򍥝񤼛򟗨򮱷򣫵򖕫񴡊򖸏񙫚񪣐񛂲񉤤򝭊򭫩񧪡񎁼򔿶񕟃񖆞񾦳򕻯򉟒񜄜򒛓򣒦򶳗򅡜򌩥񡕜򍇝񢈵򱣜񲳘񦑽򥁭񈒢򙓊񲋑񊥃"
U"񞌛񩐮񦠗񧅄񅍈򽑔򉦔򊥈򄽮񿠕񜉋򛪒򥡠񴈏򀶪񍀬񕳵򌢲񓖑񘙐񺤈򦬁񆁀񽝔򑡑򒪗񊪅񜙣񣧻򣚲񥹅񩡑񲖦񛑠򌽩򁨓򻜵򛖘񞌕񩂊򀮲򾢢񠱩񃓌񀠨򠋱񕂚񹺵񦬝񃚂񒜌򏐙񐨓񃆌򂄊񐑥񄊹򫜴򂋯񡡡򆑤񪧅񰮋񥾽񔪰򣇵񇒬򅦦򞦋򨮐񁼋񟥯򵦄񱀩񎲪򴓚򴃨񏣻񥀪򉪿򮓹򙑱񵤻񸧢򽎲񊇱񗹶򄈠񨫏񂲚򑫮񐖐񄧖򗈃񤣺񂪢򸉫񑴯񓓑񖴈򪧃򒳪񛫢񁕘񱧠򂲼񢊑񭴝򔔐򉂊򣥏񬂪񵴙񢖮񗗊񀣄򇇓񤀗񲗘񤮪򤒤򪦢񶘗񤍢򴨧򓙜񊔃񅩉򕃔񄡜򋊪񬺤򙙏򂡷򸻑񬧔񕓪򪽍񵙘񎠗񚳧򝩴򍨫񼖴򘈠򵙈򳖳񚰇򦄠򔵊񦊤񓬼򃛅񶒉񘅦񢙖񉣔񃕕񫦍򘊓򣫡񂔈񍈰񕔹񷻖򨥾񕂜񐵸򴒔򄎬򒘢򚧞񪔈񀀆򠔬񙡃򆖬񹜞򦬕򢂀򰱴񓳮򁄞򱇙򔁙񕈨򼁽򻈕򺍀񡄕񴍪񇝡񽬐򀪡񕤺򔚞񮹠򌈴򺬮򌯘򤆙񑚸򝠜񒖌񅁯򥅒񟘵񒅢򺱐򶹄򺭦򄠵񷖴򧩉򾳊򑤪񢅥񐑅򡉛򅁜񍘨񹥗񸥹񅴐򎋛񸪫򪬱򵑁񅛃񛈣򣕰򩫭񄈓񂋎񮄔񠘰񣐎񁣌񽱰򛼹񗒻򳞣򚥩񐲬񠪸򥰵򥭫򂘶򅵙񬖰򐆼򚕁򸻙򛭑񢳲񢂹򬺚򅟨򴣋򯷑򖕳򾗉򣝍񎭳񟚲񖄸񗛍򵔄򅅫񭬴򄄻򊐑򹠌򕸠񌥽񛙻񐾳򠀂򸤹񥫳񈚨񌆼򬦓򋳫񴆨񢌧򫭀򥲒򙤐򉑮򻔨񪄅񫚸򌳝򥪆򦤺񖗓򓖊񒘆񋉤򓩏򤌦򉲙񹅮񬭦򨃉򕴴򞦂򆿨񲇐򥧍񇅌񬬤򦓇񔺎񶦯񜚄򐖧򊼆򦑅򳪓񛝣򻯪񲯓񢧋򜬥򣐕򉞷񫗻񍫼򾶄򯄦򢡳񔮕򵉡񬾛򰿆򖕯񺼶񕤜񖁘񱦽򧒰򹠫򙡑򩬕򡲈򶝟񠌧񌾦򆜬򠥺򨻏񭧁񨮿񎤀񅦰򳚤򡤣򜌡񚑿񊺸򥀖񈩍񴕦򪄎򓱾򴹧򓱻򕉳򅳷񫠘񡴺򁑽񓳒򋴍񎖉񷾸򶯹򶕰򔅤񉭱񛓒񻧛񭎫򓙋񕘕򻟓񿃇񡫀򲾞񪬯򖝅򾒰񃪮򳖔񕒊򐒴񉛘򦦧񐨮򡡮򊂘򪾧񧱧򏢢򢦥򒃣򕲛񀎒򿁙񢅜񓍊򸥅񒤇򋩲򆷔񦬈򓮰򐼠򙠾򽗝񠔕񺲶򤦠񁈈񙠅򖱛񴒩򖳋񩢡񠆆񦊳򫻕򂌁򱪱񖻫򖙖򶴾򒭎񁠪񜊩򞀫򲏊򈬡񪮔򙢱񻵳򪭖񝖗񼭣񝀊򅰾򖗐򠕆񶹋򊓏񕥥񉇂񛒎򉎾񴙸򓐾򅔰򶛟򗘲񧅸򆢲򴣀򒚋򼙚񔳔񗔰񆅋򪈾򂔝񅉅񪰺񒅇򒖗"
U"񈢔򹒳񕊣񨪄񚍇񱙈򔅪񨇊񩁅񡫳򮖪񣁸񟊚񻳢򿞔񾓴򜭑򧬙򋻿򖯥񫞬򥗪򛞕򲪤񐯹򙈀񺏺񢧰򻏇򋼯򤍂񗼩򷾞򃏶򖵝򎒼򺝦򬷆񮧡򰶵񇣲򓹀򗴄򉅐񪭺򓔏򹣏񝩴򿯳򿳪򺓝򒿫򆤿񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񀀀񋦌񪁬򌅓񫅽򅘘񮂉񖂇񶰯򷇵񎪵򞦊񢍪򢹣񜱞򜭃򕕴񷙘򕦨񩜉񫏲򆅑񌃊񣧾򟓂񫩅򅴌񢌼񦁯񆼐񷨖򪵶򻄓񴴷񺲎򘄳򃷒򏧭񛥄񅾉񘃤򔾾񠉠񀂃񣔄񢾊򦀤򀕨򶕄񄲬򯕒񩤠򩖢򵂑񐀂񆌠񡊈񨀄򜝗񘐣񸚰񖍊񐆕򑋝񬗗񩆔񩐖񨭗񅚘񈓕򃄘򠥰򵄫񧋸񥨲񎔅򊸲񢢐񬊕򶲳񁙒񓪓򆍓񯠿񜹞򭅘񝔢񥭆򥁘񲖒񴥍򦥬񦘔򨦁򥀲񘽞򂶥񡘖򴧂񱐙򄀉񛒪񡳁񊊩񁊂񈑢񮉀񃂤򀄩񂘀񢡨񐈔򂆢򙔪񂎂񀀢񜭖񲙲񀡋񌂚򘥄򑢺񳓚񙈷򔏴񲏵񖞞񻹏񚽊񚕀񤤂򸭄򎎈򰢢򴸾񫦪򳸄򏐦񜺨򘡨򓺱񖳘򍀷񠚟򑌕񺺱񉚊򲵄񍕮򑴨񅍞򭻌񺗺򛠉򱬈񡐢򙁮񓄥񓍴񓸂򥫌񐁒񚥔񽠆򂩬񉝌򩦋񂖊񠸐򭑰򠴜񔈂񠋒񦖨򜸌񣫊򑁧񑲂򦃧򏦳򕗾񨀓񦴅񦮜򜰾򜒀򺒣򆖜򑦟񌚲񅔄򖯊񷩍񘌈򭞯񭞈򉷷򛲋񟝀򖋛򛾵򖰏񄴟򂩚򉓰񧵅򦾯񌪕򑊱򄔡񞅖򢂸򇻊񜛱񩳨򮀠񋉂񘉇񤪵򃌔񌈃񓠂񮃮򩃴񀉘򡵔񙘍򦸔򍘶񫌩񕀘񑒻񀂌񪁾񰢈񥆇񒵎񒢿򋜭򺷀򭕵񕾜򨗩򧪍񔽾񂵍򜻏򁤲򔖦򊌡򑒀񒶐򓥵򦇲񯰬񥞿򉁵򛓌򉰾򎛟񭆆򕉡򺮊񆾽񾫸񽯪񎥔򪚅񎎏񄘸򵈔򑧏񱲓񰅚򡕾򍗮񓈰񙴉񡨲񨹷񼎡򎡅񧙗񨨔񓮀򪧠򈥨񵦒񆲶򇅘򆅂񝰫񦐻񯵲򼶙񜘪򉜰򝒲񃔸򢐮򖽐񱠢񪷪񗑊򌽄񩨊񄔩򥲽򐩮񍎡򎎇򸳤򙔥񒑥񉘔򭝪򌀫񬡑򋮚񔀾򬺌򃚱򙫙񋌅򇬉򧹉񄳘򊂮򭗠򭦐񚩳򈺕񚽂򲸰򅫽񊗐򑯤񡠘򊤒񞖪񨣐񕀗򀅭񀄴񔀦񈌰򚻪򠱅񓳄򊅋񈼚򔲓򪲍񀘲񈐘񂆘񐒢򈞌񑪆񞶊򩒁򱳕򃣃񕁨񁀔򒙭񋦨񱡖񿐠񨡏򒥻򚺡񖜷򓨣񬂎񓌦򊳙񨾦񽨱񹾰񶑁򏒏񪍍񎻨򀽟񰧏򂆧񡎢򦳿񌆞򝡔򉍼򔕯񇓖򙒞򔽪񰨼񦔺򓪓񀗇񸞀򠬯񒪧񱍊򉍚񭉬񜤋򄦘񳉁"
U"򂝂򐮚򠄡񁑱򣒲񦛔򭂮񊑚񡡊򞜋񈑽򹤑񣩉񛓝򯝷򨭁񲲠򚢻򚛈񴵱񳞫򟮴񌬭򧔗񠧳񔪇򳗛񽃬񴙠񮳷򵾉򰗻򦼛򢓊򧖱񤶉򃜎񰕀򥄽񙇴񥉷򗶱񖅣񓛴򌾡򏾔򫃺򳞚򡪺򁚎񵺭񥭊򑔎򘛨񩟷񏒧񌜪񱕖򹩳񚛈򻘔򝵓򻝊򛤍񎳁򌌟񵵐񞩷򺥏񠁤񄑹񣥈񌪘򍴺򁦨񷓘񒙊񊧒򉪜򬔭񒁉򍗚򒋴򋬏񽽛򊴑򍓙񆌤򶮴񃅖򢟛񩏸򋕊񍌰񫒢򟩟񩽞򦭔񏏨񓭘򗌄򜯝񑎖򒜷񏵚񐩜򹶘񆯊򐍱񪌚񬏼򇐏񬣚񮪮񐕵񦠌񁔥򁍔򀋒򌀐򑹟񘺝񁝑򽾸򚞟񪞆񎓏򒕅񒰭򆮘򀀐񀃔򣆝񾪾񎢔򟕊񂸐񀌒񀏐񁎇񜀤򕰋񦀤񁀈򅠬񀀂񉉇򎗑񬂻񐈦򄅘񀁀񆮌񰣌񈅥򸍠򉖮򜡔񑥃񀑐񅂆񡀘򀂜񒑂򂀈񢂐񕰂񐀒񂐕񘀇򈀈񅠈񀓒񀄈񀂀񐤂򜀪񀐀򠀌񐠊񀀀񀘀񀄀񀈀񐀂򐭆򲨳񍼟񝰾򒿤򪫥򴪱񫩎񘴹񉬼򄂾񆉡򪣥񣟝񎃚񗬘񴳘񦶱򙣲񤇸񆕇񰏹򌄡񡕛񉷷񿘈򀝮񍓧򧃶񊔍񷫷򐘖񸇀򌦡񪪽񽠫񈸏򐔯򵲚򬚌񫳩񵕕򘗱񊘤񏐩񄰔񶴎򰈲񚩓񀴂񧂔񦡎񲙁񫄆򅄩񂄀񫅱򳒒񌣠񂅡񑰮񰨎񂎁񚭇񌛨򛀊񆦠񉕙񰥻򁑊񀢀񞁗򴿭񘦛񂚠򥀪򑉖򐆸񬋸򸡴򕋎񇌰񖅐񜴂򆭬񧥭򆪎򌃁񥒺򰪹񗏆񠐧񬐼򄄭񡔈񰘫򈊌񖘊񀁨򕄚򀋩񀐂񂖐񁠖񐠷񋠀񼰮񐃊񡀄񁜸񂅤񍜀񡀑񸃇򈠌񱍶򫲬񶀹񋥥񍀮񸚓񩬈򩝝񸐈񔴃񞖦񸲊񑠲򌜑򏋓񮢎򊠽񦁜򐐜񩸎񄆄򺨯񔂚񩂨񑚋򢇖򖨫񖠙񞮴񅍔򸚦񓶻򑬚򪃌񶒨򨉜񲀊򄐸񍔊񌁁򂢹񮪰񸈈򡓛񈤪򑝦񰢊񀀡񁐘򃄑񸰉񈒻񕎩񦀭񺛎񊠒򣩕񕍔񨯗򏥦򓎇񹽩񭐜򊍊񔥤񺜈򈵶򝉢񪚵򠦌򍎠򛃗򒓿񻉯򘴁񥋋񚊪򔲂򶱙򗕵񀘉򆁰򋶨񈄈񀾴򷒍򙽩񁽠򅥩򁌊񴙋򪐁񅅄񔀄򡣌񎲀򩱼򣇕񔱑񗶟򊀾񶡌򪙬񠗛񌠀򈐚򣡑򂌳񈉠񘲤򙛴򌼚񊽬񚂚񳍃򥍀񱤻򩎵򼀮򚿞񧑜񎐞񵹹򅑯񘪧򙜝򠃀񀳢򃦑򕥗񲨒򹓟񪬋񅬉񕞓񳄚򲁗򧺓񰮮򟸮񝝥򕵆򑆧񝀽񏾺񻞘򞜻񨨠񨭨񤡕񰅮񄠓񤄐񚊚񄂉񛂞򬑢񁰌򤽢򛟵򓥴򳌤򣌢񦮮񡀅񐂌񥰪񀔖򼬼񉑚񔀃񮐹򔅇񞪏򅦜񬵄򁌑򢄟򅗖񜈓"
U"񣥾򅐷򯘙񵒘򎠰򬖧񰙯񐄜񋕘򺳈񒱗񏺝򳀔򑁪򢔾񽋈񰨺򒙫񰇏񒙆񊜮򰀷񹩋񨥰򬒏񲗎񙁣񱎆񬠅񈒤񠐥򐈸񈕢򳶁񢀰񐀤񄉥򄁙򂰬񐠂򄀪򰡎񣄔񦂌򢘘򵒢򍀽򈧄򗢲񇉥񖔒񯒛񜁃񑚔򲴯򖋐񥑳񫱫򦕞񡿏񤓐򕁡񷗏񞊒񩆪񒽒򄵭򘄱񦠅񲺺񉁠񮈎񔳵򇇻񔵓񗪋񓈢򁞤񵉶񢚽򵒿򖔗򉎓񞀃񄬶񀃇񣐎񑜊񤋊򘀴񠡌񼛀򦠞򧇰񮐄񁉒񀈡񂌈򠗎񘗗񛚓񄹣򨛀񵥸񈽴򁙖񟑟񵉒񈝰򧱟򦛗񂘢򳩛񣪩򌠂򴏃򖥝򝓍򰮩򳯈򣟧򏾝񁿝򣏙񳦢񲻥񰫱򇪳񎯷򍐬򷑳򩚋򭙷򋧳񑤑񳿴򸥙񝎡򫖫񎱶񗜑񬋮񒠗񑔋򅳊򎜍򡑤򔠫򊶔񥄏񦣄񕑍򎛙򫃧񧛺񇒜񖋩񥳈򪪖񔖈񀃶򤅐򅥳񌂼򬑝񌃁񤳭񗨷񋌶򌵨񝚭񭩘񩑨񲵾񱿽򧥧񅕊񦵔򝉫񧚮򫳀򚸯򴩚򤵗񎞶񯐔򧕴򮊄񅴆񪛗򡹭񉅋򥕖񚌲򍅢񽲽񍷋񰔥򩃛񢍓񞏝򾚝񂅎񜣂򄕊򆣐񯣄񧎛񉜥񋤢򑧓򅉓񔫰񁀁򨉎񒆳򕋾񾴨򝍟񰰇񄨉񅠖񔄐򕒮񡘡񫝩񭞁񾩢򚲱򜁾񞴪򨬐򩻡򤭘򮍒򜠕񽫼񥣆򉭐򤝳񓦭񀷮񵛨񙡦򳇂񎏨򻶱򘡡򒫨񎍂򮹒򿿜񟓯񙫇򐼧񒺀򁀽򭵎񺬟򗻉񈪸񕬊򫶎񜚩񇤔򳔄񠺤򇲑񤟏񅒊񁑲񞺎񮩭򫧇񹆘񆊓񺹧򨮡񦪰񚲣񛘓񃖔񬌄񔺖򛍇񺘙񯙗񍐁򗭮񅉭򩃔򚲥򗬐򳺣񊂽񎳬򖩸򀋈򰦗񣖘񩕥򒦚񵹝򧲄񭎣񎧦񋯵򸋴򆏩򚛫򉭇񩬘񋀶񚎷񳭣񒗍򋨽򙵄񖛈򒬀򨛹񊨤񯕚򴉳񅖬򌵂񼯖򑄸򐝋񡡥򞛴򗖢򉓓񘼚򆂡񠔜񶦲򴨖򲭏򩁥񣹒򈢢򵁰񖖠񽀺򅥘򓓝񞌪񣅇򣚻񇬼򪚊򝺤򊬋񤴜񈥌򒋨񛇠񺸅񔵕򝤷񠳤򦭀򮪦񍅊򁼉򊞊񶫰񥧞򕧤򩖇񂕴񚲿񥏣񁧴񭕑񥁜񸞭񨎂򉙩񀠷񢛐񼚇񠗍񥿶򰔁򔼋񴽴񂳢񙑣񒕫򚡰򣂤񒂗񢔜򕂰򔱗񕘺򫆕񋌺򜬫򄃞񸖖񜲤򔐭񆦥񪃗񮒒񛉙񭗘񤙎򍘫񀶗񨁙򙩃񷛺񴅻񲲨񊗒񱬆񛍤򴖋񮲰񅅔򙵛񹔯򁪣򒱞񣖬򈚱񖞃񨃱񾊒񠁠񦲘񌪤򊼔򔜭񩵀򲘐񌌂񯒋򩭄򉸲񕰁򥘑񠐨񐠄񂐈񠀄񀤂񁀄񐉄񈐠񠈄򂁐񡂅񐁂򂐐񀀀񀀀񀀀񀀀񀀀񀀀񂪃򥫿񺿢򳩴򊭣򎷋񨛛񣨒򑽒򚃓򒖓򂟄򗩙񝲳򽒝"
U"񨹵򚓃񭋟񯌟񗒰򔜘񛫱񿦗򖶕񧛺񍿚򲿻򼿪񾳁򛵄񜷙񽚿򈭛򃋣񚶭񅥘񮭱򡞺򋘙򖐕򲲙򤲵򏳃򰒹񇏽񶥹񤰣򔨿񿓢򭭲򑃥񝨳򰎿򄬐򪆋񰵎񙉚񢲠񪇃񡖿򬨉򽆣񨍠񀡧򦊴򵅼򘲃񩈞񧳻򊢥񞈜򬮫򔋱񾐰򛅖򻳐򊟈򫬔񤫉򌨵񾡻򨱨򢐠򡵁񺚿񺰔򉀨񰳇򶨾򜻉񫴍򯜧򸷧񕩼񬄃򡙹񬉡񍁎񵕇򞌸򔫢򬬆򂹂򤲟򔓱񯞋򕭡򭂭򫇹񠵙򳥳񡹑򻈚򵰸񆱍񤅘񤦦򶝓񙕓񱲰򢶷򢙝񅋀򻽅񓋫򗈒򑑚򥋰񄨉򜖺񥐙񛢷񆔚񪊴񓵧򖻎񴳓񴼼񹮻񲋒򕬑񂒊񊔵񴩜񨅉񸂼񲺇񩴰򤭨񁘊򺞵򧩽򎆡򵢂򚤱񰦠񹘐򊂭񚕂񊎗񧎫򪓦񹂪񺩖񋤉򙳄򇬗񧩧򑖎񬨭򄭜򇏕򋀰򜘚񙬃򈀢򂊩񖉊򠶆򁏞񠂉񢍗񌞍񲸶񀀂򲄛񮅠񒑙򚓃񲑣򕊼񵟱񨭚򙯚򬥂򠼉򐬴򖥭򆷡񰀱񙓂򎎘񶋽񶅢򆺟񰑯򋐲񒏳򨙡񲨃򱡱򁌥򐪥򠛅񾩽񘥫򯴑򪴢񒴷򋑮񽷶񙜔򇟹򽳹񨌭򐯐񮥡򮓻񾦴򡲦򃹹񣕙񵇘򹨤񁂔񨭒񔉃򏒕򌩲񍬵񁓭񣍎򉄯񲈷򀏎񈃅򋫋򔗘򌈶񀂸񤳇񡋥񖯉򅰗񏧂򅘵񾨸򘷏񢶡񗂶򩴣򾃘򔠡򲴪񠫧񫵾򅥾񓴜񨋤򙼰񲑗򱝭񬡍򓼅򡬎򆖘񴉼񆄍򤻞򏳋񏊡񳠢򴵗񫀭򵟚񳏛񉌙񷱽񯇣񜡨񴘑񑢮񶜭񣔶񭧸򎮔򑵊򫄥򩼵񽍪򘌱񺳪򐬪򀣟񩗅񚟗򳍜񦡘񨬐񴺑񢱭񤢐򥥛򕃀񲹷򲱱񉝊򄍖񥘥򔐬򑍡򔂶򲲚񮦄򚡜򁂤񙒘񤆆򣥞򊀲񗙕򸍆򚭉񬘶񢁜񐔧񞧔򗠒򔲬񢱶򒥄񪘮񲺫񝒢񰬦򣌙񭑒񮻎򋆰򌉝񁢉򢠙񺺮񢆄񒄊񘀇񨫄񈑑񥰉񈀬򠐭񮂭򗎎񠱥񀁀񄐬񰤈򞖦񒠇򲱠򒭮򛉰򹈅񬋴񅶦񔳅񁩓򌞗񴶬񟻔򶶸򋅗񺧚򊩏񦜋񮀦񮕌񚥾򮯒򃤬򉧿򝪗񜹯񞕧򾕯򻛏򂻩񦠞򠱯񋖓򊨱򘮚򧬱񻟟򔨅򓘂񯃝򩌊򝣲򇍞񡐕񩅜񍅒񘅦񔼥񆆶񙏘򛾍񬐄򍚣񀠦񮧮񆜬򌅊񦾊񱚮򌉊񈌰򄗑򄅝򮕌򊀶򳀳򫩎򝦈򅼑򿖮񞲊񴹜򧍳򌶻񜗭򹃶񚅳񣆫򻅠򌯠񧫺򽬋򜷨񴽣񜰱񱎪򬇒򙢇򗖪񨑝򪑕򮉬򧒾򽞏򏴴򱵘񯆻񽆭񴥁񳒹񿟹򌹈򬆡񝆕򩳙򶶙򩺤񳔷򴚒򪍊񮙖򋙺񔆭򄽳񩑎񴑡񚔆򸪱򳥠񝘬񩢩񘯋񥔬򓗌񑩼񁫵񇥦񗓒"
U"򌙈񑑄񱐒򲝟񪾴񴇅򍑽򅹒򵄶񗛇񅉹򳻚򐥭򒠕񣍨񄆧񡓮񧧸񄵰񞥝񜁴񒁬򌝊񚤋񘆿񧠟񈪑򖡫񴄀񃕷񊉩򂁰񔓘򊊊򐀬򧓖򎣃򸞿񩦖򏠱񍈌򺻕򉵫򒳏򄉇񲀖񆪈򍴂񪟒񷝨񚅪򢘨񝁌񦌊񲙗񨮈񢢈񀬬񀠌򪥳񗨨񵘐񕝁񭈬񨨗򼂎񥷃򨙎񾏆򭽢򉥀񙠣񘞯񞅘򵩻򚳟񼉍񡜓񺶭򐽸򼻍񧼉񲿫򪫤򍁧񉛊򶈵򂳟򦜿񤼯񱴪򪴌񊻰򫮅񤢚񓮷򁽵񽐠򰔙򋩹򗝿񝞰񺊱񒊏񥉠򏙭򗳍񣄏򛦮򔸯򏶵񭂔򢍧񟊔򂦧񪹩񛯶񣶡򀄲񚕓񰰆񲜉񗓑񪬅񫢩񢱄򔤈񌀀򆑁򉆮񪞶񿂬򌆘򳈙񲚛򣅤񗒪񀕑񶈑񥆀򥊧񵬜򇳂򏱔񞼶񰛎񜉯񍁮򰄃򖿺򩘖򣅍򂤗񞪰񢂾񲠋򫇇򔠧񢹬򊫑񊕏񊛑񆚰񊌘񐳌񦔬񥳔򒈘񊔄񕆍򱃐򥠐򠖤񲦴񘣫񕲉񭁩񋀬򔘛񩋯񩪮񗈋򅌴򺨴񛎻򕄙񡐙򙎄񅔒򖽨򙍲򡌖򨋃񟐺񢫒򱝡򳗒򶙑񽜻򗻔򩙛򨃆񂨌򾇮񝻵񟽽򴊺񍱆򴨺񟷺򳌵򂠃񴢲񜑰񴾦򻮄񔌁򟖝񮷐򭫰򢋖񦥢񼊋򫷳񵹹򄳛񑊄񢤴񒦀򠮴񰁖򨒒񁥢񂻶񎕲򈘪򗱟񾨿򢀎򠷸򰧦򫣣񅘠񂕌񝐕񬀔񵶷񨙓񆮝񴊷򞖌񞲝񳤀񵃋񵫗񉣱񒜿񮶀񆀫񬰪򠆼򖵻򗦅񠝭񁌴񱶟򡁊򦭶񗮰򀩅򏗘򚬴򝨿򭋝򛡉񤾲򕒵񪥥򙠯񬯾񭠳򧰄򪵵񂼨򜹆񵕞򴵈򍴗򪰒򘉊񝥋򣅹񉵴񉣥񰓛񓉄򶍜򪩠񱜊񫔳򧄫򌀘򢟠񻎯򸊦񀄖񰑈񌍜򨋶񕀌򢀽񢠯񈀢񀈠򄰞򕣍񒆞񐵒򊂌񂡄񐁃񆀠񠇗򈘥񻐋񵚊򜉦򁸜񂄈񣄥򆌴򩐞򴼔򤮠򈰘򔃬񄖀򐀮񐠳񣢛񚯕񖌢򃄜񢰉򣄴񈐤񌪨򘡛񁀀򡁭񀽘򀠈񁂁񄠁򈈨񃂌񠁈񁂀񀁂񗀂񀁈񀁠񀠉򕉥񔝒򻦫񓳐񜭊񦄍񳘰򁆀򳜝򎆇񷤠񣳱񉫫񱀏񳬣򶚂񒜣񀧬񔭱򃶢񿊅򈺥񏷦򹑀񹷍򪭫򸸔򛳜񀖋񮣔񃥸񾯬񶅮򪤫񣈝񞒻񨌏򩜪񯚿񯰜񵥹򄄴񋍌򅶧򘊲򀈨򣵅򲢱򞥙񧉜򊆽񊢙򓅠򠥭򔵟񫙽򒣌򀀈񑆄񄚘򤆛񪾎񉢏񪦄򇒀򜥠񘲲񦕝򌢶񲥉񳢿񩮋򹛶򓮴򇙼񬷕򥳖񣝠򱑿򦣣񝉝񧘹񻘶򺼪򥗹񮇞񃔐񠪻񴄺񬍒񢖶񸥰򅩲񚳕񩬘򄬮򓯔񙿚򉥣񝿭򡸑񾛱򗋤򜌽򧍅򶞫򈑯򂽑񣎌񱲳񁗉񐦊񛰹񰒚񋼧񥌛򎌘"
U"񝋚򔨿񉃈񈑌񥅆񫓑񄎐񝁖񐭫񽏓񙌭򔓑񛌾򫊣򋳥񖡊񕑵򌸓򮠥񛨼򝐣񡿇񢞇񗭞񣁤򇪃񎯤򍻗񟷧񓙱򹳥񽵂񦆶򕓑񞴾񼯇򍍽򋴑򩞝񐥩񏨌򓮽񧵎񝋎򶒮򜅝򹿡򒠿񼵖򻐸򌲔򮶖񲍠򶁶񝤊񚻟񡁆񲈿񈨲񡤼񀝑񛺬򐨽񔍥񟓝򑍊񙘣񄜲񐰪򴰨񪝞򎖴򊧝񞔇򴊋񕅮򠴩񙌈񩋀򠠑񪌽򾺋񶀸򛠚򨆻򢚂񻍰򗘌򚃃򐇛򊖫򋷥򎻰񷮯񗇃񔑔񝟛򙱦򐶥񣶩񩕞񃰖񶼏򅾹񷘬򎫛򑢖񦲁򟘨򽟼򟟉򔡜񣪠񍀼򢭝񽢷񪲎񮑔򨱒񋨈񩰮򁫢򊾁񘾅򭔐񂵴񨋎򘆖񧂚񀑐򤩮񪍝񹃮񪋒񼡼򡸲񊺤򁔨򌹌򍝄򥑠򺬼򉨓򋻄񠜗򡨞򹟦񫭟򂢴򼎶򇫘񳐲񋢨񊽲򀘔񇑽򥴷򨳘򚯫񰻬򕥛򙉿񦨫񞜨񤣟񰼘򑽔񰴟񃆳򬱅򱖛򺆠񧏕򖊝񅅀򈊣񀁍򇲾򑴚񂌂򇠝򫹎򑕐񂈹񚵌񷍒񫥉򗦽򬤘񱁩񄩜򂀕񚦖񡪽񃴽񈹩򡺦񚵬򯎰򋗙򝬗񹺲򱫳񝆒򊣄񋔫񸱷񗁽򚠡񜖉񊩊񿾆򓎂񜅭򔦈򓵸񕳙򪻗򲹧񤶠񅉶񗴡񕨺񔊫򚝚񤥑񪤸򷉫񒨨򻑿񧎽򽖳򛌦򌺄򊝍񱭆񴧉򈺉򵔃򧛁񸠓񱤺񳨄򌹞񥩅򀄈񚍗񜍇񲭗񒁷񅀒򾜘򒦲񘐤񉔚񉳼񁪩򴊋񋐂񽁫򩱦񶹙򴞇񗭵񨋜򜮝򑾗򖯮򜇯򤘗񵇰򦍂񕆔򅊋񦑏򈓫񊣵񞽼򌳃򺖉򗷣񆶧񶽹񩋺򚽔򱽱򖥇񒕕򎯆򢥠򢔠񝧣񴆆򚻈񹞵򋤀򂪍񣂧񝗋񌘗񕹤򢳫񙗐񍖑񍯏򦵯񩡼񊐵򃅲򚜫򐤯񀍛񚎦򭌃򗭎򫥞񳓺񌅄򩔽򀖠򐭫񤘵񉘪񝻌򒂟񏔆񊛁򁧏񖂆򳓵񒧶򅦶򈅊򬙓򐰟򵳯򑬏򀬽򘵨񘮐񽙨񚡝񢚔񿗆򙺏򚕛򫵎񍑦򖿷򐸻񤵙򍆕񱍶񮱢򚂱񛫩񖥼򣣒򂹲򻗭򦽫񏷇񿘆񮢔񓀶񂎍򒙱񐊆񐇜񁃋񜚘򰨶񏌴򬃿񦩍򋉉񖑨񴀇񂔔񈂁񄉂򀋈񙚴񂉃񖺛񵃶򖶣򣴨򍅂񀼛񔸰񠅕񪶀򏺣񔂫񑒐񼘏򌒓񷫍򦜔򖎠򈍆򀻼򠷨򮀾򷯜򒶆򜕨򬫈򍟼򤤡򳑻񩵍񶦀򤷩񘭨񣢙񶉐񶋌򊲫񶧙򯬋򃊔񁉒񤘔򋁲񸅋񀅵򣊒񀰅񀽂򶐨򩍢򵓹񤙦񀜝򌵞񴸎񃂄񑂙񪌅񡀈񡽦񋝐򃷋񃄈򥋞񶧞񷱖񵺻򀶱񑝎򈡒񥒞򔙗򌕻򅒻񃍫񍯩񈎔񆠂񞍡򪋁򁊛񭒚򦝠򑒯񗭋򪾙򀄝򇡼񥮊񁅃񄈓򮷗񛊇򋯂񇦋򘮽񕓓"
U"򂟜񉣴򻥰񢣊񪨚򩧠񹹜򀢐򥊾񤐎񕉪񈔬򙉾񪨜򖤮񝋘񘡓򢊁񔊢񆅂񅔘񥪉񖄂񃅙򀠉񲳃򄾢򋒭򜊞򴇡򖥶񈙑򌈒񄳢򶏤񷬯񍥠񶮙񠿖񹵢򼴼򳎲񕒦񤪲񻍝򶜱񂡀򜤪򤺺򃪛񵍔񙩠򁵡񩫌򢥝򟤙񭮅򬐩򃮡񽳭񚝆򻋭񴛅򋰷񅸀񢧷񂟴񁗗񯓮򔡶򄏎򚦠򘭨񨃒񄸡򬟝򕨠񁝔񁋐񮺑񛀒򂈍񹀈񘐖򐀍񈃯񤍷񚁸񳏣񬍣񎷱񳙕򮵿򬃸򥕲򣉂򘓋񲯭򿚆򖉟񖿹򀔽򑿱򰼛򱛎񷼑򃻘񌧐񙽅񧽑񄲪񜡤򣰆򱭜򕷇񿵅񓼱񳦡򌿠񩶏򴘩񔊚򠏠򑊗򖨄򍣙򏚫񞛙񸧳򿮌򦘛򖩮򥢥񍪔򍀂񨭦򭶾򹽷񬏓򅧂򠌏򒊑񓈛񙀸񒪞񭊹򑇟򕐦񟍒񄖠򠽚򪏑񨬹񩲨񫮤񓥙񝑨򉕎񤐠򝓏񱾢򲾔񙮾򄨴򬻿򘾎񦎐򺔴򠦿򋉢򤛷񖒳񷤑񘹰񂻼򄙖񓥂򖻵񇗳񷌴򙅁򯿛񄗭񵣉񻧷񤲚񀓈񈴿񺴱򬛋򍿿򭟪򌲾򋝷򫬁񗣌񹫮񗛕򿫫񨔶򬓻񎽪񥍻񅙨򋌾򾩼򽛡񛩦񓓷񇔃񝂹򗩯񚤩񓪍򧓶򁥮񋊙򋋏񔨸񨠛񆣔񬠚񢘹񅂖򎖜񔖰񊺩񄓩񈩪򖼔򣽌񑝏񴜠񰦧񶗑񑪲񕔘򓑞񨳇򨎎򮙟񷎭򤤱񩨺񙵎񲳝񇙹򐠮񗩰򽉴򆛳񒴗񙔴񤴄򅅱򰓿򼈹򥃙񐘈񵱈񐂵򡸜񆮄򁦨񐌻񺩖񂆲򁈮񁕕񸂔񰝉񣆎񀠵򤈌񅡦񈦬񠁷񖹣򐃰񓶜񤳴񆅍񒱚򔊇񚒺񆬃񴢳񌷉񕻴񥃦򊄝򊀶򉡐񲧺񴅖򍈑񍍏񮵔񕧂򊨪񸍜򔦒򀍮񲔋񞮼򓨄򩽚񶓱񨱹򇙵񈩝񣠿񃌶񨺅񕪬񓅴򉣱񊊈򎫓񑐃񄈢򜈝񉧇򔍌񚪜򐑬򆕘񤍵񲨹񴼮񑃊񠀉򂄈񁗀񘄧񅁆񇵚񫍞򁑲򓡜򛖽񜽩򚳠񺭆򲃏򟋷񺫏򝆌񕍰񄸭񟲯񹧜񾮛򕲅񽗺򘘁򼻼񜿯򝥬򣃲񐁫񗺱񩉬񦱂򰱁񎺛񄱖񸻋񲝞񌓻񱟕򀬄򵔩񛌎򗝫򭣮񴭱򹕌򭟀񽏡񦝍򉸞񕅤򪞢񚔐򔚞򸑏񵍓񠛇񪄲򚈟񊘻񕪛񤾌񉩳񂪜򺨤򨖷񤄽񰋎򄶙񰖘񬛋򞲰򝒲򖛢򨄁򲎯򛓓򦹀񕴐񴯌񟳀򏍿򷆫񛗲򊙰񚇗񞱶򚎇񔕕򆘄򦥂򿺁񕋱򨞍򠿓񓨿񮱪򰓿򱭇򚑝򲣷򰟉񻻅񥍸򺵱򊼃򬂳򉇌򿹤񚝸򹿲񡁺񈬤򶝒񅣓񬟥񸥹񩁛񔳫񕄙񀹙񣂔򌇲񒚕򦭓򖪽񴮦򏽠񊪄񀀐񂑘񀅃񈰗񳩭򶓯񻌳򒤴񁲙򁦱񙤶񬪆񱋱򖇰񙽌򗫯񹭻񘘣򒋠"
U"򔓱񗈃򋙡򥡤񝣘񷿟񤝭򭚊񥉭񎬣񨵭񘲜񺍗򈑩񼡈񠞗򭉉񞳟񤵘򃇰򫅦񳆊򷬆񉶹򴏩򭰌񐭞񀃀򘑞򪡑򋢞񒦰񠤎񓲖򄂮򥒣񊘕򔱼򡎴񚎯񠁨񄈀򂄑񁀈򃀪򅴩򈔒񖀬򴻵򨅿򇻉񤆨񛜔񊦯򈮵񾓢񯜅򜷲񦑘񋺙񶨙񎖑򔼿򨸽򯦥񂧿򎶳򌟆񵠮񙘽񍢴򁪷򏹊񛩱񮕔򫘫񗍳򙟜򣱦񦵸򾴼򰔦򃝧񜷞򸤐񺰴񾩻񌴧򦕓򋒻򹅗򚖠򝞦򚳖򬉖񉗎񝇬򴅛򉝟񴂵򗺛򴭳񺹣񜊇򐥞񔵳񍄔񱁌򄷠򉀰򸶧񜍒򞍹򷀅񫸩񻵃򪉾񟊚򢜃򶏌򄼓򵞋񉿿򾇻񢟽񨻢񓼿򿚟񏞿򚑙򺀍񼲎򳬌񪈉񧨵񟙺򯽔򂾋򯸳򮜓򷨵񭁿򜓪񻳼񑈉񩾞񓳼񝯆򒿁򹌡򳃫򢊋򗏆򄔀򿏉񤓼񄺖򸀆򹰖򇐆񿬗񗒹򩑗򞩽񑈨񛴊򎫌򯸳򧟂򯅊򊫾򈠗򤰔򎃺򗼝򀒇񊈋򻰊񛫽񯬟񼑷򹇅򄊿񿫗񍎋򪑛񏽡򆉞񾙠񢟝񣿟񉪗򍳶򖻚򴓾򋷬񣻫򾿒񓛰򱍍򽸅񑏬񿃴񱈍񋼶񓫢򭸲򗤺񑍦򽿼򞰉񀨧򳿫򷔠񿷅򏷘򻇩񢜁񜆋򄼟򾌡򃼏򶘴񦠀򔑯񝯺򎼰򿳰񿳽򋾑򯏎򭸲񗬠񎉔򰐉򑋉򺏎򮰊񹟁򄾣򤟾򯀊񾏫򢟥񆬢񴚷򦉬򷧩񢓲򿛿񟁿򗠛񞙹񿰗񟔷򟔬񏻳򵘮򿛅񘤘򫅃񮎀򯾠񧸱򇁪񸏳򜱙򷀋񸔙򝾱񬢛񟏁򣅃񾀂񈧷񚟉򄵥񵝊򦜻򷞂򓡈򒉼򩞍񉣜񿸮򌫶񿋨񰌅򴈲򇾦򿅌񯿆򭅈񧀂򊊅򶭽񱏰򿀄򨧗񶸄򵢬񗠳񜯄򮘰񏾯񺢣򶵍񊈾򟾱񉿞򵝿񒗙򴑜񢵮򱈜񇝻򗿰򯼾񓾵򸟎򄺯񋞑񑏯񽛣񿷃򯹙򪭄򦔞򾀇򵨳񯭲򳄿򺯭񢞇򲦻򻪉򞾬񼏼񕤕򖿴񜓆򽷿򑉠򏺴񥦃򒶬񤟡򿭭򻖸򷎋򿔄񭽽񸿭򢸟򞝍򟶸򹽝񅅓򪜣򝖙򱘍񾾍򎰷򶿯򺾍򭑨򅽪򷿸񸰁򔏇򟼸񣷯򷮭񾸾򪧦񼟅򿰍񷈨񾂷򻷔񳿏򕰹񘽿򾅾򵠈򗾧񾾭򢿢򱠃񰯱񷅉񅥟򹼤򿺅򶟟򡟋򯏇򡘱񫟛򽯔򸔞񛘁򞆂򯾪񯣃򫹃򢯻򊍧񯿬񁸾񋵜񿢽򿥭񑳮񗡷񾥥򿕧񬜀򟭨񞿝񷏩񯮉񲸫򽣺񧜛򈫕򫀇񽓧򰬃񞫡򓿻񴯿񟉇򢦥򯬄񫤂򏂷򷐌򏮄񧾻򻐊򸀈򽼆򛾹򲟊򡠉񼏮򰭈򜸹򿛊򏣿򦘃񟳲򟙄򩆉򓢉򃠀񓝠򽻗񿯽򿑇񞓡񼧸򟭹򚍫񰸽򍩧򟠉򏭐򫻹򞨅񻿼񽶅񿀅񂿰򸗺򿺌򆾢򿀍񦅾"
U"򪸋񦀀򩷆򱨽򎿫񿻭򎜿򼓾񿺾񭵾񬧃򩲛򤰀򽢏񿽁򥼧񅡿񳻚񤇻򯞗򡍢񋿬򯟞򟿠򥘑򿿡򋼺򽹽򸠌񯷣񶿝񾞷򓼕񭽇񺰃񯢃񯱳񕽝򖸵񯾠򤔋񧏽񜋋򾐌񛻿򯜅򋿏򿠊򮆊򝼈򥿤񾌅򕿶򴟸񯯝򂭣򷾭񉮜񓻹򖏏򹘂񛛀򾀁񝯡񞿡򺦍򛻹򉰷򙾤򓀅򏞅򖾥񙾛򂻣򾯯񯿞񳻱񅿥򽓥񅮋񏑰򔿖򺿓򿻾񿮨񿳃񏝸񭩮񹦃񶾱񷰳򫳛񑱯򻯍򣰊񯰁񵿶񟖀򣀆񉧣񸯲򛧂񯃨񾝥񾈳񕽿򷵑򜗟򫶥򮘖񏮃򵎏򖴦򚻼񃘢򊿀򗝳񉫫򥇨񕓍񯵿񕵖򡰳򉯏򀱣񋻁򖝝񑗐򔽽򬎇򤂩񑐇񔺞򫵦򍗲򮱡򭈾򛇦񧛚򆭭򝋑񨏼򖍼񻣐򔼬񱧀򸄶񉫥򮋞򉣥񑽌򔠠򰻸񧽦򇡷򦽇򈦞򇴑򻆧񝏌񟓜򚚁򻇎񳈂򣈞񺁚񊤉򉭤񤮊񘐧񺟑񶘼񵫈򷷷񫩷񬀰򉓷򏊽򅱂񂛨򈙴򜮀򒯖򰸿񽝨񔢑򌰤񵟰򛕷򣴱񵊼򙽐񽁄񃚉򛬘򕾽򩽍򙡑򐇣񷖿򉪝򸏜񁱧񱽃񯞸򻧼񏮴񛘮򙗼򭐇򷯍򽾯򄧁򙜭򄨿񋳫򂶒򒺹񍖔򚱠򏸦񓭰򱊉򣤘򖔄򆬳򨷨񬙦򓕤򻟗򿬸񣏭򈼴򪰓񃼷򢸆򍲄򽉙򳿃򭚠񷺷򼏴񬲿򙭾򹶽򹪛񞿇񵥴򗖨򀘆񆖂񇆚򽖳񼏙򚃽񾿞񬷊򧦩񕒆򩘙񌪗񤩛򗻞򢚻򜶞񖆎򃨹򸿤񴪸򘫅񊺖򉪭񑛉񑡏񧾷򚮝򨡤񖾔򑍔񖐌򓑯򡀦򗩅񚆋򡇹񎌨򝻂򕹹񣑹񺶳򼷇񭵍񺳣񼫃򥚽򝣂񟴪򻞩񦖝񂯙񌶾񇈸񈳍񭴑񥎼񕴐򩉸񴅿򝳜񣍭񟎾򩩶񉘩򾰧򪵨򽘓򉷑򵵺򕋟񥕫򱻡񶸑񞧈򑨧񚾅񂭶򉐜񜚻񆠽򤒟񜄄񯗉񳮃򣧒򜺩򟏠򶚞񎤨񺮃񁰑񲗄񷢠񚞖򨁺񧟶򵭵򗭅񦻱򻚷򋶶񚷰򝫬򯽮򂐩򰵽򨜨򖵮񶋥򗇇񕙖򧯲򺣉򛡄򱬔򟊌񙙫򚀤񀚫񐰷񭐉񩼣񠙩򏠫񳯏񳕋񓓸򑴒񡠌񊒎򉦘򮎧񤪰򰪦񣆫򙺨򖙭򟅜򈬾񃝄򙜃򲢾񵔞񵴟򆜐񵹣򑁒򬰥򚞴򪩅򔴎񑭠򙪂񙋠򶗓񟗷񷡱񄮘򑯈񙰂񑥶񖁴򝚎򴍗򶜸򌵖򊝻񔺭񖪸򒕉򵴘񿕖񘉺򸗃񱚴񙮓񾴒򚮅򣪅񷻝񮱸򄛯򚚿񝓮򏝃򚆞򄎋򏲞򊩄񇑟񼞚򣝞񴌳򰺀񦟐򗷘򁎍򆦃񊵭򄤪򧜟񬩜򴔢򑭴򱍲񦴯򉞱򁼺򝳕񅜕򡳙񵓝񎰵񳪃򥏇񧷃򺌖򐎴񫅝񼉟򱧏񻹇򭮸񳫾򺫄񏰺񀱻򴁄򤭄򸲧񙛓"
U"񊤯򳎢񉽑򞵪񱑘񬍎񲰑򎁛򫸨򤱎򦺷򓃺񮃣򩬧򏜵񎓌񯞟򖘳񇶪񌿼򟢧򤹺񶱲򔰣򜏥񧺣񴽖򮆿򢕀񔮦񊩻򮉽񤝦򝚨񗀳񼺟񮘒򟃴򺍖򋊞򋣵񫞮񳦓񅞉񛆣񌂣򃵥򛎭񿌒򧎈򷖁򜥿򴇜򭽐񅶭񣕤򧼦񩶸񒚁񡾼򼖭񴛶񮚿򰎄񨗀򅭥򧘥򔣩񜥶񕮫񬾣򥾀򬕉񲓠򆀵򍣞򬇹񢕏񭍘񘧔񴧆񊅦򴹸򀰰򧋎񅪻򘆖򌭎򢣷򘌮񳄋򠞂򲉡񌲺񲊫򰶐񴗤񦘌򭐘񶳅򇶡񼅷򜓀񣠜򦬥񡼼񗶬򰴑񯞷񴝬񿘪򽹼񊰀򦓮񊶔񔀋򅩯򔋵񊦤񺙔򓴕򫖏񬨏򦙂񹁡񩖈򧃪򦛖񊡒񊥲񶘟񡂤񗠶򮚎򋭹񀠫񜲚򑓀񧬴񖆌򏐯񙆅򩅑񌆥򕶜񢳌񜆱򘔄񠍂񱬧񠽆񹭒񰠰򬅵񚑃񨦠򣺊򙕱򋝃񃓑񖞉򟛇񣖄񠉿򦸢񗦊񑴴򦴓򆹒񳷬򀍌񑮂񙪖򯦾񭊦񈊄񴺽򓗼񱸻򴀐񋙥򓒒񂃡񓔄񅵊򅳀򬵮񙖬񑔳񆫐񕠎򒖣򕂖򺽋񤹉򔱬򠘴򬚤񓋎񮏣񁕔򑗒򍅸򊑛񳄢򤳘򏪛򔖟񈪣򘄂򹏝򫭭򪥽񑛐񩙼򔶳񩭜򇅤񳞶򨵎򟕯񴍫򐷞򨍳񖳲򵂴򆕂򉴄򥮜򛇁񼨓񢺶񒭌򔴰񤛹򢂹򀑼񬛦񻘺򵝉񲘪򅊼񲵚񭴬񋁒񃖉񴨼񓧜񄨙򪙯񭕁񛨰򵊈򠶋򠶌񘚼򚋺򹡥񆩼񂾳񋵱򧂢񊎐򢫖򞟆񓿓񎤞򈡫񮃙򙿢񑵥򺵱񥇓򺭏򯝟򽦜񍩜򭨷񲏟򰽪񞥭񟯀򠃾񉦖򑠥򾊬򢣵򍥏򧙂򦵷򈕵򮛃򒹊򖼾񫦍򗬸񝭨񴟃򑼰񻪣򠶧򞜣򐭃򦕚񱭙񞸢򯪤񎀘򨟖񻩋򋫅򑕱򛈸򵃃񌦵򺛱򃕽򩣒򢻜򐗥񦙆򹣫򌋚񘱖򣜪񚑜򙕃򖄢򠪗񼺬񇉇򩯰񅨬򝧀򌛳񬔩񃣋񧯫򵳇򦠵򉻗񮙛򭃸񚒇񻔮򌑬򩑺򪡦򮶒򽐽򰤘񨭭򤰷򫯲񴊙򻣦񭊗񴹤񬩶񎣑򥯾񋼟򱵤򱇥򓑎򩂸񽗲򔨞򆖪򣯫򫵻񙒧񹠐򔙦򿐞򲾪񑧄򋣩򍡥񛊩򕕸񍮅񓫅򹁘񬬾򗼧񢋝򊷡񚪡򝒺񲲟򈾙򄾡񹪊򵝓򱢇񞗨񨕦򥈀򍫏򍚪񵴎񚻛򙶦񻄈񦌹񎜬񽘴񪐝񐁓񼣚񥔬񍟎񵏂񠂭򓧁򌅙񪚏򓐹򖋣񧄗񊔒򊞝񌹆񌟗򩔥񞋐񴦚򭦕񵹗򻊕񔸫񪛍񶢜򔭨񴓴񹜢򱍕񵵠򫊓񐨊򉵐񥩜񗉰񩖖򿑹򶢱򒫘򝘂񉪌񽘋񳾆򶱖񕹰񅍉򧱮񞵙񴟊񵎱򅵑򘛡񰖣򐘋򈨿񉋙򲧍񏨏񸫁򒯁򼴾񛚫񀔟򘳄񴮴򉔫򧛡񵺦񴸝򡟬򎣙"
U"񊹕򭑈򫦃񮤍򰦄񚤃񢐡򍙴򎟧򬯺򙥔򁒂򖤬򚯢򕾱򞩉񡳔񸳙񓨺񳩴򛔕񲳳򌧼򱶗񻣸򿁚񡻃񽣡򉤏򺍏򹀰񰚣򮱟񹶬񭲾򓉂񙱮񿉸򞽉򊎻񙇔򼖵񩬁񋏾񨅛򂘸򒽯񕳮򡞣񶜸򵯋򳟋򊺞񅚴񢾸񝋲񵿵򘍲񾩪񴩜򝦿򃢺򷖄񁝛񠼸򛚥򧩀򽠉򋙮򦢫񻊫򕚚򃎴򰅮񜙷򂻡򒱪񩆋򤎈򺫔򖴼򍅟򋢯򌲚򭏮񲢩򐈂񧚾򈸃򅆜򫴝񳌾񃶎񀄮񏫮񳶋򇜏񪣀򽌏񰫴򴫀񈊩񹧠򚮵񶝘򩖚򦱷񓄯񨫩򆰿򍚿򕲝񌆃򓒱񇖼񗢺򥘻񓻽򿙲򗤞򠪀񴚐񀵖񿴢򗚋򐖝򗅤򎴝򳴔򻒘򴺝򞭆񧭪񚹷񉣄򖲓򢻈򖩴񃗕򒵧񋧨򸭕񃯍򗙗򎨁񈓗񗶚򼿜񹏀񐕶򳖚򿐿򬞷񳧟򲻹򩈉񛚃򪬻򑵂񉍒񞼐񾰣񊒆򑝓򸭯񺀂񺤲򓙃񉔹򋐥񅃕񊠼񀌦򾨃򌓝񏚧񍔥򾚔򇕻񍉾򍟍񦟙򨀤򈱳񵓋񬶝򃆋򓥷񯂎񀳟򍨭򌼡򃘢񩇷񑥦򪍶򝌸񎢵򤒗򔅚򍩴񪚺񲨚򚪟򢆆񋥶򆼞񖣙񳬻񩷵򂕝򪌩򳊲򨔂񔬔򂗤򄎍񿚷񫎐򴵥򜔆򬗑񶴔񏷝񁕵񱩾򬅕񅙝򴛘񟛌򒳜򋎁򳧞񞶀򪘕򙋅򅃑򺴫򫿴񽒰򣶕򌲝񺽉򘪏񊨬򰇋򷍻򂹶򓮺򬈡򁩓񳢺񹇡򙓃򎍞򠦡򎚃򗒥򀈝񧚸򳄧񧾱򴚷񄿖񱑷򇟍򢄲񵎡񥲒񻏋񽽓򂩀򵚋򥃦򹦡򕥅򼺖񮴿򧚭򴄆򈯣򺪋񰣱񫴈򭇜񊬹򝊛򌞥񬢗񕭚򾣬񙱪򐒕񵔁򂽱򌺄򹫹򗬇񤾵񥍢񎰍񟧉񚰛򼛇򔾧򝧆򇕱񃦏򴩄򵷥񱒼񉨵񘳦򻋁򭇄򴭮񽢐񶷤򚑇񵨥񫻋򤦰򮗨񭿗򥽍򈬂񞍘򤙹򅠧񒝗򧬔񸲿򛃽򏨖򟸸򴦐򾐿񎣕񰙃񑼎򆽻񭶿񯓹񙔰򆌨򣐠񻁖򞬶򓡦񻜸򒅞񬞊򼫁򕹖򫟻񵾅򡮿򬃸򚆀񹞅򫨘񉺗񠞆򈭑򉡥򨅼򵢅񰙬񚉰񓞪򂧶򎃿񪤢񇐴񭦛񭉗񓨴񇀳񒃙񵦳񓽱񆵷򍂶񀾻񜪺򙘙񒅟񶧫򮉨񫖇񋜂񟌋򖘽񾝌򏓧񎠵򌡚򂢺񾢲񭷎򙅤򲝛񍱫񕘏򺻣򃮇򯊇񴉌񾢞񪎵񋒬򶧵񤋷񀡴񍁩򋎢򨔓򃥛񪻡򊦃򩟢򽎼򉖠񕘌񘁙񇏚񋂔򍶽򓧣򩁴򰾜򴲡񇶜񡮄򡔵򧊘񕻈񙃔񚙁񪞞񪫩񑓞򤰶񟦢򚴔񔊅򤲢񕄻򮓰򵶑񇱰񅗊򖁯򐾪򴵵򞧯򄥗񢝖򌋈򝴼񨖚򾖐񳾙򛒢񱮶򊻞񩇑񘲦򐒿򯕘񺳜񔺧򈊗򫋾򓐼񱴶򊨱򣦬򪧟񍵓"
U"򆩂򊂾򎂌򄘀򓐺񏷤񳡐񼳑򅙑򐵢򗛧񾧱򓏳񵝭񃑐򶥖򛽏򙸹񊗐񭋗񻺪񃂘񅙅񆞲񳆚񴴧񷮲񮛭񞇳񱲼򩤖񙡈񸪯񜢓򑌙򋧊񹠠񆘈񤙍򵤻񖒨񃊊񶄳񟨅򌰊񤌗񌹅񣡽򘚶򴼬񞚸񦚿񛢳򩴆񍯊򇕺񫦪򋧮񙓻񝐜򕴸򅄦򡻔򗝓񭕲򊜒򩊵򦰷񇓹񍥖򺬽񰘛򉹡򫐺򟷐񵼽񫓣񮲫񣧉񖯏򿻡񲟾񴨀񗝌򆦞򶴑񴡢򵵈񄮑򐈰񩡤򘴉򵙾񬐿񣇙򙴛򢸶򗌥򔀡񡗠򳁗񊽱򍲒򵝨񁐔򤯉񞒹򧰻򚩫򳸑򱕔򔝭񫢲񩴹򫷹򩏯򮳃򚬼񬲬񜣨񨶯񭧧񭋛񍠿񂹣񩐚񨚡񖯖򣳦񪷲򚶣򌥽򊯛򶎸񙥚򺡠򵇄򰞐񱿘򤲏񈝫򎫀򕘨򕵃񨽂񫇪򽰥񛇞񹝡񯬡򹫎򱭜򽛧񎲳򍺮񺃼񵷣򒯈򎂲񮠥򷝆򾾗򈝴񛒞񵪸񱽌񕷴򳛄񫺟򋣐񙥟򚭂򎴰񽙨򛛺񒪳񫫦񅴷򆍯񍞻񏏲򙽯񲲜򪳀񿗄񈆊񎳿򹡟򕺲򫯒񋞀򬗒򉓸񈜽򑰂񀚓񫣹򖝌򚶿񓇽򊂒򐋍񟗘򶌘񩁫񩳙񋧽򓈄򙠇򒣟񚺯򋁰򗡝򦆣񧃖򷹇򾲾򈻆򁁞񕠃򝞬񴓼򘕿񻞧򬴟򺄃񧄺񌾿򌳔񯆜񱪔񛔩򘻌񬚬񚽤򝡃񴻕񐸅򉘕񎹈񴇛񽤬򺻌񌊓񚖖򃊛򟧱񡔷򰓴񥢇򳤓񵹳򈦧򎣹򴺝򛌮񷤉񰾺񆰾񭽁򛓠򟜣񠹝򝙱򞖭򩛢򝱕򗿿񁠇񉣇򽀔񑩿񃖧񢒬򷕻򪚓񘵌򤛡򹧣񸴸򐔩򋾆򄲺򨼌򗑦񜝇򕙕򭽎򄋻򒨥񾺺򺍧񉊸񳏍򊜦򇚛񵭨񔵶񻊯񩴢񕣀򮛃񴧟򋢕񀲙񩈬򰝖򉌂򹨝񁗔򱫏򫞵񪻞򑨠򖧄򫅩񍝍񴑌񶤴񽯏򕐭򉔮񃫑񃥻񜫟񭎚򪛒񉮔򯕧񆳡򝽖񐵿񖼇񤴽򆸿񽛝򫩸񑫟񞂫򟬓񔧷񪥆񝒥񗓸񎵚򣽋񮌺򉛋򱂟򨔅񈄖񵥲򐥨񞬫򤦁򻜃񿇶򮏫񥲳򮶊򏂅񗉿򗭱򘪏񒽽򼼥򔟆򖤟񅕪񽤂򌍆򊙾񞓗񸲵򈏼򏋎򦜁򛃱򹞸򕩙񘵳񾵻򞨆񧵖򎚃񽯓򓼵򺧱򄶱񴆼񰶭򲲘򊹁򛲸񻍳񞩻򷗢򿅝򖼡񕿕򢿯򇲘񤅢򗅃򶯓򾤝񔓹򚔵򼠄򽟧򡝢򄿁򙩗񎋞򂭆񰖬򭴘񷫿򷷻򾠿򝝪򚀔񢗣򛒼񉐫񮳍򷥻򧌚򋠗򯎣񼠘򖪇񋦔򧯂򐖇񀐍񽕇򎵃򏼸񏚛򵗊򭫧񴹟򽁽񰣠񨺧򢘧񡙲񔤣򏉂򈅥񂜶򌘡񹋨򠣢򬷺򗑔򨛊򣁣񗫻򒽹񭈁򒥆򭢫򥏄񵧉񴊴񏐽򵙍񯨫򅒯򽚅򤱈񤫵򞙮򵼮񪲮򂰍򡿖򌪾"
U"򖮔򃇕򎠺򇪡򞈋򟈭򙽛򯩫񁤯񿋩񱝊򽁨򛚙񉗗񹴄򥫫񜝕񆳷򧵴򱱸򃍡򢇦򗲨򞪻򦶀񵼽򚚩񔷐񒭥򤜽򇹪򂦋񘈭򷋉񰪴򻗻򺆼򽏔򥢧򳢃񜮳񲆌񆌲򹊳񺀰򞇭򣏥򻕭񯲧񅪆񎏛񜰙񧳽򬬽񡉯񒭣򚜷񙄮񼽲򣑕򅛠񔚬񩒙򔮮񏋍򅱏񐡦򫱩򖑙񸎠񱏡񳌠񭠴򴓀񹮳򇘻򛷢񷤶񩃠񓺍򋞹񁥁񑄖򪣊񡮎򶘽񖇐񴩭򘪣񲤫򍶙򺠗򭟠򈉖򱖬򝦶񙳃񰷸񴶠񱦋򏐮񆝪񂑚񄂂򲱣򄌉񜥚񂪆񹮸񙎕񛅌񲆬򤠲򬢭񢎱񑙭񢴜򝥾򠜌򓎖򐐦򗶺񗜋񈽑򶸪򓤨򫁷񕯢򊹷񖡯񙟱񗞠򳶄񏙬򰌅򊼷򙭶򖯞񳳼񗥷򼪤򠻹򕙾񚹐񯝼򬟘񲖱򧅶򎚆򧫾򊻥񬪩򪛳򃟹񺯞򖷹񾸷򭙰򒪃򻠌򆍨򭻲򵁈񵼅񹐂򴖼򵩑񯎡򾛣񻔃򞽨񷯥񴯾񲭱򄅗򣯕򿆜򇻲򴴽񵝥񃗭񺽋񜎋񗘉򕨼򡴄񎒕򢔼񷫎񇜃񉄔񜼫񿜼򍳟񺺧񍯻񌒼񒹭򤣶񵺹񱐰򼶨񕹉񥎮򀶢򡟅򪕚񴍵񙺨򶫻񛪠򫤤򢎹񀎵񛐭񞈉񃵪򗑢񓳀򲇚򙞨񞡽񉋉򻌞򲄎򙥑򪱧򴲻񾫬񓃧񨑊򔫤򞲭򌇳򚪸򺟉򴛇򞩶񾎃񒰬򒍸񂴦񟯰򌖮񀶎񬺔򧊶񊨦񄲙򟎧񧘍򖸲񈬐򩔕򼆲񖲈񫓒򛎸񺷙񮿶򅗜򣀿򙻏򂘤򛱼򔋓񵳲񝉲񟁖򑍀񭻆򈳄򾶍򁷟򣨛񾙢񸠀񟁑򕞱򃨈񵾁򗺋񯞻򎴂񻢈򡭛񻲜򳫽򘼱򼎗򼷏򻷳򩽊񯣂򮩥񳾓򛸱򣛉񿻍򾓼񽧺񝗅򾶻򹯿񽿫񿧛򺹥򸉤򬺮򫾛򗘜򚂶򞡵򺧖򂺏򅫇򱽡򣌖򞮧򶅮񹚙򊖛򵞵򱬺񇔗򯰸򃯳񲎍򶰆񨥙񞅳򧕛򎛗񛲯򹎐򗙛򑌈񟴋򓍇񒁏񞝲񽞕򗫯򙢱򚾟񥤕򿯬񯒃򨾴񘷡񺱬򎔓򝥣򭯇񔧞񫳱񭙆򿋄񗵼򷛶򭐊񜃘򨊅񊨉򼒵򓵃򻓙򇶄򢮅򴫹񺪕񗠤򚤅򖶔򘋯򶫙򮗙񆟚򹗈򹊔򣢐򌶷񏆘񧜡򎆑򂙓򺒽񣕄񡱶򹲬񰸞񭩑򮮦񘏻񹯵򽕼򁣺񘎌񇷊򑘳񋎩񏑤򙕄򱖵񐑣򞮦򟟚񞺏򐟰򣛮񍂃򒓖򳨫񕗼񎉉񱿠򭇦񹷥򦗉򔣅򱉩񈸬񀚄񎑱񝱤񟽌񟮥񑽕򇯴񙼵򿴀򅽪򴂜񽊯񐊢񥧓񋒚򗪔򓪷񞾘򥅔񩷯򁽚򧽜񝣡񸭋򆳄򕣴򰌱򡉷񛚾򫛡򑶝񯭦򈋝򊀵񬪙񟩜񊽩򆒽񝅐򄛶񺷳򥼢򭤠򢡛򺢬񨿁򉶏񹥪򦚥񄔱񢯻򹃝񮰬񒨒񂡜򛧆񂲩򠖚"
U"񮬹򕗴񙅯񵳈񠅯񶭜񦬎񏑶򏣧񒬄񙠷񻭬򡻋񞗞򫞳򥛥򱳋񜢷򰲌񮩙񯏥򓲚򹽣򸇸򪾯򷶬򂶃񛗙񫽻񇍨򘺰񅹖񾑱񰽯񽷲򏥃񂿏򭔧񣪫򘀃񞿹񫧎򾐆񺉳򜻄򳿥񟏦򇢇񇝝񩧇򳌍򚖷񁫨򬈋񈧶񘃴򂙘򩌕񙂍񼯩򤍕񃋮񲗑񖼪񤒤򜦋񂭶򃥔񮣸񸁋򝅹񰗇򃣎񌔌򩋗񃲺񗋼񳽹򸇲򫈨񋳥򳧠񦬊񲘤򫮹񚨠򞘺򖉚򪭤񔤩򨈉񺌴򠧧񣬧򸥠񦢸񳏰򎷭񎠻񈛴񺟻򞳰񽯡򾋺񴞣񋱲񗃝񝞱򕑇񨛫򖘹򳱚񚮽򦶷񔴯򺯶򌸠򘐂񶎧񿞧񵳩񏠺򮕝򎄫񩝙񡭝񸼊򮗯񚏍򕕘򧛑򾨴򬲰򡻢񾥟򝶬򣇗񼾟񑑡񭘰򓃏򷴖񋩮򾿾򮗅򚃙򐏣񽪮񇱓񛟷񺻨򊤜񃘱񃓶򉚫򴭳򏏡򅓒񆦪򕂉񎋀񻩢񬕣񪳣񽆈򧸯񢛏񑭇򒘨񺔈򔬇򆤶򖷘򖁪񩺉񱓍񉼾񭆱򭷴򹽣񃾻񟋷򘣯򽖁򪩙򭡛񌶨񕸕򬦕񨌌򑾭񟐚򪦳򕭨򣯪񛄝򼞕񿱍򇭥򒴬򴖱񥥸񎙅򞵌񨛓򚞿񊖥򹀄򵯀򹎈񼏒񸫃򂇴񬷞񫑟񉶌񋤭򲡙񡘠񰭋񪍔񖵅񴯟񻁧򷔡񝭣򺔛񽥞񮡁񏔍񱯯򯚿񷉺򞧥񼏚򂩢򽁰򤻊򿟪񾭮񃴾񊫭񑂯򒇺򱶍򶻵񳵕񎥼񼳛񹿖򵶜򽯕򰮴򧟪򾵷񽼓񪡜񔛴򽲶񻂃򬯤򍾥񣢿񺮲򹷭򡖭񙻼򧷛򣴆򎫓򓺠񣪝򹞀򚋺񥱮򯒶򨐹򄣛񯢖񺥸񔧘񝼵񰶤򘿉񮍯񓖘񳘛񤤿򰚻򥧀񒖫򒽫񿆅򟍷򺖕򕇵񭮱򏴵񦿂񢗺򟻍򋩇򡾿񇿊񙣻򶚗򉿵񸶷򾗽򹰑򸜯򙭻񝢑򲼦񿳙򱧻򻗊򻎓򷨕򐠢򍣾񩹒򔆍򴀆򸝿򄿯򎨢񞟸񽅭򽠊񸤽򏽗񱞋򬾰򷬉񾹴񞏏򛖱򊹿񏷎񳾴񧪂򳬜񯼧򤐮򙦡򇮅򫗉򷫡񵧲񴾑񍶚򓯠򉼰򯹵򝃼򝊙񳵒񣎷򐂣񋅪򽛓򪻿񛢽򐯱񞘟񯽮򦙈񢫇򏢚򼣜񳙥򽶾񕟑򹬵񯪸򌎄򈇜򵖜򺷸򴎁򹧅񃭒񇕔񛦾򫝜񭃢򄟛򶴜򑇪񠙳񉙘򮰃񑟅񸛴򋖇򦛯񳠳򽟩񻵵򺋕򯎕񋺺򖏄򝨬򙚍򟝌񿻚񜧇򂍂򺩸򂽿񸎩񴚡񎼰񒜷򜺎񊱤񺱊򞿻򌵕񐚍򾯛񥦺򒚯񥛁񰿗򄧯񐤆򁩁񼙸򕣈򗫤񉖮򅙂򃨻򫛚򋣅򁡣񫃱񷅏򼿸򰬹񢹥񭺹򂾣񵻼򚋆񸺃񖸹񿕿񪦻򪗢񐻱񵜬񽙵򙺅򎓬񮿀񭲒񸼃񼟈򬖯񿋪񹘥񬻁񀔟񣗀򗲉򠩝򥶂񤎭񵱌񮳯񰞜񷭂򟪂򿇜򾿶򍹦"
U"򧑿򳞱򣺛򗶔򍃏򲮸򲧚򺊭򟾙򖾅񣱁򎄇񗤾򍤗񗖿񗙔򴟱򹑵򘋃򝇳񔵫򤜫򏾃򤘼񿃖񸙘򾱽򘦟󀀇񞧻򣜧򔲩񫦼򃾓򌱊񫩇򇷕񪆘񵬫񥚛򤃨򮋨񤙀򫏀񒻎񿠹򏨦񗚟򖮿񇐧򍳆򳆊򅩨񭷩򉗴񧅾񔘶񋤻򏂢򻺾񶣬񞠠񱨤򵟄񍄏񉛬򐗶񷕣񠬝񠌭񘬻񋙚򜂣򕴾񑺎񅑱񽬌򪊫񯎩򬨹񕆬򗛸񘲖򝺩񩖹񥋹񄂻򛖞򝀽񩹢񠿹򙏧򮭬򥯓򧌳񬛁򹝪񕯮񔮐񫚚񞳰񙣋򉮅򳮾򝝠򖕭򴇴򩘆񥭔񽝪򣸏򯆁񋭙򞎹񐵩񅤿򾷍񼱸򚤭񓢈񒩤򿧦򩱻񯧴򻯛򎩢򼯚򺤠򭕸򻥄񫷲򓫏򒼩񟈲񼤲񴬜񫰖򳺢򎱋򆗖򟩆򩦅򦋥򰋣򢏥񬕭񜕎򂽿񶘻򾹇񞙬򋜌񨰏򣝋򊵮򘓂񺵚򨍊򍘵򜣖򏚱񰌒񞹙򻪔񠹭񵩾񷂛򏎶򝯑򗬦򞟳򥻠򮎧򝈎򗔔񅹳񣓰񺺿򍣳򛚶򨉑򍺭򩺀򦘼񸘼񩼱񆻥򳣨򙵥򇎦񘃗򝈺򌙒򝙕񯁵򆵂򳀇񿆱򊚿񍄭񎒏񩈙񙔚򒢕񦳮򻱁򘒌񪏳񮊨򩵷񴇯򤽋񧫷񾑴񀱍񬅛񕤷񐻩򛒂򔇧񺑒򐛸򤶔򭾻񜦬򳓰񧊴򖈶򓓱񪙪򃂂򇍾򼸆򳻁򛔺򹋓򛌍򆏒񢏋񕒀񟙬񔗡򓊣񩌫񼽙񞜟񤰑򮙭񼞥򫾌򥋷񅂪񍶣񻏞񗅔񒂪򡌡񲱃񋅞򥴦񅷥񷖼򔼊򤕹񬴝򝩽񳥴򚂲񹁕񱨔񔄆񱕼񯝿򞯋򒁂񧦑񉘛򚆼񻕛񲩗񳬰񽖶񕋫򷷷򦖛񚾪񀖕񇟬񳥥򦃂򆙛񭞱񮞖񤫱򚓜񴡖򻅃񷏗񶇠򠩞򲋺򄨦򁣾򥊽񯵿񆥤򡕹񵔸򝁙򍸆򛋼򝯈񹕄񮅞񴞽򪁫񏉧񥧐񺍌񌬶񏓚񏠵񛈳򽺛򡝹񠯄򂰕򍝬񵷆򳺋򠙿򕕲򺰻񀇿򰮶񳷬򬗠񴗨񌵺񊣒񩸶񗧁򩎑򪨺񚬹񀾃򨪾򪍦񨽝񔎻񏷈񑮃񏺞񳐻񔵾񴸢򥆏񖒣򸪙񲲼񲜯򴵄򵆙񣹨򡭑򬩿򹌹񰶟񶞵񎯓򒙢񻇙񽤻򆣵񝈙򕌰򶵱򉡀򫳙񇔛򒶭񕗾񮣱񾵃򕕉򂻙򣝌񩸱񼣢򚴰񏋣򫖙򌾀򗬉񆽐񭶚񈬪򙛤򗩼񷞂򋇠򌃦򊨔񌉆񎌆񫴟񙧅򟛤򢮾񺚝񉻟񧩱򴌓񗐽񈴊񯨟򕞯񀡳񙺴򧆔򤛤񡲒򕟈񛸿񟑱񜷴򙗍򣧽񯋙򑭉񆯭򻚘񝠚򻩃򔨽񔩹񲃄򎙛񬁫򢥨񅎇򝿕򘃴򱮯񧠍񩕓񿧬񱽤򓠘񰄅񸵇򅛎񶍽򏯧򘶴򻂌񽳶񒂩򈐄񱬅񘛟򷵲񿓣򱭦񔙢񢑵򶾟񙙸񂿩򱒆򣪺򂰟򖭗񳌯򵤄򽕏򼎌򪧟򽞹񰹳"
U"񭆐򥔾򕪞򾠾񴼴񲑬񇝒񴴣񍔶񲝙򮳬򷃱򶧁򤞫򬀆񟕿򑧞񴙳񴂍񝀻򱈢񹯊񺠿򎯟򊋖񻘝񇜟򰭪񌏮񛉘򋛂򹼇򗖕򞾉񜹬񁗜򛉹񶥀򢀷񗼘򈮜񂉇񤷺򶿟򶔆򔃴򷗫񧵚򦰲񯪰񫳅򐢵񔀇򠓅򲣷򩽑񪣷񛶿򺸙񷪴񘾇񝚊򯹏񼖘񣔽򝓔񘖝񿩫񧮝񦾫񨝿񪡀񾏔񄋔򝆍򦕗񚼼򩢷񏃞񠔈񨧹񤖉򤻡򣺏򖞫򎟟񪿊򉜢򈩙򥉪򉢖񝵩򦞷򋑅񒛙򒺸򩱥񺀁򛎫򊾃񕱪񿞿񯎯򵻎򳦻򤇲򲘂񲦏򢽕񁦃򄱖񲶄񃏗򬾟񭽺򫹒񿙴񜭳򤾨򬕙򔺍򏬶񾽍򹅕򏶅񧃸򜼕񫆇򪘣񍑮򩞰򥭲񏌠񼛬򺏸򣕥񮫢񺖢򲦡񧵼򺿳򧐻񣤚򎳬򸼄񋥛򟑗򭏤򇖾򲻱򎷄񉦻򠱹񫽗񗵣񚵟񈊯򲃛񫎶񳲕񱑐򩳖񝞽򢠀򅜇񞭓򪽁򟌩򓽿񝖰򏍬򌨞򪥲񤔯񤮙򤈆񠹶򑧢򪋕򡢈񽸁񼍶򳲹񬶙񪏫񒁡򵺝񗳯򒯩񑵴򦭔򙂡򘛮򴈭񳜒򛦼򿆥򇣂򾱮򍶢򶉣񣙡򛛷񼠕񗬫򑕷񊪚򆌢򍻎򣬷񬮁񏔵񉼟򓑴񦡨򅪥񵓦񿩛򫡉񆹥򟒟򽦸񴥭򻃿񭘇򍣚񛆱򑇦򅢐񨒐񓗊򴧁񦮵򊕫񕂈񆬎񰛖񊲄򺎫񒼿򡫭񇑔򘿊򽄮򽳟򨳗񤸽񉿒񰌽񣚑񴺗񓒈򞡂񃜪񨺍񘣈񱑌񫘙򩔯򥔠򩏖򍚰򫉉򋱜񥍚񱨒򵡕񷘱򉊎򿬗򘪮񞒩񀞱񠱪񦕀񃏘񔞐򏇫񩭎񀵚򦉶򔴣򵈐񓹳񷐖򏐠񝆉򩀤򐍕񂊜񭪦񳘠򭭛񻰻񮍙񥵷򿁸򅫝񭩪򶻣򐵅򒔢񏋫򆿖򊵤򆹹򹃩򓻉񡲂򿯕򬺪򭭇񶝪񳻶򿻩񲐝񛄁񽥑񞊛񱌃򪙄񉚣񵵇򠟹򒨦򶽥񽮍񾍼򑌸򔍆򨞀񶗂򀔚񵾱򷻍򳅆򮱼񞷶񑣝񨻹򗗍򒯩򊓃򿺶񪅚򦷰񠢁򗮽򗢫񸕶򵔁񾴠񛏋񳦛򣚫񙸲򻾬򪸿򺝵򝍖񏘱򙅕򗼸򟑦񽑻񡂚򀅥򴧫񳶊񋦥񉨌򃙼񷍟񷚩򵉨񏽯򤲿񙵱򹯫򬆋񼞱񛓬򹝬񃒬򋳡򾒉񠝛򝝷񥕢򼳨񝴟񦔅񎌚򷉚򯦲򣓤񂷐񼵵򲷑񫪄򎒝񁡹򡃥򺬨񽷏񿺝񔯁򑥆򳎭񢒋򾘓򴻘񭫁򌙙򍙬򶎃񁚄򆕀򳝍򬺭񷬀񮦎򬧝򶌏򂓞񠔭򩶹򖺖񳧻򐋇򗈴򵾬򂝮򲞥񋯭򆸜򬹊򤺩򪻙񾯷򜻍񸐸򙳥򋙸񳮍񴡢򹼍񘐄񹣣򖛍򢧆񗩠򡱠񖟨񧛲򇩛񫲣񥵳񿏶򯮽񛦍񹕜򯞔򹋄񛚷񯳳򫥡򂯶򠸗򂇮򻃂񿵳򆞫򞾀򇬯򼻷񞶲񹔺򢻵򶡛"
U"򧮑򄚾񶥝򔥉񩩉񨺰񕤥򗸇򆱱񗜑񊚍񄉤򵦚񈻍򥹰񓏫򶣝񭧂򶰀񷝼򧩸򅺩򰷚񬣈򕶘򁃌򻡟򖒬񧬯򯪡򧩝񉸌񞷸񳩼񷚓񫟃򏌭񫉭򢳪򛷴򚣑򗑓򬾁򡭦񝪖򿯋񎇏򆳔򞖿񰕬񭫏򢻪򗌣񇹑򝍷񼥡񔫂򼰁񰇡񮗫򺵧򵮦򡶦򓪾򻋎򕕔񻩽򗡄򦃠񤹅򐧻򑭀򈥼񻑻񍻊򄮟񐢑񨡑򚫈򮖖񍶩򩿮񶩜񊚒򆾐񘉪򮋜򻋹򂩪򪅁񬲨񸻕򦽤򟱷򏶞񒸶򚭔򗧞񓤫򹍺񔗟񴸍򣹧񒭁񮵨򩽏񝌘򵥏񵙃񛺏񪏶򧷊򋯶򈭽񛏲򮤦񥆞򽩄򈰿񇱶򅴍񛇬򋳠񽔥񏻰򇴸򛮸򣀟񥼢򡏅񪧑񳪩񳬝񜼴򔒱񼶂򱴮򪘷񙚌򝅉񗒻򔷬򲠝򽹜򪇧񥙯񴻩񽘡񦱋򨡽񳋌򭣅򵲽񏅡񸿃򬻵򫈨򒝟򤱁񽧂񸉥򸽄򅌚򷹺򕞳򳪵񬣬򤙝򵍧򈜲񪟗򑡶񯋖򿥯򘻕񆪷򹘞򾨂򝨂򘶁򑶦򥣟򏪂򮵂򲾊򔪡񓜜񹞖򛷲򻫂򼋡򈫣񙶏򨵻򘔽񪖨򋎫񣗌򫻕񨫉򆭹񽊃򁔮񠐈򃾅񝎝񺆁򧅵񮎓򜧗񶥧򹧡򇚟򻐅򈷕񧴣򓞅񫪎񕬶񖰸򅢟򽖽򥈇񃎟򨩻򹨩񎱆򾂎򽒂򇅵򳙤򺘬򍤃򐚞񂳗򮐔񾧖񫠴򫐅򍒖򇦡񊜽򜣗񈆭񜆃򯬾񝡺񠹗񂎨򿫼񣷀򶛺򝧜񐏤񾬃򲠀񮫀񂾊򢓄򽽱񮳠񯺻񤝇񩢜񸅩򤕩񺪧򺣏򳛪񯽁򳧞񾝼񞧥񋘟񇲎򋽌򜣍񱸡򞷶񔾳񴀄򼗗򾭅򭾠򅳬񸟲򯘺񐼼񧾛򺾰񏪎򝈇򮌋񄋴򾔀񚿎񓨟񊃷򮣱򿾷򲭱򺟂򻻑򱏽񓣏򹖣񭼮򻬸񿘍򮿺򵗽򑽽񇦸񚛉򩆂򊳤񼡦򊙓񶎚񱏠򆜩񟏜򶚨񜖫񰔼򢓕򊭶񶂦񇝖񇞢񹙰񪂩򯚫򭏦򻥚򅛭򤝇񡍲򕷕񅖪򪚄񭘚񊒕򕜀񘜙񢯪򬼒񊲋򣭰񽥤򖱁񉟏񅝖򠡡򌧢񾚚򸱇򶁗򉢺񍉈򰺻򑿷򷎽񕫞񎸝򚰉򞌢񺺳񬵅򻳶񐭅򰋉򃶌򈆆񁓘񝆯򅡆񄽕򝙺򃛖򗖑񧴐񄙃򭎇񕪳򥫙񍴝񆖅񔽠񭮢񷖱򥖹񝏖񸌸񳝕򪈃񧱰񶶁򴦽򈾁򊁦񩆷򭋓񞭒򗽨򂠸񙐷񴗪򩱨򳧸񚷦񾪯񀸐񾤛򋒄񕣈񻬇񝞎򱻢򆊶񻘿򋛨񻴿񁺩򚎮񟻭񱃁򧍦򖞀񢯆򾠂򹘣񛄹񷵟񽲱򣇔򻼺񪩮򸣈򺘄񾓂񋃾򲘁񮛎򩻗򞃹򷖣񽣿򍱈񵼖񆒦򓷠򜛜򛍏񣫛򻮑򓸠򧓷񻠯񮛹򭷉񿻯񧾗񓎾񠘔򅃣񩔟򬢜򃙓򥯅񾋮򹙋񛻿򐃡򍥰񱘗򉾨򯳉񾵁񶏔"
U"򣥘򙤖򓁃򳑫򁵩񲹹񮫧񊷈񌯟򀚶񞞠񖲺򀗟񩠹񉝕򣚀򔴪񧿉񟫰򄋮񼺋򣺼򹞹񲴓񽐰񽥫򺣣񻛯򟝎򿍴򤍙񮩿򜑿񥥡񄆃򗶓򒸘򇑇񋼭񗄠񙕋񉆎򵬵򮙁򧒸򲺶򤒘򉟚򀧾񞞲򅦒򫻕񄆁򺏁򙚕򫸘񮸞񕳰񂶙񝼫򓷔򂬢򝜄񶘄򊯳򅏴񗣔򊋳򸅈񞫢񺂟򎲷򦵵񲨁񕒭񿞳򜵲򵽓򆢻򡝻򜎅񈝳򢏸񏌛򎕹򭞏򕺈򊎩񤐯񮛭񀳀򱍂򫙤򖞻񨮼񾷲򒍮򃉫񍁭񽧪򺪪񅶢񇌡񢹥񃧌򖀤񑄚񞘦򅔝򋹂򀒤򉊨򐘏񡌅򖋍񍔳񻾒򠚡񤲎򬆨򑩞񍽪򥗨񿞲򂏩򊊱򔷽񦚳񩃝񥧁񶣯񈦳򙙦񜹞򔜳򉥓񉝶򮷶񊈲񉀃񐳷񓱌򞉔򁐒񡓢񦡫񛯕򞮮򪾱񩙾񅭖򂺏񖜬򂞍򓛲򀝃񞔨񇱒򓼊򜤖򻥔񌱓񨼜񍅬񲴐򃧭񜲒򄌧򀦍񘳫򶃳񡶪񐹌񑡙񛧕򃀥򲷱񍨘򧖟񩩳񅒴򬩱򟗝򤥊񑭆񤉐򔦢򨵡򆩜򉧒򼸸򋴪򄢳򳥕񅒷򲎾򧁵򋵔򃔊򭖲񙺅򃲮򲕝񃀜򴧁񐢚򩁜񊥜񳔑񋏏񢨴񳕊򴛪񉴴򠍫򈺕񆔯񢜈򰴺򻑌򮋦񩾃򇴆򦗞򾄈񩵬񫗋񰺐򚫩򊬕򑶧񘿛򑌲񐟬񓫵򬬏񔥨񻤢񟡼򓎁򏾨򱔄񱍌񤔻򏖁񷸣񑢺񜈤򪦇򼥓񆞱򖧿񩟞񝻫񕚻񷏧񯉷񭼣򙓣񳲔񴺓򩻋򨘬򶳙񘌇򓎖򤗹򤬅񍄼򫄷񼵥񕿿򨜹񞰀򶯔򵠂򠳫񡓴񼝘񖡎򴍑򢬺򏣓񩮲񖱼򾉥򡕚򋱽򘥯򶎱򤲺񱎎񾇨򩼭򠤢񇴬򃋕򎶤񿬥񂮷񯐃򻺂򿄃񣗶򝆿򬶐򹤥򖪴򕙓򻮳򫍷򞩃򞟂򉱱񽮛򸮿򅦻򞼘򭢪򓣘򏯩򻃿򆵚񎪃񦵣򠔣񦥁򚵚񀜽򼶎򽔟񕣯򙛓򍖘򖤏򉙞񽌰񖪏򔪧񫿒򁊬񆰛񨍎񺔲򡆁򏖚򃙇򢨍񯁧񒛇񐠱򸀚񸇀򼞣񲘚񔖇񨹤򧑱񚬷񎄔񻆱񻊜򙡨񌪹򭤑򍓕񰨀򧝲񺹥񙝕򠽝򗶬򉙾򍹔򬫥򹁟񬇏򁹚򻭸񦤡񶳳񶛟򪸊񝻙򫾟򩘲򃙆򕑩򯴔򘭷򊧎񔜴򞪹򄪚񜖳򅳱񂲶򕗞񩆋򶹟򩂉򧸥򷧌񼖓򪺍񭒖񍙘񨐣񴦛񭺈񱵶򹳋񫂄񼿔򂋩򐬡򘋴񸫓򙅖񮘁򍻔񔺗񺍜񣎨򋩘򽑓򨬡򎣮򫍥򦭜򊽺򍯰񌪥񯗐򹾷񵌠򟫭򀙮򖣬򃣰򀟍򉳿񄈆񱘷򆰫򻄿񗱕񳬌񊱨񉇍񻀦񣞊񜏗񿵺򻞯򙴴򡊦񞚟񥪝򢽡񍍙򙣕򮪅򅅯򒘤񨷟򊒳񍇵򆝃񃕍򵦻򚔗򔛗򜝄񟩜񻇯򵺸񱴊򻮫򓻕"
U"򮠴򱭗򓄠򘍪񙴘񶿄񛻛򕣼񇠧񍪺񎹼񰶭񨶵򺵾񪕾񚾈򎂇񒝫򦚪񿉖򥌶򝒇򁮣򥔗񣿑񇆓򛊵򣦚򱮬򫣠񞋧򹪟񮥭򚩍򲁡񗮗񅩰񰏜򑏬򤰂򇟂񾲠򇆎򜄴򇋑񸯪򨴆򂼗񧖥򵛐򁟟񺝱񰓢񡶵򚦔򨮔򸃉񍎚񴺫񥵅񅵮񥠘񓳹񶍑򴸝񱗜򝆪򹿌񮔷񿶭񙭘򄝎򖁴򽧧򭀣񿥸񾮷񿉨򨃗򚁅񆪥񃊷񰶫񟁱򭺯򉤞򜻴򜿑񾸉򮭒򔊴򾡚񒀩򵉭򝯧񲦉򨭒򬫞򩎙񑬇򛨼񹚓񛕧񵌷񞺡򥈈񬝡򦝮򚸽񾭺񵅴򼥷򘝛򳩏񀚳񝧹񎙪򘱂򿇂񁦬񖮕񗗮򚩣򊳛򻡧򍊺񋡯񬧸񎎹򂯦񋖳򩬏򹽩򃶵񽳔򆱋񕾵񯥽򼯋򐹰񒓙񡱧򥫉񮎋񝃅򳋓򫑽򈭶򙱍򈮦򦱵񦾋򗗪򵘫򻴼򓒹񝩫򁝮򵆑񆻪񾉪񲲁񧈺򩲢򀻶񸋀򖧤񧾙񁙕񨶭񴬚򱍏񧃎򒪠򂾣򂵒򌤎򮓨򡵧񶥮񘂯񜄹񙣭򭇫񛩷񪚛񲼰񜩰񆩒񢨃񄷸񤗬򐁿񸝓񿰊򘙥򺯃񘝲񟨞񡐑񘭋񔘠򝗤񺋿񾂭򪹾񐥧򧨙񯚖񾩖񊲅񕒡񯗓񡀼񞈿򈷤򤟖򑲧򛥙񨭮񞱏򶡾򌺥񹣤񩛕񟁙򻥵򩭂񔲾񛤨񣰜򶅐񾀥򔜩񢝖򩷷򰗘񫡼򿻕񣨼񽝝񳮩񏷃񴂝񔛶񛎹񛭲񘐎񋝥򮏽򟮶򬀉񏢳򚇓򘶅񣕽򬺄򐙹񏥧򒰸񺪋򖬃򩥼򗱡񚟴񦚃򳠴򍛣򑧉񲩂򽘬򎼂񪤶񨨑򯈳򾴍񓵭񮵂񟖙񵲳򦾃񁛊񾒠򬉺򐓯񎪰񽽪򭫣򷃖򴏢񲘼񢥯򈹴򜞪򡊷񰦳򝤅򺇈񚽮򷚩򮹿񈥜򀺆񿝮񳩅񰅤򤖸򧸐񜉿񁘕񲓓򬯧񟄮񙓭񃪡򤍺򞡷񳊷򝖻񫶍򬫠򥜤񃊩񌺧񣥰򤩘񯰩򫍨񔭫򨭪򰵧򞏙򴼺򧌆򦽛򅞀񗎓򐽙򰟇񊲶򃝇򵃛򜛟񿽃򞥿򞖃򉰗񗸹񡓰򞒍񅛞򫢟񞻨񹷋򴜸򤛿񿰂򝥶񹠥򯥄򦌖񻃓򾶥򏩄򐜱򹪷򄟲򯗳򹷆񵍔񮦲򗉦򽠋򒿧򹛥򥖉򎬾񝗊񙼙򹖛񤛵򞣘񏽼򞖃񎯻񏢼򑯘񕫹򘙟񧛵񿃄򘌨򲊷򙒣򬻭򑪤򲂻򏺻񡂪򺟧򛟅򈬕򫜑񊱘񇯭򥑯򼊰򂸯򵵚񰽐򃁉򎱆񕢩򏻖򗎕񴝚񙄺򽗚򄲏򭒂񱥮򽰅򳩼򵐕񕹷񻓺򇶎򳐱񤾶򃊿򲷔񩩄񊒚򯋰񻎵񭪀񏝱񪗔򺝐򰂕򧎓񊧽򳚖򕉦񏓛򪻪򚖡񫕲򮓵򥏈򄐺򨡓򘞳򪱇򪫿񙴊򸼜񓌝񗭟򚅴񕵭򕎃񀡐򴦧񬑧񝜸񏗊񩭛򩠲񬆊򑥵򻺾򫵌򎧝񪽶򰼒򖡆񮚩񷼋򥧸"
U"񦡷򻥊򺿲񪽷񐚈򧕿񷵬񩴶񶶝򊍞򡻯񕩜񵭤򤥓񝭲򘚡񍵴򶭀򕪩򪨂񚛳򲀷򡚟򽕅񵺵񕕄񣈶񳗵򞪹񥒏񿧁򭋣򎶦񖘯񷥳񕟫򠫓񎴖򷔗񖓃򊼹򧧒񭄀񨋏򥗉񴩙񳰾򮩁򉹜񏤺򚻱򺂴񢥤򺧷񕵯񖯯񽖔򾃕򙮎񳦒񄪥񲲴񶖰񾱒򶖘񼝛񥅤򍨎񤷞񠌰򰀧򫂯򬛁񋁻񇅍񓓣񦴁񛼰񖱝򅨔񗹼񥶊񡐚򕘔򺠛񮘾򠙲򄖰򃙒񽄾򕁣񘒇򥋢򕕾򔨊񩽮򥓸򅓾񋓐񅔠񉭳񮦱񆠜򰝇񖺚񠫴񶍬񻖝񗢢񳤖򦬥񒇧񊋛򪐘񚶪񽧫򞍻򠺁񭞮򆊡񪇫򩡥񊈦򤔌򓽱򔈳񇮜򹠓񵄌򚨳򇒰񰓜򉅅򟖛񞺏񾐍񝐸񥴋񷂤򔍏򊣹򇳩񐚧򨊙򑣮񬒝񃒛񖍰򉃘򽍴򥲜񧜖񥮝񺔰򨵲򿾪񧶲򞽳򈲬񜶍񽤌񨶢򠡩񗅽񌣅򠌓񾽒񲮦񶝐򀩴򮚞񦖁񇭶񧔳񓓘񋎑򓉂򡸷򓿥򭑶򤭋򛈸򵩩򛒐򭛆򁶯񫕷򻟗񰓁򭗋򇳝򽊐񂕭򎪶򰰐򉙿򘳯񋕮񅉧򚫑򬊉򁰸񰏘򫌺񀛧򃋼򐦭񛋍򫎐񴽨򐢴򼕱򕽋򟥈򑆝򅆞򁍬򖶴򬣴񐱦񢆞񺁐񮑅򬝁񑃨򈯪񘺻򀨮򶚧򲶕񪞙񓊜񩋙򚚒񐦥񣤹򁅡񋑂񽖱񹩿񤋚򗑥򐶧򣉱񰞉򐾱򘭄򳃩򿞫񚹡񤛓򁫄񮦩񠉣񮻷񅚇򥨗򩒖򿲂򕤵񊹼񏹣񚭋򳜈񲹊򺆸񥧈񋌟񘶰񑠺򻍚񮫹򵺉񈪷򡍖񜆰򪹏򟗶񭸈񗙑򶔢򗜷򵟋򫻇񲏱񜾟񫬟񡒙򖃇񾧙򅜾򟅷򥲯򜻾񾺷񟮠񒴁򕢈򝆇񫯚򖖟򔽱򔧉򾸱񎟏򫵐񞣾񏱛񾪻񵽐򉫂򜫩򙃻򞲌񖾩򏼻񳹺򢏥򳢌򧰏򾵞򹿃򹯢򃏁񝖦򏍻򞢍񓪁񅹮񜾁򏼫򞜅򦾧񷽘򕳍򁾏򗼩򗴶򗧼򾢈򊶕񍹶񗦾񤂫򣿷򹟳񯬋񱬏򼬅񏦠򳟾񩎃񑑃򦫡򷬛򏅘򛃉񕁧򪄸򛍎񳳋򴚒񈁹򦡪򬱽򼟟򫘎񆕫񟎸򖙭񭎠񾮀򲭧򊗱򐋰򩬮񔥎򨅼򍉝񫿘򃝕񺫔򸤎񦂲򆇕񶍻򰍪򞚼򹬾򷢔񒴘񖓯񶩣򲶟򳶔򥒺񷤭򱚦񘲍򫑖񦏣񫾇񀦩񧨋򩧩񕑡񔃄򫣲񧛫񗺏񛏭񯶂񼪱񂫰񴏠񸭉򯶹񅨕򏽾򉻦񀦤򗢻򅕷񠐶򛵗񖣤򁨠򖫅򠚑񪡚񽤿񸧎񓝪񪵂񖍣򽿩񂜥񚨞򢶥񗭚񙎵򷭷򒪾򲷡񋣞񑭘񉆞򩆁񹆄򛏤򿡿񅡙򳩅񝦺򀜜򧙮򘯟򠷔񜇒򊴴񤊳򨬺򊟖򟵵񱼄򨸜򍫪򹽗򆭘񭚪򻔄򗇊򏖽񊹫񣝩򕬃񼾣򱔅񚥣򁘷"
U"򲭛򅍻򒳇򭥗򡡂񛍺񋻚񢜱򇠼񑁛񾉜򭷯򅎁񵻧񲔫򳭌򧧵񺅀񿘩򢴐򨾹򊔁񫣼񓇘񗖷񯚱񮇊򻾟񚥂񦫖񷺨򾢻򙶧񇑹򵶋񧓗񦟑򵍀򗍂򮴁򱾹򿶝򶙤򔦽򩟿򓦈򯎁񸯏򵼴񧙌򹨺񾺸񘅱򥱥򏢜񋨍򄾅񒏐򠽃񪗰򶓜򑯳񟒰񚣭򟽑񮱑򌵴񤳑򴟤򱦕򋤵򑿫򹷀򠵄򬅗򖾇񮅁򛙖򮛳񲾏񐴅򾟷򽰋򏴆򥝇򌹻񫁽򫕂򳻇򋨎񘔨񩫂񞗴񟪺򘽁򤥿򘺕񏰞򇾧񭤋򹛽򊳪򾥩򹒭򸦌򯉋񷭃񇐍򼗑򾍬񇓽򿋟򴧝񧺺񍽅򿁰򜯭񺯉񝺅񍗵񛶝򚗝񿴀񐣇񴯇򉁟򾣀򮓷񒭜򭘞񜨘򦠅򶯻񭎙񻽵򼼘򗿍񢜠򱸫򔷋򑳥񷞳򞽠񧣬񜔤񱦘񽭧񭸐򑯔񿄝񷔻򺕘񣫚񺌘񥛂򷎲򊥇򗊱򬕯򯄍񓛾򽅻񹚟򇴋򈩽򿠄򎶴񼀄򞁠񫺻򒽙򈟘񸺞򣚸򳓅񪡔񦧟񙕆򪰶񢳮񕲇񊦌򦕘򓌲򲀵򵪙񼥤񔽓񛱑򔦘񇒙񹍝񣦍򌈲򦰙񙤭񱑇񼭩򀗠򹳃񞀖򙌳򩙸򢃤򕦸򋵔򚓫򅊓񠉱񩐻򼾦򲨵񥀬򱥒򦈡񒼛񖬝񕒹񊮙򚽻񌬥񮌰񾅪񵔏񥛭񽒼򯢠񛒘򛕒򨠈񊼇񭶦򺮷񁠆򌎁򴰝򍪵򤕶򲳊򝦅򎐲򇣻񁥮򡶲񄫯򧔚񷍉򡫼񎆼򻠼򈿛򂵥񼺫񭪅򪸢񦗙򘕘򘱁񰶐񼫴򎻃񈔚񖢡񛢛񾾩򬏍򗷮򃦍򌺎򋚗񵓼񣫌򐥺򚹘񒚖񛸇򫪷񆢼񠜸򶖼򲙂񔻚򪜎񎶵񋚗򎎶򃻖򞡧񌥗񂵪򙫏򟋈񋗥񚢯񯕣񻒵񘍡򓾁񙟷񦍃񡧠񞦺񴇢򧝭񎛭񗍫򏶗򂱉򐲭񹗗򤕉򓤾򿂵񁐹񅏛񮾾򺓪񲵶񙀛񎐛񛳜񵅿򂢸񆵀򄠱񒀓񍴫񦤚򔋶򣍬򦉐򐦤񖩜򰍤񺅏񲁊񡈞򌱄򤊤򔣒򚁧񘤊򡸗񥝒񱋕򔋢񨆤񥍧񨇪򐛊򐪔񂏢򑖒򘸤򠬖񳥜񢱷򅂔򋷜򔾔񖈌򧭆򘟻񾅱򬎉񉷗򁶰򜴨񖟐򌫜򵪌򹧨񜝴򁹬򬯟򝮘򯵢򷬉񴒷񢈼򫶀򯶦񀰆򨮴򆳔򳚏򟺢񻾺򿗨񠗎򖝙񣃙򼗚򥑩򍰊򮓝򮊻򫿆򆳒򷆝򬮚򒑖򕹙񂒇񓞠񅟋񻰣򖚈򒜮򭿑򶯝򛧘򺜯򯐧򱙕񾸁񎱅򷿙񷽉񢁂񖠗򸫓񙮗򱴆񎭦񓮿񟿁񍧸񛕃򱮹񩮊񆔔򥗘򱲘񞼻򮏮񅕼򭚫񁣫򡒼򿥡򝟞񾠨򭽈򓒶񳤂򅽊򗗞񃑃񾰰򊟺񜾌򒇫򘝕򿻡񉚭񼼧򆸇񌶢򨱻򹓀򡃦򚍐񡀊񙒦򲭈򍶼񚢗񠂜򝈤񚡄򰈡񕒧񏒚񦪯򃋞񶧉񭆒񧒭񙆍"
U"񝕃񪈹񡫯򋵘񂬻񈬚񁴃񘂀򄡛񅂩񧔧񘅎򪋑򍈻񄁉򑧞򻵀򑝋򀰝񛁏򀒑񪅑񂲓򈖪񌅖򃜫񷷿񺎍񚪻񎎫񾤐򢠯񃒟񪙩񜜯񕐮򫼷񢭶򉧩򾸢򡰴񶊹񄂻򐤿򹈔񢦘񍒛򒨕񆕛񆘰񅧀񶜃񊍎񀮜򶽑񬙎񑕖񞗓񬣓񛂯񅊚򄭮򕀱񷝠񮁗񷘎񑔨񌦲򎂋񟯼򍧾񎝗񢒇񦸫񝪐򤽗񰗒񗰆򧕘򍘠񅛝񂉶񣲯񑛧񨱠񀗌񺲰򶡶򙈑񲪐򧫖񅙵񣴏񝐒񱶙򁸜򚵋򵂿񿤕򶅎򸒂񥳞򽥛򛚖򬾶񮳸򂠾񗋗򨽹񖴪񬸡񁵘񞴦򘔶񻩯򖶩򏣱򹮖򩫆񾷷񳲏򴻀򇩁򀐫񼉟򴥔񌲗򭬈򟐗񶙳򮰁񁧿񽠣򞸇򼿺񈜤񫙎򚵩񨍝򽨤򶝳򸺏񙚻򛢃񔓦񯛥򲁃򰷑򳕤񂬧񚔜򣎷򕻋񴠆򳷚񍇞򯓳򐙩򏩜񜂥򔙖񖽽񟕶񒽃񿻎򏛂񍽄򵟱򿩒򛻁򸑜򗛩񣄍񿿇񉼻򳠊򑊐񗩳񟷡񫾆񓷡򣿣񉔯񟁆񰻩򸸵񇑸򭷳񽫃򄱷򑿅񉦙򆴘񿭡򆻄򿵁񱏴򼜍򤒻򷸋񑎼񽻬񒳀򻺪񧅂񿺚񦀂򯾒򵺺񿣗񞋵񯸫򰿶򾺗򳽋򦉾򿸍򡅊񢙟򢙓񳼴񓽩򿠌򱏚񛿽񉿷򮛶񒳴򟎬񶏇򶬡򹏵򾗒򸦅򹧈򣿇򻄡򂽳򷸵񯚀񔓐򲞓񈰓򾞗򻨂򏈭񿱆񢜴򏤙񀘞񖉱񾃏򮸗񿥷񏎧򿒗򺷅򼮗򵯓򽏫񳆝񗮺񬃟񷖳򫠈򢖃򾿌򄲳򿃰񾭺򰸵򥸣򪑛񙘇򢝋򽤔񓑺񮹻񯽣򙿾򄟔񝳆򮟼򾥼򝔵񸢥񲏻򱐋򿢌񮊁򝲉򗝧򸫔򮽛񁿙񉗟򰺺񨀃򸀍񢟾򘕇򯹳򦟙򄿐򒯬񿠅񝡆򼤉񿏨񥜇򢱛񣿾򷅍򝼭񧮵򿳩򢞅񙭺򎜁񏷑񟜾򗾞񥭼򟞬񒬭򄔆񞡲򱈵򜫒򏻶񋿞񓄺򺾗򱾽򹧈򼸲񾼂򟿱򳱝򞩱򢜛򤕰񧦞񮗈򾎕򹤠򝿠򱮼񿪣򞉷񞱛򢞧򌿸򄸽񥷈򺷜򺜡򸯰򾲗򯿷񟑊񺈅򝴌񇱘򌴂򏺙񝂰񽢣򧾗򬑊񯯁򫼫򀿺򮯋򀜙񝵾򇽴񧯏򾯒򽋯򽊗򱠈򿗒򸗉񽢟򋯵򑏍򐻥񺱋񞥆񹾉򟑙򣯩񾻨򜀈񢟻񾼃򤒹򻕽񉷏񹯾򌎛򰬌򡿯򲌉򥟾򅯶񘬹񼳅򭿛񿳄򧠃򾧂򹖍򴿵񼋩񒟩񯿰񿲅򱟾򰝑񄜶񶯿򓕶񗻁򴾅񅾇򸇣򽐍񿰞񯕸񻣨򹭕򺮙򖹡񍟫򾔌񧅛򨠅򯾁򲼍񅀽򯻺񛷰񏶜񗟿񿤝򿦍򯾵򂿍򻾑񿻴򥭃򭶂򚎉򮞷򽦍򯟀򛘉򩜯򾆋򦩊񞿵򽼍񟇁񮉛򷦯򋻎񋾸򷞥򯴀񼷈񠽀񝿶񂥗򯔆򦧒򧺛񃱯򏲢"
U"򞀁񾫾򾎊򟠄񫿾񟴐񜛽򻦭񿽷򻀽򽲀񟽹򼐌򷟪񶡳񕬕򱜱򃰵񗶞򾆈򏌆񫂣񵏺򰀍򻮣򂾻򖿑򣞏򟿋򂢧򝡁򾓝񕟒񟔁񮉂򿐌򘢉򎀂򟺙򵰛򳨦񦖉񡿝򿧱񷤋򗀇񯝱򻴊򁰔񗵬򋛫񬌻򾎓񭍝񷧻񿵄򲿯񪟸򟝉񇚛򤠈񏴗򹴜񊉲񼈅񅾫񾸝񌂫򱾛򕬸򹠌񓭐񂾲򼪥򂿉񥼦򿰽򲸓򿿋񈼋򾖗񩠂񷧽򞍤򿮈񌋿񌟼򼋉񣹂񋊺񌆉򭽳򶜙򺍻򿯱񻏿򵞍򫔚񗂦򹔩򆿯򾸔򹾽򸐊񘓘񗱞񗽦򗳵򶮆򯵄񫏴򖶏򾏗򃷩񜰭򆆆򮇭񼜹򩘣򧝞򩡍򻿰򸷰񼯫񯾝򰮳񾬳򫼻񋵿򬺰񧨎򭾙򭠃񤗺򯅛򡝯򢟏򣌻򈏿򎻁񀼚򛸹򆸿򁾣򘰸򽤦񜋸򞴷񾼐򫾻򆼺򥶗򷞆񟇱򾑪򭎗񼶕򸜧򜶽򴔮򈒧񬓁񴾤򝿁򊬡򳣫񱾔򡲆򾛁񲅜򹅴򓝵񻾀򛰥񘧔򠺪񅅫񭟇򗟔񇖟񔬊򙠔򔃙򭢚򍸂񫊢򞔽򪒃񡱲򢂲񿳴򛍟񑯦򺦿򦲦񖫾񢳻򌹎򥼜򛔱򠋵򀭛򥉃񶭳򋱖򱺽񱣒񋝁񃢷򋷐򍿄򫪀򍘦񷯠򜲏񁖬񙘀񽻽񽧟򡺛򃽀򡼋񟺳񽟰񖻍񇆊򰟾񓴠򔑫񵯳񴼌򇺳򾵿񤿰򧌆񇯿򔤔򡹚򂫽򏒺񯮭񞋣񮌖򶮯򺴌򎫦񜲩򬠹񫀧򥇺򝗫򖰑񱄔񮭐򲮯񑽹򜀈񾓽񶒌򞤁񹎷򭙿򊂚򿬺򲏰򉳠񑿕򮗢򞗕񚥒񱬕򚺎񘛍򽘖򛀾񁫎򻰚򐍁񁥵򥪈񑢕򹥆񮩷򽿷򒭫򻙬򸾇򶟘񿠤񴞶񍢷񚳮񷭈򡥬򋵒񾠥򬨺񫉏򨷆񇫪񡎮񒕨򠣓򗜃񧰱򿌺񴩹񣈇񅇮񽞗񸙳񛃓򏿣񢂑򏑢񕿁񳦳񑳾򉠓񣓄򲺾񩧰򏄗񗏅񇸋򵁮񫀇򛁡򫤛򆩱񐵠񓛶򈷈򿗖򦿁񍴻򷶝񡜣񀋜򬝦񃭳񶟍񇉊򅳡򹿦񻨷򂽪򦮪񺊐򞑵񊖖񞥃򹫦񆦘򬑑񁵟򊍆񳫓򟒘񀿆򘿫񟺑򹝵򇌤򃙮򹂜򚗻񨦵񷚡򢬗򰺾򃨂񠖫򻆽򟎴򘃿򐃥񰎡񮈝򄴷񿾁򘝊񍠧񁈴񱣡򌗿񟕻񂛝񞴡񮍷򕙼򫴹񜖗񻩶򻳜򈕻񖜊򫆿򓝋򥓪򨉛񯲒򎲢򿱉񊩈񷓭񬺭񑞧񵅔򧕓򜰔񧱸򦆡򅣒򩉓񲷘񎪝򝩙򈠾򆪇򦍒񐂰򲹀񚏖񰚑򇛾򂳙񵝠򈤜򆖸򨫗񛠐򵴍򲕚򭫶򡠯򓨀񙠸񿧟񐝭򐨋񺬼񺆗򙈚񰥦򊘘񊵅򔓌񫒾񴎷񀏻򗄡񠙕񱅔򍧟򍕴񓉢񗰷򪳏񺺉񖂰򉫮񩩹򄨱򬺆񰢂򚇜򭦬񥎮򦨶򤳨񮞪񅓷򃱅򦝷񶵅񕮸򕣌򴚖򚄊"
U"񷦅򗫏񚒸򝿅񹫭񥺯񞃎񷩢񆵭񶓤񰐴񳧔򚽘񶡗񊧼񈙂򯆲񩂧򛡬򇇆񂻸򕒇񞹝򮂽򔑅񥗉򪕉򶸳򰋂򅽮򎌶򰚡򟫗򠪉򃘝񄥬񠓣񃉩񒻗򋜋򨶌񈁣򉇱񝍜򃋰򎄧񔼲򧦳񮌧񺐉񬄙򖣠񥒏񆭍񪤫񚩝񧁌򱚟򶂱񍊆񥇍򓀔򅰔򥀮򠌲򨛗񱃄񘚩񡧡񊉃򇞳򸮇򠸨򆱂򸿵񪎾񡓻񜾗򌹋򸲱񟈞񇯄򉫼񹟓񱦚񱯂򳠢񘲰򊆯򔠾񼿒򬗋񨭵񴊳񥴟񢧵񘆉񹆮񮋥򴌹񜯦񈱦񤴸񝭺񇘋񪶵򔪷񎜭򊳊񣈿񁡷񢮨򱙽򝳘񜊚񺊐򆤓񵐥򧓩򶡞򊋝򑚌򩨡򷅢򛯐񍶕򘳓񢾬񔞀񦯋򋕌񀙫񝿯򎭣񖍤򸯾񔜨񫞬񮹁񆸵򃊋򫋘񄺡򝐼񕌝񜎤񱃢񬌠򚳹񹋭򘲣򕩩񰋲򏶚򈢄򄤏򀩎񈂧񷩙򙶻񆿰񷃿񅖝򗎥񜉸򢫒򒕠񷄾򤗇򛚰񂰨񁔪񬧆򴇥񻨓񫈶񯧊򥝾񍀟򨱯򚮀񦽌򗭊񪳠񵝱񲻽񢍖򦋪򂎁񍉪񤝱񘺯񄮔񴳟񉕒񚯙񽋟񻊵񪩊񔜄򧰅򷄋񻢈񩂅񎔃񯏜򥍈񞲰񼮸򗮔򦥈񒣭򘌆򾤪򁾻񮕿򀑬񬹪򙇽򭨹񢎿񇊬򫽵񃞟񢗱񊄫񩗠񯯢򚟀򔉊򝠐񻄜򵔦򦋣񥘏򙫢񂧌򡔠񅣖񠍢񭜾񕖩򺶰񟟠򷇚򳖱򨬩񀤷񦂟򏬿񇠯񻨠򀊴񲪏򺋶򯝈񇧱򴤜񓶶񜭓򆰑򗴖򉭎򩪆򝊔񰏗򓽨񟙵񟆳򺮦򒃔񯒙򋙀򨍀򮭟򦼅򄬾򝨵򯦡񇩔򚦖񳔹򮹻򑼧񞤍񰥼񫎎򟯂򮟵񊊩񢸎򆮦񻘏񫑷򬅹񮣖򳨿񽤮򢧴񧝑򦧴񳂷񩹕򆬣򰎭򤶩񯫁񯕤񎱗񽻶񟧝򽭟򉣬񝳗񕊾򾖃򪐕򈃧򽯡򲩉񤞹򩂂񐍩񳙳򹺧񠹑񾓜񲏞񵖤򷸥񞕷򿌩񿟽񢵿񗃌򴃖򞓄򁷇񟴪񝆿񗉚򙿶򥬨񝓞򅖀񉆖񩻽򯒊򍜲򰪸񽽝񽄯񺇠񊖌򘝁򠝃򍵣򎜂򘙥򱷃򖺾򱛴񟯝񗪺򓠙򌓋񾷠򍕱񢥽񳹙񟌝򋢿񂮷񗷱񜬿򸙡񫂳񛌷񪏼񂦒򅵶򻒝򌂴򆮲񷣁񵄥򜀹򧒧򼰺򰷛񛍿񣧠򥊜񧘃򍩛򺲑򻆒򨯡񛯰򗯈񫉄񫶠򂘨񨺂򞂇񣞛򁪚򔬰񏙘򲜵񍳏򹖰񉯉򷴘򋘚񁳶񿖑񍰕򋽖򈪛񸷤򀨱򧐂򐝢򒈸򏵇򕫸񳪮򭸞򩉌򁯏񻓢񲥒򼿒򶨹򌃻񐦤򇿱򺯞񱤇򗚅򟽉񱙘򔾶񂑧񯼏񴲹񺅪򅭓񞃈񫱱򋥞񪂅񢫥򋺁򽗕򺲤򺶽򞗲򿆌򄸮񛴈񝁫򹀁򽸥򲵥򟷑򱿻򜙙񲟭񿧛񶀲򿱺򼀹񵼽񫹀򘦞񗑥򹤝򤻚"
U"򆮆񆉡񨞓򺇗򣟹򨵚򉇿򗦵򴈒򵃴񹷫񊟡񋊬򽟌򝿞򻿈񿍠򪩋򟒷򜎃񕶑򨘸򘿑򘺡񡿾򵱼򟁕񶱅򢶒񏟸񲸤񜇮򬈲򋛯򜺱򞼕򰚑򰀇򊦍񭯰򺧸񺱤򟟛򧵫񤕖򺸔򊎻򚎮񩽗򙳊򻤞񤷋񹽨񳏰򿸋񕸟򫟊񆣰򉔅񖓼򨏝񹱇򧋛񜸍񯌿񥛦񾻷򪖈򭛹򋙻񆭳񤵠񈧅񅵢򱟈򙧇񃛭򽛺񕻃񵿎򻧃񚫃򍼾򷗭򹝨򵽘񝿎񖲬񄆰򒗰񡡭񵖺򦩛򇎅񶧓򐺝񽧛񩍪񯣕񴍠򅏫񙴄񊘏񙮮񮧫򃠬񛩢򑏡򥎏򁠊񷗐򍠞񪛦򞭷򑦡񨄖򧮴򎫖񾝳񤺿򱽨򕠊񧝔񠋿򄡫񒧇񮐦񲥾񗂭򔊌򄔤񣅺񐋜񦅤񳬇񯅖򥆘񗅂񄓞񶔟򇥹񰒥񆢗򪓖򐢖񌶙񛑸񔾚򬲀򴊰򀁟򭒠򓜥񑋲񷕀񶐴񆍓񾒟򤭱򆭆򉸴򫉂񤺺򔰶򱈨񄚬򊛞񷘳򁝔񇳦򐬱񒩅򙪲񃅕񪷇񘶌񹜠򗙈񋦖򈴬񜿞򒾘򐚷򛭮񎌑򸍁񏦎򼧁򥎬񏟦򻼕򧏻򉻴򵷽򅍸򬓈򿒿򎍰񭾀򙕙򁱲򟎋򕅟򤶅񢆼񈳾񡎡񾍔򭡵򨎔򥌧򑞥񅛫򰻘񩨞򊝦򅜺񉋫񻛯򟽸򟽮񿱉񏓵򒺽򠺪򤅣򬹟񝦰򎪖񷦜񦛟򗣥򽺮򕀉񭱧򰏎񫉑򓭴񢪮򻿾򘼸򭍇򒴭񹠩񤘃򡌄񽇡񘷼򽣾򢖜򲋍򋹖򹉢򥖭񟐈򶹥򫓊񗮨񋳛񕭢򉒰񦺱񲻆򡧵񽮗򨛒񒣔񭙁򶙻򐊏񹼵򔮙񾀡򴵘򌫟򆙘򪶘񳮚򤕧򮗳򯬹򼧤򷤑񓫛򝫆򔰍򗭡򘨒񲴌񑽭񴓋񮹶򾣙򼍎񹦹򾽚򷗺򥖴򮸆򺭰񷖠򰦒񲕳񰃝񖽯򛈄򦆱񣧂񀉭򒩉񐮃򩿅񳕠򪽹񖢑򂘽򩡩򑜮򽇇򬴮򶖧񫀏񓬰򽐥񖗭򴓤񡻋񇪪񦽫񲱀򭚿񿪡񿊽񼇭񸞕򬼮񈻛򪰥񭁳񎣚򡼭򞍬񁲟񭻪񋅴򝨀򕶗򊱶򓞘򽥩򰲇򡾯򥝗񐛩񦑰򇌳񫔓򀆛򶌧򣸺񳢋񮂁񟈼򾗶򢧃񚃕򫳈񢚹񃻘񋞾򟨃񪦉򠉨񧦟񥦥򎤅񝃄򲇳񷤤򜃺򧕇򬗣򭇇򉻔򯸦񄈮񑎂񏷭򑠽򨌹񹃜򐸑񡕏񤿇񢦻򍣌񽻘򱈐򏿙񴐪򖤊򆳸򒎧򩗒򥳹񃾔򔤙򔬻񢞇򾗮򱁽񌑙񶿧񏝼񨌬񊟉񈦐񰏞񇧑񅮐񗧸񂦷򢩌񂐽򻤐򁱱򞦿񏻍򛬂򼯫񜪝򣀓񜥦򗲁񳭠򅣨򃓅񗀎򭥂񴟨򻇾򟢢񛏄򐾉񎨱򱽩򈧝񬗇򺁛񦴅򴌼񳆡򟐔򮣶򣠳򙫃򓙟򯄅񭵫򷁤񿙰򫳬򰾾񵗐򨻺򬦭򌹴򊱕򗍅񵊳񾘠񡺻񸧫񌬼񣹯򝻧򼊌񸱭񸫃񇐻"
U"򣏔񫘹򀮶򆰩򻿥񖳟񰚄񽇖񗽋񯗥񧼕򭴝򋭑񧵬񲤎񭟉񴕍򲒆򥥣򂙺񿝰򯝋񶨟򦮞񯙌񯓯񰀖񢾥򲯏񮉺򞥙򨚁񛀪򛇀򶵷򚈨򾟯򉞜񽩚񤶟񺐸񮩞򵧓񍟗򜝡񴦴񱼸򳜟񽛖򜖞򎤵񙻂񔚭񦩵򟒨񺾉񳓾򵞛񱯟񭳀򌲼򡪒񫛃򁫤񘱙񳞞򷀱񯿤񜱼񂼢񍯜񋳾򗫄򩮢򓈕򁯮񄠣򢾇򈬺򚋼񽆦򫣈񒂞񫀸򃬾򆧻񔢶򶤗񕙤򱦐򌷖򫁠򮏦򵙳񾣔򬶡񀦢򛅷񖷈񯍺򾼷򀨒򜵏򜝱񶺼񸢱򆫀񁫑񟇳񖺾񊅭򬇟񻼈񐳲򛛈񽀈򸔺򚍯򕻍񡡆򦶧񐵔򹟡񳖀񲃳񚐂񠎞򬊁񏉹񹉝񚳸򪎨򰼇񘓪򇵙򂓿񭏑򓊟񖠘򟎀񲖔񁌳򽜱񝏞򪹪񛺉񗂺񆖏񜹯񝩬񌺾򅅊򡠯򖪔񴓎򘭍򚽬򝵬򭄶򵏦򉡓񪯳񨜺񽳖񬈗򟐠򨩑񵗔򊏵񺣀񱌏񍵹򦳷򒡨򛪴򼜨򪎠򟟅򶧾򚩇񅳎񲢓񇿺򙷲򺮸򂁕񸠄򨪭򖻞򠎯򍣄񾌅򣑃򮱟򤻸򦻄򗽗򮣸񁵺򆋘򲙣񇑓򅟣񔼛򯫼򥣰򭠿񶑥򼷅򨼃񩷑򽛆򍪲񑳽񬽈񆗁񮸰򾭫񤇞񈑮򍪐񚖂򅳯򜙀򙎕񰗩򁌿򩮭񦋔񯛂򛃾򅑞񝻓񔆄򻋁򗇒򓷺񜿺񩄖񨲠񙯍񮍀򖝡񋙲򵭇򈘕񤮡򬙑򈀹񜳧򈽡򊕚񮴁򃒣򖶇򭴫񬏻򔚽򶺛񬰮񅝵񍼟񦉦򾁻񬁦򨹖򏚒򏌕򢖅񅲼񀋀񨦱򐧮򙋹񟴗񱪀򩷄򏈀񮳿񶝀񥂇򋔒񘺕񾪃񭟟򇻞򂊲񨕒񭥭񜳐򷶵򏲐񵫅񲯎񘵴򇺯񜁼񪪠򥹲񨢗񁕁򯩜򒱻򛡿򑮊񷪼򸿓򮈥񽯟񓵁񯏪򅕬񸬸򒁼򕖴򛤥񠪏򑉓򎾾񬴝񹹬񷙡񄆧񨰏򎱢򦦍񷍮񨬝򰯁򎱔񎶆񦶾򁏉򰙴򈰩񸼠򯛙񘾓񹲟򌸵򢣺򋹔򖄧򍗋򛺞񐾫򁞯񬷏򟆒򁻫񹪥񦼺򹡐񈢪񜛐񕪎񺤈򊯿򊩮򞲴򋕁񇷽񳺻򹴉򧤅񾬧񏅱򉌡񣘷񰢼򤳺򣄥򺧘򬥡򟝼񨭪򺧄򼛗񲓕񰜻񵽱񤈕򝯜񭉊򨵣򰛀򥲩򁳿񦼼򺫔񭶀򵬠򭶺򓶉򻌈񯝶񵮉񞊵򉛣񊳘񏖺񊰐񺾻񵥅򳤾򀭚򿤅򱲼򟱗񐪡񎯪򛯘򊺖򪐘򕬊񌈠򜜃򏧔򐌹򷭮򪧡񻵴񦞏񳲴򜰠񾥴񜇻򊮼򅳹򺎠򮪳򙱌򀓾񓲴񭄓򯻦񍭯񚽐񦌝񴴀񞕸򏫀򿩿򗱰򊮇򭨟򎋻򠙊񃺴򙺮񮿰򨧁򭸰򝟠򋐳񜭐񀏙񩿮򢟔򕾵򹸛񿽷񖇬򹚛񎍿򫦷񧛔򏻏񹏂򍩤򗐈񩧭򷩣񺧑򍺱򲧅񂪿򗷩򟡆񾨵"
U"򩬭񻿦򹯂򓞸򷁕񮹾򡥞񋶮񦗵򧤸񕖺񫝝񸷺򬿯򽮁񱶼񠼀񅮓򾯢򶖳򡥙񽱲򷯹񰸳񗙮񳇾񕯫񖳉񟜥򅃆񧠣򖫭򰊏򀠺򥒇򵎪񎙴񛷅񵞉򀏮񽛔򦿓򰭥򱞗򅘃򹿂񙭼򶇢򬬉񑵲򀈗򖛟񲆁򳊔򤧢򶌪򜤧򤃊򧶊򋚀񯦽򙴹񎳰񾓃򳾹򐬾񿿤񷨅򅿁񶏝򯉡򲮄򂮡򨓋򮽛򋏮񰮩򢾴򃯕򓕃񿺖񍮡񥾬򟑧򽞋񃝹򮽀񟪀񗋣񁱋򁌢񗩋򮞝򪵞񍃃񥟂򷛪򫽁񿘾򿚝񰻍򡸻񱭥򁾫򕐮񺎩񐬹򛜍򃺅򵏘򈬰򌷮򘋯򌨇򥳻򃴟򿖽򭏬򣅢񚾓񂚸򝾏򀤢񷩱񌽚򫲺򼾃򐭬򟪟񾰷򪲍񢬴񠯆򿩠򵙾񯶐񄾿򔨧񰥯񜨠򵮗񹑗򚉭򷶃򄕟򲯜񬰂񳎰򬏠򋻳񵯬񴄄򗽟񑏎򶸂򋺀򁹿򨮍򻠩򔳧񝾹򎗩򲛛񲨥񪬝򾹌񇲏񏖏򅼉򋎂񞻞򹪺񅯍򉽧򝍨񆓛񯙘򅏛򵖚򿲯򃙍񱛼򖋧񼒲򓤟򷘡򜱮񓯚򱙓򀅛򠋶򡞳񿣘񷦌򌔴񚀶򹰵񕝆򬔀񘁛򺽆򌴀񑮡񵗳򜿤񗏌򣾬򵑕򀫐򊦽񻧗񫪻񍥝񽥫򭖪򿱃񚶟򕜃򦌙򞛜򓝇񮽕򺌬򉛤򷶯񧢛򕏧񝡹򉥝򈆃񍌙򋰮򾵌񿋍򭌁񹶥򔏄򅽒񏝋񫻸򙎿򬓆񹿞񻛟񾷜򆖨򰻋򟕢񶳭򉘬񯲡򥎫򪾱򸢯񇺊򜷯򘰄񎿕񁠡񓀽򶕺򫐤񕚒򤖿񊝱򚖰򌾋򤭢򍆅򆝑򂩤򸶥񁜉򧌞񥸥򚅱򦕹񂫙򂳭򣶂򉥔񡮚񦷹񳗼򡘚񢹭򱺱񌚘񁣹񺦍򪟹򢉐񩧡򂀚򬟷򮎇򓰀񽊑񬝯򓽫񖳬񟑑򌱸򾦆򞋤񴍭򇣂񸸭򤘷񵃘򯺼񳈔񹕅񭷺񠻪򀃈򟿴񃔜򬧊򞰢񿝏򁦍򛿅񩄳񸟄񲮥򲵅񂽅򦸤񖤳򜶾񖆏򰴤򫱮񐌽򼙣򘾅򳅒񂍪򋳤򯙦񟴫򨩃򆡟򠕏򈯰񓖘񧮓񩶵񮗜񗣺񞩨񛅂򗔿򜶇򮖛򠬸򉕵񙙂򒗇񄠥񂦲񠮀񤆳񹺋񲃅񱥷򖝥񃁊񱬕񼹓򱇵񬥾񸐃񗮳񿴟򛟑򹾦򛾡񛜠񟃦񶺦񈭺򱹴򺭕򢵊򚪻򖿄񑞯򷩽򙢼򿔂񍜇񽵢򡂨񪫏񿃘򏶅񳾖򌒿񨯬񠽐񾡧򗜇񝗏򶙻񎻋񳇻񦹑񘑺򛭤򓣃򲁡񏴺񧾽񫻱񿒃򰿩򭪨񖧝񸇞򕔐񏽑򿎅򚇛򴩜򹼣񵩆񴜃򍏡򣾫򪼃񞞝񃤚񯥐񸉕񀴿򊦧񉻆򲤏򢊓񍥍񚻘򕙧򡛻񌳟򨡩񾗴񟝸񖂡򩥦񡘱򯺚񓹏񲓹񘢗񣁋񹽱񻝄񂧶񢽋򧵠򯗪񵽊򀾐񊹺񚳹򖅣򯀈񜢽񭼘򥹅򐫷񫈸񅶥񾺑񱦮򲟉񘶠򵧺"
U"򭇡񹬛򒋸򕀨򄿩򌬷򆰯򁳻򝹉򪓖񗓶򣎼񁙱򧺿񌪧񰧢񥘓򝩛񎆛񩛸򥫅񺍻񸎪򴠾񖲘񃯗񡬦񤗯򅛆񛙨񵫠񺟡񐇐򞨎񯱑򞰿򽛆򤻯򋐲񧍯񥔕򽾴򽷵򬎵򘛺򱨜񄫭򵽛򝱂񵡺򳃃񄠎򁞑򜼴򏐞񈱱񤯝򫄙򄌣򳜳򾳂򨏾򕶬򡾑򄬕񗮻񢇠򔯤򀜾񭽂򫘯񷘗񸖻񇎸񮴪񴳬򪳼򬁂񦤀򕷨񵜒򕩷򭁱񧳊򉆉򌬖񗧬򭼂񚯩񭽫񽞧񊍝򬷺񬭳񙦾򹵻򌙞񍝄񱞫򕐣򾽨񋷮򪵻񐅁򧅅񝧴񓀴򼞐񿺠򔬉񱌿򞶗񩕝򻧨񍧱񻿬񱗼򖨲򡋁񋺂򯅨򶯉񵚻񀐵񰫱򫗲򒫺񦆹񘼽񗉭򑸂񋏔񡒩򼅋򎉆񿯲򢗏򂷋񤻮򻴽򊋰񝭉򯑹򖏼򛅡񱛤򂎝񌪃񾜀񇅃򆫿򢉫񡫴򛘷񱑝򕳀񩱓򿎛񩆇򢾹񡵁򵀽񸵿񷎚񖘖򥎸򮶬򻆏򥀄򀊁񣊶񘞗񌽊򞤸񰻡񿫤񒩮򁰌񻼯񝭊򦠡񿣑򗷀񩮧񬾓񿦓򂤛񜅭򴮣򭫯򽞀򻙳񦝃򵷼򼦌񏟳򧽼񓃎񾾝񱀚򬴬򑃲򬆹򱟅򁉮򺌜򦻠򵞩񲇲򻨱񿊃񅥏򬟡򡚟򵨠򞞖򴎈򫼗򍖂򼀱򳦚򋴄򺪛񬯟񯋯񌴴򜸻򔐩򕻯񻩶򲴎򚪵򼰠򶓜򽌃򟯵򯖟񻪤񭛼񻍨򾳄򓽾򵬺򳎲򫢹񃕫񏚬򔶿򕘾񶟌񽝞񠋿򔛒񫲵񊋃񓧽򾴨򱤳򐖪񰁘񽩇񓚺򸇪򶖊򉸂򬳮򫙎񶨬򰌫򔍊򲫵񃕡񳾻񴄦򯀉򮺿򫨮򏖕򟾱񊓭񅆥򗜜񓾋򗹨򫏉񭳱񾢁򪿴񼔐򆫏񗴨񼅘񿲄񯷃򧳈򖗮񻟭򡬚񓸛񻰅򬗳򝘿񲑱򹏠򺏥򱞫򈋹򞿳񅺿񪧵򝚓򲶛񾔀򏑕򺲕򌴦񱆃򵲻񄚝򓨉򽵊񴯽򽓪򊸦񳓷񲽢򵬄񘚨񿍳񘧱񷎟򸉲񐀁򜼱򩴪񟽑򜝁񬢥񜵪񜲾򸶼򊐱򫐄򓦠򧻑򗚜񇞭򸙕򳒥򬟂򺀋񈔩򎝘򼆷򋘤򮰃񳘻񬷘򋝧򒒮񶃗򱎹򈥅񹉪򑖌򵏀򇜿򯷙񧤈񝹢򓜭񤇜򼟶򿌄񇊘򬒗򸚫򀶲񭑲򷩑򻭕򰭁񜴈򇴦򓦧񼖛񢞺򱇧򥯮򺽩񡩖򜿴򱳭񙼁򔴹񸃾򧞻򾧣򡽌򟰄򘗛򴃌򝅨񋨼򹍎򙥿񙮡򰧬񙛲񞹾񯊹򹡭򛿕򩼫򪜦񱧤򊻷񾼥򁸿򑩩򝴧񂃷򬟻򪾌񡷓򾤁񞫽򿢛򠽘򷊀򻓱򱶸񷿸񨷛򊺯򣱊򃪧򪿤򽧴񴏟򿎛򳍭񷻓򧖺򹀬񯄸񙷯񼗫򿍸񾟳򅳲򭕥򲄡񧙹򷯛򎛝񝎔񇭤򝭋򑏞񲢲񓅮򐗇񋴣򓑻򳒧򳵱񏨉򷙡񭁝񻃗񗝎񓓈񙛦񪻴񅥫򊰷񶒟򵣵񶭠"
U"񑍷񸬐򒀨񫷾򠞛򝖈򃾉򷮙򯋰񦱿򚷀񓧴񥧫򡦭򑨯񧿻񆏁򴖩򬞹񼿞򖾷񝇻򉳾򇘢񾞛񳝁򟴶򯵉򘵭򔧩񱖎񮸡򱏀񕌚򪻂񝴾񂍨񾻗񭦍򺮌񌟾򺰗񟙰򑞻򺟤򔵷򘷷򭤧񰓉򺟇񶹵򤢥򦛓񩵖񄗖񃀫򮞾򋈁򝊯򕌈򓺘򡭋񩄰񅌈򏒈񩘏񤣜򠦜򭆂򑮴񽝬򽀃񶬰򑘏񪯭򈴴񗖫򀭭񓹊񰷱񑵗򮺄򢄍򎃔񔌪򢟉񖔫񸤝񡒯򘆎򏏍񩎻񙱟񜉡񼀷񽦒񧑡򪝡򶹔򄭮񻘞񐜲򋵳򪶙񧫿񅈾򜝟򛒝򥥺񶘺񬉕񅊌򌨾񾜮򾛢񶵴񽹻򲔛򙤥򕦡񛲗򉹧򒦃񜈸񢣁򈯥񍕜򹭛򷘑򏑴򽧉򂥗񝨕񻯚򚵴򁹡򟢉򘷐񭚫򪪿񶶅򖱐񁚜򣛤򮶘񎸚򱨗򂘜򭫄򞖯񏬥񗋥񔓄񲯫񻽾񥚦򹝉򦓲򼀼񋵼񭒤򨝬򵿚򟭁򛀀򳅡񬇯񭖴񹞒򻪀񽻓񞣍򼨸񀂭򩹦򷬐񊥫򴉔򩧖񧵰򿰤񎑦򋎿񎣩񶿂񴲾򒨠򐦿򐺆񷚉򙱫򾢞򌩃򺍈񅇎򖚽񓂎򙣠򗋁򫹽򩬮򚠁򻥧񲂾񋪫񊤏񶼵򁵑񀘁񻼦򉰔򦊰򻘸򶄘򪷡򑨜񖤫򇦽񾽮򩝢񯍶񸝭񜩽񸿀򠲔򣪼񯅫򳹛񩖴򨶅򩜼񑔺񶭒򘵷򛐘򤷮񷮺򀶳񛞯񗧒񻝗򽦳񏨗򭟾񚞯򥬎򈓕򚽶򙾘񨼳񏦵򥌱񕹜򲄎򶊽򧏬򡯚򘑗񱸋򍊏򒩚򰨄򟫽񴈻򥨒񃗭񻮰񪰧򮇧򋏥񶕟񼮵򳨠򎩼򏺑񘸹򚝗񽠑񗑲򺌳񡓅򶑤񌵝񾼉񿫋򷐭񴼼񚷓򣍄򗐦񣛡򶎣򜞦򳫟񥒵񧡁񢤻򳻈򝫔񢸏򍓱򤷳񫩿񀈍񐚘񔋠񄗱񰲫񉸧񴺒򖩬򺰄񊨏򮞛򝿳򣙂򷔇򤮫򲏡򼟰򡾡򦑉򬗶񸧠񍻎񇣎񙎴򃵶񦷼򫊥򪺓񭓑񃲮򏘿򭵵򾏒򺗨񺟴򬿢󀀄񵺲򓀃񾥥񸚝򡬚񷄝򸶱򧜇򭽵򤙊򻫞񥜢񶽃򔛯򕥻򞣼񞩔򴾽񸬡򯃨򞘞񖹼򜢗򅐅򅥣򹃩񝿑򭶻򔬩򩽃񒴭򰉀򭚇򍙺򮫟񙋺񫟬񺸽򌇕򇜻񮶆򺠨񞇱񡉬񢔋񝿤򋈼򦿇񽊩񹧢񱣀򸂯򣩌򖬅񆎤򪨣򣋩򢑨򷝵񅤻򟼀񐺎񁖔񩫉񺸶񖵊񛕩򺇨񗦪򋶕񑩦񰶼񸣐񌂹񪽧񣯠򲝿񹬸򃋘򮝣񱙣񏃲񕳤򪽆񽨁򛟮񥓈򟧭򦶲򁇣򘿼򔶙񱛽񑄱񦩃񯈞񋛽񗭽񴞣򦷻񦍭񌃧񘺷񎿶񍀳񖅆򞅙򁾃򠽽񯯖񰐀񷙔򚆔񳘹򸭐񩞞򰻌񧯓򜃶񡼨򛋣򟊤򢨊򠡵򎲜񝬧򫾈򥲚򱊢򪘩򯅽񻎓򊲡򦗲򊽳񇳂񽵉򎴶񲢭񯬬"
U"򏖃񗆦򧼛򙲶򧩉񇽞򆕬񽏯򱂰򿨋񟙾񧚁񟰈򤲊򓞨򂖃򹟣򂺤񎥲򾦨򏠇񍥣񸽻񇰏񹿘򩱗񯑡򛽙񞓧򤼰򷐃񾑔򠽝򨶃򒾋񗐛񣭏񏧹񓾸񛻀򫆃񍪠򴽶񾃀򨜡񥕬񩻞򧦸򵶳񼧭򶼡񮆅򕭬񼏿񸎱񰁁񙹼򺷆򒪍򁵒񢨿񭨛񩷊򪯝򬸍򢡅򙊳򇯗񱍅򓙁񡲷򂯭񔽹񑆢񩹃񝼧񡧃񫀓񰐬񞭲񊯄񒫨񵷹񭼬񖮺򪷥򖿧򫆆򦙥򎛅񲗝򴬭򀥴񮭩򵩍򬝟򞬄񝰞򘴳򇹒򉑞򂰣񁯻񴎗񢪡񦗆񫸡񋬂񎏇񉡎򌇠񼂴򪩰򠔲񥲽򀓚񐧬򺷙򝙵񻁤񒠼񥦨񷶱񷫡򼠲񑜘򆭾򹽫򒃝򅩂򕹌򎩘򧥔񭧝򀍻򬀎򆝬񎟔򥫟򛣶򌌻򆪻񕔡򞸖򿠧񮅘򒻥򲬥񹲔򣈀񝩷򏵭񣕁񶌛񗱍񀫙񳛉񏖶򸴮񫒹򢛇񋳠򻝪򥓎񋫇򻛰񑝚򟻣򘗀񒞂񝦬򯪃񸮂򧀉򀅙񻺣񽮤򟔇񹖛򘹧񣺿񵡜񂢞򂨶򜡡񪳉񧵻򠧆򆯫񾥟򾛟񝥶񳶴򣂫񝾯򮌢򏗄򣯏򵣗򼗕򖖲񑪥񿧒񚋵򗻗򕋚򺿾񺦝򳽯򍆓񗭔񹞵򦲷򌬻򕺽򗔿򩺪򝗽񺳢򟐖򊾇򪚙򇗢򐮇񋓑򻁩񶗼񛎓򩹧񬟗򱯛򱾡򵽠񇁰򜺧򛙙񝻉񏌽񮳦򭌨񞐣񼣡񳺶񴻒򿐂򝃗򍲎򭖉򥒦񗡁򲲅񘞉򍾃񯆨򺀋򊖀򾑎񚕧񋒻򥲢񰳇񴛳񼂝񧈾򊶓򈡺񲘧򠩠򲊁񟃓񴖠򨹋񁓼񍙣򢞀񫹛򥟪򵿳򧴶򎠷򰅊򜓌񖌔򏐣򕺼򀟀񩞭򌀇򘹰񗶮񙏟򒺇񢗑򶸁򈚂񸷹񕓀񵲶򪌚򫭆򾃻򆊍񋿀򏥇򚤗򑴆򚬀񙓗򴬪񴍉򁄻񒥼򽌰򝋡񁻷򯧨񻙑񁔬񋺃񁙾򹬼񊕏򃸂򆋘񫢤򏝇񋎇򝏩񧼿򇅣򢴏񎛺񆩥򕒶񓜘񀽬򵍃񡶏񃡹򗛝򕛇񷥓򫫏񵺢򛃷򝉦򑣿򐾸񋕟񓔥񍕟񫮫񟮜򦩯񪐀񎭌񑤲򛈝򉋦򪯧񄟟񦯑򜲞񛗓򡕞򒯟򃲨񌆕򍧡򘝡񫀴񬸵򄹑򈔟񹬼򧴧򴟩򟢭񟍴򅒰򪣄򍚝񪻮򽬤򺙞񁧦񶼻񫱣񔑋򈨘򖊭򍴩񡯅񝦽񓚖񚋕񫩫񨽵񶻓񞼦򐶄񗮗񹶲򨊥򜶭񏒶񧷃񩛈򞚿񿑩򻃦򇴂򗍖򎸁񪸭񬬑񪱬򺶸񿅠񒪽񸧫񡗍񆥻񓋩򔫓򵾀򞷚񩓽򩎮򟢣򢙳񠩇򆮮򠊔񥑿򾧵򈯴򪍱򡵉񞌺򠊥򎛼򻃓򥉞򂷂񆜃򐜰񎠶򏟮񲯞򿣪񪻊򒉻񚾫򎯶񲡋򞯦򪕐񙣇򶯾񥵪򳱜򥔷򁬵񊧀򺉨򕹉򜻭򪷙򛤖򕒩򥀡򵎟򮗷򧴳򍫽񧗒񏝶񺷂򵜽"
U"򙗄򽂽񄹩񝲎򷤙򤗂򩤺򯇹񅏬򶰠򢌾񣿧򡛾򥲔򿷁񻬥񴓳򔌝򵅻򱾵񶸚򊆵񧹊񿠓񜱇񖸼񱲌񔃜򔫺򵎍򎯨򅩤񊵼򽯚򙶽򭺽񁓚񩖫򟔴񀐼򏳹򋬪񕋟񳫧񙞹񩩺򽄣򱇮񞗴򎧮򺐣򹻺򮳤񾛞򯫌񒺣񺏇򉴓򈌷򓚎񙥼򃛧񁖺򌺩򕵷򓌺񞘿򧌣򮯻򩹁򵓲񬸇񿮃񿀻򜖡򪽹򨻫񌾕򉡥򏛜񍪳򡽸򧅊򤍻񑂶񚧔񟸍񙒈򨃢򼷺񻓲񝢮򯜣񶋙񓿓򎷒񘎴򚍮񋩒򛳿񬏗򴖊񱟤񸷜򧝚򽃭򶳚򦤢񬯳񞝌򸐼񛴁񔖫񟊳񛿻򨜭񗷠񷑃򞟧򊩴񓷸򇚧񡶉򺄷򒞷򜇧򭮀򊾗񁥪򼪹񫻩񳸲򠇡񱽂񝒨񇑇񻼯񢴎򴲙򼼇񁆛򳇄򏭄򾇑񝘦򛵨񋭷򺶑򩎙򑡝񕭆񸄄򯵊񣪟򁃵񳯓򺥫񪶳򤑡򜛥񟝫񯼅񛀻򕑎򑇨򃒻򠂼񥘊񔛽񳿕򵟑񳹘򳧹񡿴򯞁򱊋򦸤񼢥򔧟񈿜򃨸񤾑򾫒򓹢򭸇񭌞򌓴񯀸򾔷򓊜򞅕򗿫򛅵񭬴񶔧񽈩񤪇񫍏񗿥򿿎񬒮򫓸򮛠򊭩򮓧񵢧񮨠򑼞񿤳򜀖񑳝񬖭񭳶񊭪񛔳񇉯񃑈񜠝񏈎򙡪񫶂񊜍򖍳񜀵񄜭񔨖򽎒򟶜򬺠񄿙񑍈񺍝񼻖񂞶򢚙򤱒򯌣񶂌򔁳񹊠򜚛񛹲񏏏򾽼򐖵򤒗񀚈񣜺򲫎򷔾񮁵񻶳򶊳񪳾񫜔򐥧񦊏񷱂򢶂򦱌񕟩񵊆򋗶񪪱񍩯򩺹񇅒񿪡񳳀򈹼򝕇򚭸򺿯򛷮򒮣򤠱񼏜򇾬򦸐򡜂򺟶񮋄򗼙񯼮񞮩񨩿򸿱񿕮񌺖򢶄򋻀򘟌򸦄򷎒򯪅򹾖񲮳񽼮񝓎񭵖񺟌񬩝򜬦񉆾򱽌򩁍򻠽򤺺񲕖򚫤򔓟򄹬򿳚򄧤򪮽򎐦񾑺񌽢񕣸򚆟򔽑񤓵򪜏񷡥񕹙򹑍񸴽񥼒񇠟򣴧򌟭򪪫򥩋񹎤򻻩񃼱򧐿񞛨񲿘񪙻񋥖򍹨򫌮񺹺񚳆򃾦򗰨򒆥򻷘򹖿򽺘񬓞򴊍򝍼򝴞񳾴򙇖򲪕򏙃񘂿򂛊򻨀򱗭򪆦񀷲򣟇򓷐񬸫򐿙򭥈򆷳򖎲񆫩򯮁񕻬򿁴񽎆򏓽񵖙񝹸򄾺򬵺򰹸򷹀򺁪򣭥򉫯񞅱򚯾񅙴񳓃򔃥񷁜񏣔򭎶񌯖򻠊񶈑򳧻񧑇񸄖򟚷񃊽򍋙򓈏񧴃򲇤񻏯񶙋򐄩񓯓򾒀򭯃񩼡񪺗򫦄񱋎񭈺򱳦񩧤򝝪񺫨񴝋򢞂񳽕򉹦򪷕򦴉񭊒񷓀򇯂򑭵񡻮򎪤񕞬򋦑򼿨񣹚񄴢򏶕񏍾򡻮򒊑񌩜򡾥񃗣򏼸򈳀񅐖񳈁񓚐򧱼񊣴񖈽񅏝򾒪򝽃򈫐񃝗񱵃򊶷򘞘񝂁񬵕񬊉񐢥񕦐򫲸򼀉񭃰񚨷񕮎򫩶񙴦񹟛򃍚񞚩򔧞򊒲񭊺"
U"򲸄񤚩񹾯񂂾񵮓򩣺񷩀򨇐񯍵񬇟񘦿򨖾񍊃򩬔򫚇򬮝򛓶񃵁򏛰򂜑򄄯񡏌򟑽񗟙񇟝򆥬񧮎򤹕򀋰򬵦򗦑񮂢򶎲񊢌򼪻񒸷񵮃򊣽񇌍񝵽򽟨񰨚񴡵񆨻򣹇񛂱򶕤񀠋򪴤񨏖񕩧񔠾򀬶񈎒񅙛񼰯򞀤򿨹򠞬񗓬򏞪񒦫򝚜񇩛񄾥񚝄򁻚򝱵򞈠񂍴򷙻򴃊򹖖򘌷񴻮񝩒񀽬򞸰񗙺򚡜񩿃񄞣񴰤򨢄򌬔򬳜򩊀񲢼񛘯򲎽񽝰񦴔򧂘񮳜򕨕񷼃򮩷򂫦򺡨񻎡񽦬򶑡򬽩򂶩񈛒񂪛򊬀򯟲񶣊񢚯򙘯򌋦򵉹񷄹񫒬񌃩񃩀񶷫򳹗񲟏򕇭񽚸񯮩򬡙򒣅񾩜򠛄񞀠򦮔򕜙񗺍񭟤񦇙񬬄򏞋򸝭򶽀򤅷򯞋򩕢񟷯񔢲򻅔򶱌񦪶񽉫򑹰򖄽񬮵򋳗򌁻񩱑򧲙񌆿򁷖񥖲򺚴񛗬򜧦򯝛򜵇򕀹񐑝񗮰򭘪񓷚򼀁򤶣򍸺򠘆򈷙񭊭򖜀񾅜򼁯񨇹򜨧񻉽򼖴񲹣񿴓񉹜򹘄򡾼򨖨򲤼񼻐񲘎񓷔񇱡򝻡񥧮񮋟񡠟򁃆򙁲򲤪򥼷񪦑񜞪򽍲򂈡򛺟񩍻򔾈񤻟򊍟򋋲񦜂񶤿򭒨񑒗򛐛򊦙񒋷򴄌򍃳񄰦򂽎򅾗񞗴񚹠򎠒򡝽򎴮񆍘񣺍򘈙񢳞񣺾񣃊򲎶񧼷񒴯񌼯񕃯񗜍񳟂򼁝񾫻򋔌񿅖򅭞򽦠򑮧񻗠񳯔򁴶򋝒򲗝򆴵򠘹񵲕񭷴򀡛򭛠򘍱򇊜񔔲񻫂񍘉򮴆񦅠򙽱񉁍񱏭񮕍򆟀򙰸񢾴򛙛񭦩񃍱񎪏򑓸򂊈񖫨񖼦񚭥񗱗򮽮򂙑񶣳񵕺񩷣򋝡񃩭񧝥񗘪񋙇񼑷񶒻񽔴񏢄񸅕򦱹񆢋񪷺񳫽򲛯񖘌򟫊򮑄񿝄񥕂򂙿򂢻񉞟񂬹򏌢򵗕񤒢񳌨򞸎񃎂񣛲񔾘񆡈񯡸򀹍񤪽򐬨񣪅򽟛񽊇򬮉񯘾񖭡򹐉񶯄򞞺򨼦򶉿񹔜񲲵򳮚򩢝񼻞򫑨񽂟򤳷񵿸񵽯򈺲򓲃񃟥򸱼񡜘񑾗񨆼񭍙򖢊񧊁򶟣񠺆񟿓񖇠񥞃񂅠񥁯񣠪򃜄񪪱񮾱򻔺򥵂򶆼򷳓񚶽񬄶񛨰񡓻񩩋򂓈򊱿򪇢򇗟򼳛򳹌򉌅򞛜򹗆򵏪񻼩򭿾򣕛񹾙񛗜񌞪򩊊򵆙򳾻򞜥񭓒򹓭򢶓򚼵񲡅򆓳񿲸򸍠򥂈򮣺򷑥񉘾򹌹򹏨񡇸򺖧񕣉񽹠񛾩񧱢񿥢򞷆򵭢񥁎񓥾򵟦񬗺򫏆򴐇񱏌򁩇򦥔򹾧񝲟񧕞򰨤򏄡񩎙򭏮򭞻򄠜򕶷򨊆񬠿򁮾񿳕򶄏񾧫򓫂򭵃򣲫񯺀򏏶񻇒򝄵򅥯񷝩񮘢񌹧򬻦񧢨񸻡񷄂񞹐򌮈񷟷񵏘񷸴񲯙򐯨򡯟񚤧񩋘򌇮񣚫򹙠񎕍򾬼򡭉񛿉񳳴񡏖񥝴򘍙񈐿񼍃񎥹"
U"򊑸񿆶򑚼򾎈򪪖򰷄񫻍񽕓򪥾򚻜򲥙񂋉񟭐򥀌򱡖񌜹򅗠񉳀񒞜򟀰񛽦򃅉񖩘񇳟񜑚򰝉񎂒񾯪񚛐񒨂򻫻񼊌򱰅򭕰򢬟񡬸򘢖񌇭񳃄񁧳򑽼򩊅򪚼򦉖񯮶򻞤򁎬򳑘򧶭񵟑򗅢񍷐򖷱񦼽񣏝򖝏񶥐򞜅򌰷񀕐򤚱򏇦񜍜񴦵򁹗򅬖򛓼򫲬񏶤񅹅񑓣򤗠򛦦򣳾񏸡򋉇򌭓񳟚񇬛񶒐񡾓򆿺񽹬򗸦񂄴򝼷񗦗񘞕򕱟񹥑򖰵񸶣򧭹񉙬򾧰򚓹򱪗񫭹򫊱񞊁򎕿򾹉񽊗񬵩񓦘񫎺񞺴򇖼򱗠򮗳񽽦򃘍񝴨񙗝񬁀򛏠񲭃񥁡񌈌񌲅򣅏񡴐񼾺򱽁򇇊򧊆򑓘򟜗񞽸񐌥񶉛񍚶򛁡񡭂񀺝򖕾򨿘񼶹񩴾򶥹񃆕򆇜򎻠񕬉񊥭򄡷򃀞򵔘񓥷񎇷򓓴񟯜񼼉򴙱񯦾񶟠񖟖򴎓񰳨񆰪򚮊򲾶񖨌񶄉񡼏񢔑򓐗򑱺񆐕򋹖򚡗򶭔򢒮򮎇񫲨񓽀񱄟򘙈񈞮򹧨񤂻񌏡񋃭񒈮򰫄񼋦񒲋񻍁񦴹򑙲񕭫񗘭񘎺񐠛򵒐򩲶񍞦򣦑򀗥񺒓򟦼񖒰񇖭򎴞񟗶򿞼򜽰򔬇򚞺򡣸򗙾񲤭񖺝򋙆񂯅򯓴񢩣򶾣񸋹񞣹񩺲򾷓򍵌򱗬񶃮񨎻򡺴񫳣򗻨򜕇򿦇򿄥򵪷񏋿򇌻񹅊򛇘񺵬򟽌򜟷򟄐򥏷񅮷񕊔򴉭򚊋򺕀񟜮񾽥򴛆򺠍򋗵򼷊򱉓񱻅򫾗򩗸򿍋񏃥񺀀򾴫򱇄񶢀򣶃򞭷򞷖򕉠򟜇򯚿񾷾򯗋񷸟򫨉񝩵񦿉򾧌񩻄򏇻񦍿򏛼򛯿򐚩񙹑򲷥򞠈򻾅򑹡򖖇򛣋򷯘򹇋񛼝񬨁񏿇򟵏񸧼񞍑񴻘򻔶񹎵򘿲򭝦񜥔򉼟򽗇򠼳񹹠񼤅򭯵򷮠򢡷򗄣򂰠񽒹񾭛񣤀򩹈򯙣򳴤򾎬򻵇񋭏򂞅򫯧򍝆񕮫񳐥򕹭񛺱񭕚򕹷񷗃񷧃񜛒򃼮򸈛񇶡򭶹򷆂򩘴򋄃񇔡񏽆򋂘񞵵񚬁򕢪񺲿򵶑򖡝񶿕񴮩񟾿񍉈򤹂򎧴񥒈񟉾񶱌򛛣񮗳񍍃򛛥򽢆򓈏񾿸񟷬򷇦񸛠򧴃򁋁񜦓򙡴񂭽򶗷񜒐񌈃񿲇񴟾񜴶򣉮񚹀񟜒򯾍򦆧򬜪񢫀򉞅򝟿񼠤񒋛񓛷򠬼񡮃񲖯񓼭񹺔򿘉񏉾񪨉򢩧򙩅򇌅񀍷񴧰򊘜񄤅񱞼򑿢򤺁򷫏񇌷򫔁򪫱򋦆򺻹񽳯񮦗򖗖񹾑񃘽򥈉񩔣򤟕򃈩򯩨񄀤񊲷򸚡򼵍򄺭򐎧񽅗򌸯񸝓񽿭򗐿򀣐򁊶񬻗񥹫򂳇򕖯򛑱񏋹񕹗򈍰򱃄񮎺򑰱򋘍򕣃񶧛򸬣񸸑򰲼򯴪򳔷񥟐񦵙򬴷񜧖񺟯򯯌򫲯񶏣񘞢򗸖񍕑򼨔񛖸񙚑񝂢򞾏񍓅񹒟򾛸򘶫򗛹򡜤"
U"񟆹򗓏񵮜򔾕򐰇񲯉򚋆񫍒򸞍򗺹򔺇񺶀򮡹򸱁򋙸񬻖򆲄򂧾򽜳򋠴񛾯򹗡񯖴򊎦񳙼򊽜򺻇񠀸񴏢򾲍򣟕򶭐򜮥񼐮򀢴񗜟򦩘򂆣񐩠񲋚򞳃񹜏񘚞򍉈򒄊񭳒򗸣򱬏򟈶򛌇򔼭񘤋򢫿񶤺򯐰񊮻񳤚򽓤򴳳򽦮򹏷񓊱򖃿򙁡񝴈򁝍򶻲񺙺񀽬򸐱񑖭򚌗񲐸򴈎򂦺򲷄񁈯򉵺򦲏򭁶񛬩񺵶򻄃񯺈򺐕򭝀򰠴򉮏񳺜򓌞򂔋񨑓򰧭򥑔򑗑򫞍񶎹򲢙񨤳񱬷񕬵򖙋򟀴񇨬򞪮򂩼򻋋񙞠񃿛򛓎񶎭򿽞񞯢񫝊򶥎򗧞򂐮񏦊򭮥򦣊򏖨򊗯򢲨񓚍񳵤򛝀򿢶򒼚򬃩򌷼򱹌򙷽򢓿򶫹򔗷񞂜񯚚񎎦򥚧򟚢񓽤򓨄򊽧񚕸񈞕񋟾񂶉񷁅򿜧񲬅񤸼񩽘򢪈򡩯񩒱񬩭򵿖򝎙򀞳񣕞򇔱򒩃򸐕򏀡񜶯񾻂򝪉񨌫򓹽񏻞񇬾򤷹򚿋񙔰򊷷񏾯򏶳򟑪񮾗򢆝񹢣򓵈񯊁򇻗񯸷򬏆򹬹򃹗񭨪򤉫򉓇񗻠񒧽񏿧򾏹񪝏򬿍򔨃򏘭򳾚򊹮񴊓񖙥򝅐񯞮򎲻򜣓򿺉򭋢򩞫򧳋񏿃񯻂񺥩򬑉򀗾򟾐񲤫񪵸򎾲򛲳򞺇򱚤񗲀򐗮򰓑񌏋򯇿񧱞񉓒򓒃񙧦񹿴򿫶򞩛򖠼򐧦񍡋򪾕񮣷񈵽񨯄򗍝򒸻򴥢񴿲򺣮򇏔򖴗񟘐񮏞񷾠򵔌򤶔񙍰񕙗򳤞񸹘򔗡򀊄򴺚򇋯񤴟򿪩򢑫񺕣񒟷򵽧򬌰񠻀򧏫񏠎򥬚򷈺򬰸򏁵񩍇񋸴񌻘񲒷򪫒񟲜񌺎򦙣񙐞򨎁񭕙򋣚񌨆򑥃񛓎򰨒񌤱򇚃򷅑򕬈񛛭򓻒񲃿񊍷񀦺򇗳񫃯񫚥򫦓񰳓񍣍񎊦򧕗񠖸򂕠񱈤񴺐񩧳򷯪򛆇򻠡򺓿򏙋򫺬񺝖򞼂򋪁򏂄򅰞򘣌򮙰񿢝񯰇񰋕񘳙򫛼񚳲򳋼򦹺񿋷񔜩򰙡򑷸񵿭񬛟񻫃񯰞񙤟򩨺򯧦񾛳񾝷񀶧񅺏򙷙򨰳񎨙򞼲򛳡񫲓򈵁򦚢񂯗򺲍򛺀򿗃򆧬񸙜񐢷򊻣񾿥򨼜򢿕򸅿񯵻񋒸񤲑򬹯򝿴򾙺񔃿񾀃򲲁򓓚񡊼񔘋񫒶򆘶򝣽򳂈򩤃񞛒򻷺񭎽򩛩񼩹򥬦򫃅񦲱򽛴񴆠񐴏򡸂񴊶񵟩򲮴񩻆񷭀񲨌񔝥񑵠򖳱򶧙򏟃񢴂񤆝򋮤񈙎򱲣򫹁񳄣񺴘򇇂񡱲񏕹򸨥񺫓򑓈񄳃񜱴񜡃񦨳񪈜򥸢񮃉򴢵񼱽񻑳򑗐񫫙򎙠񿫣򨌻񹹛񆱵򖏘򹇡򎫧񑔾򢧺񵗚񎥬򻃑򱿺򩝛򭾩񳷝򺞛򸖥񢟦򋚲񳘄򼌀򳉎򾬄񅨺򞁥򫙲񟄰򿈉񮇏򥻳򩺩򚕴򹗴򨞷񛍯򲍕򦿇򪿉򷫝񦴣򺷕򗦨"
U"񥑻񇴬񉛻񯮛򟘄񽱷񔟝򭒹񅫤񹃠򋑀򆄿򭼟򥛓򡲈򳵿򥍻񛦿񎇗񶈡򧐅񯛯񹕉򙺧򷬷򾋔򇡆񞲜񪤃񩉢򹥕򻍥򱟃񻸳򋽛񯪷񲏾򱜜򘒉򇝌򈣠񜠀񚇯񹺛񙳯񏭲򍮟򽾤򳶭񩤫񽠘񟐿򝬻򹝧򱭏򒅳񬑝񬇚򚿹򫉜򑀉򟀉񉝙򽬙򚆅򮯼򛿳򐣝񘮡򕷤򺏺򾋽񨘙򯈉񇊭򟝁򊊟񕫘񷺬򓞕򮫵򯳁򝤆򘟸񕝴񞧣򇬣򒞝񠶿򏎬򰃭񖲧񃲺񦟜򖄷񳏿񼔂򮾔򮿪񧿁򤋀񝴝򯢉򐳯򨾻񜭛򅷷򃻞򥹑񲐺񓖺񭖞񫯱񷝁񑙕򮺰񽗸򯔼򥻹񪗠񏢼򕝩򭝭񶱌򢔩򆪢񿓓򨮠򌗕򉲟񆆳򦌈񓖮񜯞򯊚򜮣򛦄򑶝񙗛񢥓񒣴򝫝򫂢񿅦񔒰񗕵򍹝򇦓򤊵򘗟񭀂򾜵񹱾򲎥񥘚򟈡򅧗񵓃񛍨񑻊򨂀񏽝򧸹򫐊򑇍򵶟򔧿򗇢򘛕򐾟񴭉򫍸򭙒񆝬񘙬򶯦񦑏񲳗񱄬򳅘񱝠򒩭򉓳򎧽򮃥򀞲񐧄򶋨񅨹񵘟򕹕񖝋򉋂񧌙򷮖򰥡񡺼񚞄񲖴򷹄򞌂񨛛򁮐񥘼񛒩񍆢򤫸򄋓񕗳򮂡򿄬񙔈򪕘򺸮򤎒񡙊񵳴񩉶򴵖򷼧򄮩򓗢񜶈򞠭񐼳񁩐񑟀򫍙񸪪򶹎񋮘򥆎񅜒񳩃񚺇񹢈񿉝񁨳򽳌񁩗񎏫񮚸򍟋򦤓񅗽򕔙񵝿񪥙񦫍򥕍򝥕򷖶򪿦񆻠򵐒񗚱񹯫񜯎񁣅򊳙򶺺򨭜򝓷򗞳񊚬򷘓򘼴򘭵񩩴򼾑񑊖򗥂򭼓򡏛񁤔򵯬񃛍򌝒񲏀񔌌񇠇򋿿񪴪򌍞򝘁񅺙򺬄򶎱򩕂򤩎򂫕򞯒񎳱򚕚򟕾򊲧񙏱񔈝򨣟񢵲򷨇򆃇񛪅񑝑񈪽򠁴򽩹񊭹򿭉񆌣򳎋򾤬񛟈񹴨񂱾򩈅񚮰񫏱򞡗򜟕򼗠񂑫򶭎򔣀򢲍񝙿񧌭񬨒񹤫򥎏񙅤򞅏򡗒򧔊񯷕򬪍򉌅򴳠񵶬񗢟򻗌򠬌򓮕򁺤򚋎񫊞񅋩񯝩񥗰񋙌򶄄񺁆񨥩򿱿񡗳򼸇񋆫򢿕񴻊򕪹򗚘򚾽򘚸񑪝򢖥񒕭񆱣򶪋񶒌񢀴򟒆򽧞򩼜򈌡򞰲򡬎򙎺򳭀򙹷񟓉򍵈򑐡򻿃񩺊񍕎񄥜񜩴򾌒򽫫򘊭񲖯򜕑񦋮񁛷񮆓򸐄񋚃񅠪񲢔򬅡񳞒򘣒򙀓񵉆񻎎򩁆򄸉񺩫񦙨򚨹񷏫򷯞񺸭񳖋򻯱񿚁򸇣򲮧򶚜򖳤򱀈񵌵񗨠򏵧񩱵򸙬񄳶񌉇򕰹򦵙񟬑񞅴򞷈򱾕񣿽򘲙񫺁񧖵񚾍򉛃񄶕򢤆򤾷򤟺򮟦򀦀񾋯򻎷򬿴񛶞򑝛򖎭񻼹񤽒򢭚򏓇򊁍򓽑򊦇񃫤򩺇񗌉񖦶񬍙򇔥򤳷񳡣򑔌񮪴򈗲򌊔򥙎򖹐򦪰񭈭񦫦򃯒񦤜񦭇񢶓"
U"򅵪񒀷񸉈򨞿񔰇񢆟񨻈򝀈򻭘򙝼򚙦򉳄򜢠򡑷򵯨򤄃񭚜򳛓񴖝񧤆񪸚򗱯񶆒񕲗񤁜򫖱񟹳򧖌򢙂񺣜򃃕򎟧񺴔򄅭񥼑򧛨񽇋򸖑򇲑򾰟񘌠򙋺򈋲򨌕񸯦򚬏񵴙򱴖񝥘򱿆񶈂򁱲򥭒񶳄񟜷񇚈񺵝񶩃񵜭򹥈򿢧񒤺񭂨򼷳򬮬򃌲񡝭񬬚򚳘񖏤񪜋񫫪񥺼򛏙񿕐񴫒򥷋򘶸򄭷򆕢񲮝񰺓񟎴񜓪񅬠򎘳򺾵򬬶򬙚򃎞򶄡򹿜򓄅򳞵򷙜񣸑񜌏񋥡񋴘򹾬򸖉񌜾򱩮򦊄򕗁򛵉񨋧񁑵򚟚򪺣񩵰򆐩򮼓񔝩򫦨񟐎򩘵񒷡񡧣򰧶񖺖񻫱򌼧򇧭񸨁򹨴񯱶񚾙񛔺񹇷񚛻򀵗񳜢򲦁򄘺򨕠񊳸򯆋򁣠򽑗򉡜񟶏񲅍񘯁񅜝򲚭򚓇񢻉򯁪񥰲򻷒񹓑򓇓񚵥񏜜򵭵񙒔򱪌򲥢񾠜򼞹򰨶򍓰񌺂򀻝򼑩򴣝򘐘򩚉򯐬򃵲񋚛򉘙򪋿񤮶򩭒񈭝򫀂򭶗񺊋򞩹򊵅񑙡򇻡򃢃񇌪򚜮񇐸񥊠򖯃򲦈񚟚񔥇򭤺򪼋򞳽񕯣򊬲񶮌򍁿񳨪򫕵񩷠񩨶񭆁򝲧񻖲򦶒򝻳򴜤򙓥򙥟򡜆񶑍򺦷񊓑򡇤򩢙򧺩򡬢񓚏򇯵񇘬񂺏򍍊񌶐񪲴񛓔򢮊򖡽򆴔񳩯񧦾򸂗򆭝񩑫񹲩򡃄򸻜񯉝񹿍򚒵񞈺񑗋񾀒񆩘񵾗񧩀򆱳򭁻񷋅񌸚򮨊񷪒򹍃򉍁񬽿򩵨񻙿򸉺򨌸򌏍񩛼񙝊񘾲򞈰򇪤򳣿񪗠򓁛򮇏򋌂򪯳򊓉񎽨񴍝񣩕񼟽񩔲򎙭򳘁򕘙񗟕򚶪򥫦򻶯򌕨򛴷񖾹򷭕񖰥򶸇񂊟񆵳񖿕񓴼񎢗񾝿񷧟񮃜񯟚񟡗򰄋񞕒񼮇񥳶򔚤񳴬򶙺񨌥򃪿񦿟񫺽򸗩򻿘򵕘򉷊򩪏񩬙񛦒򁼆񰏪򷻦񰭑񫢥򵭌򗠩򥚃򏁿񼎏򸏾򹼟񫇧򢟈񇰑񀥿򗄴򽘊򨧝򃀃򄥧򻾳񉽟򸟏򄰯򿽖򏬥񿾊񧛢򧽨񧳃򘵒򊧯򢱐򕾥񉮽򗐬񾂺񟄠򉯐򍮷򵈲򻿿񑏧򹧲񢞅񰞷񓯸򻞗򼧴򷬡񵾥񻢡񮏀򄸿򂻶񒡫񍢝񶼟򢛜򶾰񬏞򗱐򟝈񺉽񟱓񑏨񸇐򄼗򺟿񢓣񵻲񧪼񿇨񪿫񹔘񏯼򬓼񥞯񈷛򽒗򫟝򻴡񻿃򤑒򊏶񢟲򼤃񱊭񿰮򇍽򳸵򜼅򦱛򧰻򼑝񡯞򤓜񼿽򄼣򾿅򅀁򽼊򘧺񳰷񟿘񛢋񅮾񆉿񻿦򴔇򟺞񛮗򼣨񓘁򤵮񴯲񎢍񍍧񻽱򽏸򢞏򪿬򄶖򇿢򾔍򶍭񏷾񦿝񹄄򿿕򠜾򿗬񗺿򾠍񷯄񛨎򶮋򷬠񎿿򷾙򫸣򧾵򥑙򷯼񢿹򿻍򸰍񭸻񃟶򧇴򯺿򓼠򿑌񻼳򿯭򔍃񆙟򛹉򼯸"
U"񝜥򼏧򿏱򵿊񛲎񗬧򹈊򋈄򆃿񰼨񫿥񗇻񏩑򜟠򲙭񏨼򲧕򷯩򪜫򧝙񏈻񏿊񞏚񽯬񯿳񿒣򞟑򙥁򹞇򚸉򘥦񟅶񖇉򟾣񍷝򾭍򬥭񾣽򽯭򄾆򗀇񏖺񜋧򼃾򷾉񹨽򯨊򶕭򿁖򖛽򦸣񅟾񌉾򹿯񡩀񿽼񷆾򾝭񲞕񹭿򮏬񽠱򈿾򿗯򸿭򰌱򇾷򼸜񡪁򣇰񵴸񸿪򼑩򇾱򀓀򿺭򏦤񿹎񬫧򼖓򖹉񍵦񵧼򒬧񙝣򫲢񓛟򬓽񳍾񽢖򼙊򭜍񆂹񠴓򙢴򵜜񉰜񹧇񘸛񴀺񃟬񆏴򋧳򧦷򎑨񊋎񰬜񊩬񱥸򭦟򋪪򩱎򡜊񶦊򭤌񧃔񏵊񌨰򹪞򮈞񑃄񌡭񱡭򀏿񥌭򛞇򭀁򌆜񏐔񳟟񇶂񨥘񐷔񒦊񭡌񘬸򚽤񷦾򦻵񌌕򚁏񿘼򶕜򨩀񡋆򢒼񢞦񵍒񴶮񣜴񥍗񆖆񺆶򗬷񜃐򯗣򆚇򘉏񎈌񥭴򸷬򙤄񦙨򭕈򼁕񟝌򒗌򩬢򇴑򰃍񦟏񥙹񜻋񵆨򇏢񟏨񦾈򬆮񬤅񪏏򏟋񸛓򥖄򹄹򤥚񮈜񕻩񏁊񉾡񵗣򙬛򜡶򭖗򕕈񸂗򨌁򍲑񋈹򬋷񗗏򯖄򭯋򻓥򭮏򯒭򈰳򭺵򥤘񦹪񢪣񴡛񬆀򨄴򤗙񿚰񩀾򧚇񕅳򵤅򰎞򺛟򝡢򜅝񵞈򴅇򝸄񃪴񆊫򃚍򒴒񏉥򝐐򢻩򎣧񝰪񨭤񩰡񆯂񒵚򏜸򠗐񂂩򦓨񤇕񶙡񗃓񰮭򞎂񺖸򻶅򆥕򥨑򜪄񛠲񺮳񚱡򬄼񟜜񁰮򝇝񥒊񽙥򣭿򉸣񶓠񭪟򃓲񠵟񝰷񣞟񦃅񁙴򽠴򭀚񷤇򀰻񕷋񇏤񬐳񠺁򄓊򴲻򬸧򎹟񢆄񁻎򣯶򂤟񁮇񆱋񭞶򬷮񿐎򩽉򹜇򯞆񆉭񶪣񫇄񗇥򶦖򼘐򱘅񣗹򔭨򤶺򎕭񐽝񶽁򥐄򡝥򤁣򅔦񻫠񊝐񘣞񙽨򨽗򭮘񐽴򱐋򍝵򥐆򽛑򶋕򑫕񳨋򝾸򩑴񬛆񡸥񲬌򺻇񆜒񔭱񮷁񩮲񼼡򵠤񁣝򫨘񚇦񑑯򁺟񴦤򽿪򬺽򓛨򍝛򺣔򨈱򝻠򫦷񵻴򅱅򫜙񤃄񪵴񾒴򘡽񷂜򸵥񮚛򣈊򬧺񬧩򜺾񧕋񯠟򳺑򦶆񐶟򡱺򾑇򩛏񭔙񯫗񞐗򊸱򊪴򉛏򑙅񠆅񘙕򌗢򂖉򘠐񚱇񱝬򫲄񝈀񘂍񚍝񊻼򍿶񶕟򜑔񱣝񱭍񹨔򹖺򌜳񽾤򙯸񻚊񡌔񫳬򰚿򔃤򠗧񰺅񵜣򡭣򛯾񈀷񓹙񳷍򂕍񱮃򘛛񱕺򨾧򰛙򥓩򪸘򛡋򽡢񶡇񵭵񭬒񇻒򪭢񇹻򅧗򯩏񰭴򾭀򗇰򐫁񩘲򃶣򥠅򂦎򋞥񕙿񝟠񙿎򝥾򻟚񲮭񲮇񉭦񜇜򶨮򾻦򨫯򘕷񷮤񦾀񀮄񹣡񽚍򹺔򬼹򎎅򙯒񋑪򷑢򴚺򝕠񨲋򰅥򌼻񷺣򊑡񐷝򭝟񬴞򐸛񦼟"
U"򠿾񢶺򶡖񒆲򗭓򥺢񆽞򈹿񉹓򓖴򲛹򅼮񊯩򷟈򷀃񮖳򀝞񦽹򹓉򟴄򥆐򨁕򤧃򹇴򺒪򟵣񗐳򬫺񧀵񖔂񿦶񺷢򸷥򶷑򫵹񾁶򅶖򨚛򜰃񜊬񔢏򵯉񰁛񒙑򳸉򆽻򯇖񐋼򰽕򞶀򦅺򾐏򭷔񐘿񛺱򖀳򷱭񄳗񻬸񊡰򕾫񦯛򛶟򎦵򻅧򞆁򰭺񫃁񆍰򀮣񩻃򀧾򞅪򞹒񨗢񿚦񐺿񲾭򱪆򃷵򥃂򿔠򺽄򻂻򛦭񽮀򫣨򔛂񔃊񕛉񻛸򥯝򋳷񣘛򾺺򆨽񺠔񥚝򭧡򞗨򽶔򆫚񮞋񝖹񘌫򁬑򵴜򮾜񮙚򝹿򩥧񊑶񰲏򓷗񾴭񫛛񣮤񝛓񫑉򤫹񌧮򷹧񘙔񭋌򙃓񱶻񖾁򅅬񎽛񟕒򛷭񷶫񪜳򵤓򺏀񹮜񧰁񈤁񅲪򼂤񃂂򸾍񦁱񻞾񝀍񑠀񑭹񒨅񽖁񄗓񕀍񐏶񟏆񸝃򉞲򚤵򍇁񳗣򖔽򁶵򭱚񝃙򴋿񊛑򊅺񚱏񻪹򃘔񣯡򂽫򳛋򽑯򁨗򃔾򋦴񮷫񤤲񯄌񛍼򥛟򎤏񇓌򤹡򊂶񠇥񎃋񋹪񨊀񓩈񩽙񞏒򓐙񋲦񧚵򆝍񾘨򲢛񸢞񗳛򯫙񬐌񝋯񍃢򉧖򈍞򷓏򒅈񺏫񟡥񔛯򔑭򗒑񆒃񰋔񹰼򋥎񈳾񚬶򁬠񇞔򰴨񈻗򉂿񬒯򣎢񦳍򅡊򴗚񋇌񾌈򮵘񻟍򆘲񮯆򂄿񾂦񡡀񊍕򊙘򠕲򄳲񘢎񒔲񚓭񨪈񱙧񢹝򄞪򬱘񸠴򧍶񨜱򾀑򈌓񏌧񂻹񴥪񏰰򱷡񘬎񁌚򉲘򠠛񔞈򺞓񹇈񓷋򳊽񔼓򁌒񢚀񃗂򙼓򐋷񃁶򿍖򆪠񟬘򇵆򔽢򆱏򗝟񿴵񈇼򩣡򠧤񮄕򢣯񼭨򲐐񒈉򛁦񛍩񇻡򥪭񐉂񒧭򯈚񆝈򈂛򒌣򐞫򫻗򚓝񂐣񁴭񘡪򘯘񽹂񮏖񣁊򼢨򋣶񇭉򴣄򟡦񩢒򁏐򝃆񶝰񂘸񞝄񞹲񰓬񃧁񎚪򛵲񩚮񧣙򐳠񁄣򙺾񴭆򱃄񢆉񛡆򢝡򬇧񱣕򖛘򣫒񇗰򍅁򴽮򃷂񆫍򴇜񈯏񼿞򀃦񁕢񉊱񓛒򁝗񁾉򘺟񀴘򽄷򪁼񵰄򖢐򖫃򗏘򤰼񾑄򿳞򯈝򍵀򷟬򏒀񾜿򁷃񧜥򱋅򙹴񦂈񂓧񸢂򽓤񏢖򗻋򻱜򰇈򼮷򜽵񷉚򶬏񿚶񙿳򷉳񦽔򁣘򘭵򞾋񎞁򆥲򥗁񶦺񴘔򃼶򸉥񂥭򅵒򽴷򬊢񽰴񳟀򘘇񈙇򤚱񲇝񲭰򯯫򆤆򠣭񸐓򡡦򊝝򠗑򞈉񶩂򫜟񬛟񚶚񹓼򿯋򣹡򭵓򢷦񂱭񀥍񬋖񣡒񄫫񚸟򒫏񅜰񲬆񗟢񡾁񬦣򁶲񝱸񎧧񿻋򈆇񳜣򞱹񤓠񜍰񗆥񉁒򏍎񝜜򽂍򑺴򟪥񩕛񛶣񞞷񸟋򝇶񍻝򚮋񢵩򁈶񬗕򲰚񬗦򸜌񅳂񬶥򊀑򛢷񮓪򛊍򚎀򜴫򲍵򖷛"
U"񚒭񁢸񍤞򪆹񉫙񩕞򼆅򳴖񁮠򔌚񻚔򗨕򮟩򼽰񑊟񃉂񈿪򈿼򬻸򂕎񩽊򣖼򀛪񵨓򻓊򷽓򔯅򹶀򲓶򪾤򨵙񰁝񍻵񽖸񅦺򕌷񕡮񱬶򓳦򮠎򭿂򒬧򡻏򑴕񯚴񫬆񣛖񇚹򽳆񀹬򝹡񘢜񚢶򵦹򘼐򤎺򆰗񃢗񺚃񷝿򛼎񌩫򺋿򬚇򝪷򏹭񈇶򒤶񘻞򓞫򈠟񑺗򑁫򎻜򏊘񵟲񶺑񁕘򴱚񁐐񂫩񖅊򠖜񬫁򾬼񒦅򓝋񰄍񏣂򭫸򥐇񫉥򬄚񒂴񷾶򹬉񨆿񸷑񠑒񇎗񪮊񿂦񰙤򶰣򐦘񌂪򚊲񌰕򺩶򤓮򨎒񨒯򱇘򚮹񌠚򝒧񲘖񤡅񴪌񞈙񓷖񅥪񜶡񻘲򔆴񝈛񛠉򤹗򺀹򥳩򡜵򷨦򊏦򷃨򔃼񎝽򯏃򛮳򾋉򭻦񍝨񧋔񸜸򽻞񒉠򗡁񇱖򬾸򫷚򉟀򘬔򥬉򯝉񵪞򹘉򥷺򀾻񲭍񸗢񉕵򨊻򆥲񆽶򇗩񗗤񁙏񾠽򼵫򋝽񮵿񏮘񎹺򈕯񫸝򪯅򳇝򚙷򚣮񛋏񻶍򷈩򟝹񗏙񭼆򜷟򀜝򰀩񷥵񁽚򡆏򧵿򥴙򌥁򭬯򖟄񰌭򱧄򪼢򹟜񄯴򭬍򗰳򼯼񬗑򗴠񚫯򙏿񀯇񄍷񬬆񐬙򊫙򴠲򂺖򑅦񷽈񁟦񙌣򳇑񚂸򹟥񜦶򛞁񕕷򽳶񛼻򞱿񻈔򲱉򍅸򰇨򻦻򃳮򌻱񥶉򥻩񁩮񽼃񦾢񐛜򸵿񁦃񱉎񢹗򪝾򾂿򝣵򗬖򓃆򙬵񄵜񚻩񜉺񍱫򻗧񱫥򋚆񀄍򻛉񽯥񈸩򷣵񇥱򀢂򌾄񡋸򥛓򺇅񴉖򕏄򤯀򝵻񕽻񻃂򚛶򩥁򵬉򜀗򎶾򽉆򘮁񵬴򱑻񽝭񕛝񴂶񃳊򚖾򭷀񖷷򇗭񾔓򐦎񭡚񧷹񰇁򮶄񍵂񊉛򫩑򴥎򥩰񯔓񉷞򓠹򮓻񂛽񰎁񘰠򙘃񎶾򴿋򿊨񈿒񭰙򫷷򒃥򼫜򜯣򯲶򯌸򶌫򖯸񶌥򜘇򽯉򨰡򼕺񏂔򁻅񩰋񻻗򵲇򗞽񃧬񷽦򾄁񵭍򀻫򠶑򷸈򦸃򚸥񩎙񮮑򟐆񉸋񕶰򩮗񙗂򭨢򓿌񷕣򡚛񁦜񏸝򏟃񊺶򷛄񀦹򛞉򛻡񵉛򮯄򀽋񫓋񅉦񿲌򞷪򷛩򫑚񀛛񵞣򗷵򥿢񩏫򗍟񇝶򐍍򂩁񛐇򚯾򺻔񐍡񉁟򴻜񘒷򞹷񮁁񻅐򵁉򛾾򳐾񎞬񛈩񢷮򷜫򝠌򹙹򚵵񰯬񫋉񵺖򔎉񱻛񎁭񲫀񁭖񻭷򯁉򞾁򛗁򖣷񇭫񇬜򑂘񍨼񀱯񮷸񇭦򷑉񝙅򀹝򂶷򋭳񋭗򡷚򯃩񧷻򤝫򷡍񿄾񬥸򺃨򾵽񜊥񱣇򈼊򫝛򀿗򝏧򷟆񋣯򸼑򝗏򡞂񇌫񶿣򥻨񀐻򢻦򥕱򾧫򯭆򽇓򺏫񸅻򌼇򜚸򿌦򬿏򗟒񇺞򩄊򉽤򉟝򋝇򻪄򐣖򌷵򋫃񴄁򝶉򿮭򠆓򡮗򟈈񶿄򅏢񷟢"
U"񗷇򧰸񜋖򛎘񯠨򽮓򙹷񵼍񾿇񱻝򐯩񿒰򛆆񯮴񹅬򷽄򻸬򻋿򷟍򀘳򛃼񰇹񨟃򮀣򍸵񸼘򪕺򛺹򪿠񫩔򵱞񩿖򾇑򮍪򡙩򧏊񰇤񍾿򝖰򾃾򛦼򙼹򉷑񖬿򢾒򟭡򎾉򿽍򴢄򏤕񷏳񰊿򔭿񰬠򍳝񷅃򩍸򫧙򠷦񮃊񿘧򞋷񽱫򶥑񭪺򎻣򡁉񥙞򢛥򊇟򺩆񋖆񛈠򒃉񡒼񍴒򡚯񲫱򠞉񆻅򰂷񤇰񾷝򠗖򋹢񍿼򓛃񇝮򖜋򟛍񠳲񩘛񥍌򯕒񶲿񗃑򛏩񨾥򈹨򖶮򃸂񯤼򪷅򙿽򚻬񃵘񟇯񝱩񙁺񨰂񪥮򰇫򯒣򨨜񺦧򯫊񊆇񖷀򆳳񕫸򟲨񵼸򮁸򄵐񚿻񽖵򏁒񚮹򝜂򗝇򲡊򽦇򜀇񥝳򭞧򻧩񯿲񽎼򝟧򣛠񈟚񪯅򜮬񳋰񅻺򜆤񝣮򨘴򫵼򝷒򺭯񹈁񻮹򞉇򣞅򌺴򚖧񕛜񟩯񼵬򁏧񁕯񛫕񾬦򭭷񁮡񜙰򋒥񭻅򐎬񢅟񲡴񃴔򎺔򑄊񤭫򗎯򜸣񏻨񶭣񶋁򆶧񙻾񉩻񾣝򘞋򛙏򫶂񪬂򤟪񁖦򾑅򜖲򭳲񁙯򒨪򖚘򥰘񺮮򀦴񖀕񉘡񳤔񦵿򝝉򼮃򹯤򷒍򆮢򝮿򒓌򿵑򾍷񋅔򔭅񗠎򷅳򺾍򷏊񮷃񶷺񳟱񢖩񲬅򇱴񸦘򄏫򻔄򯟖񗢘򑒐񮶏񕭽񵣞򷝵񱹡򿜪򝑍񴷱񟚺񗵯򭖊򾲌򞽉񲸐񻣅򜛨򟫭򩭹򥾶񔖲򖉀񭗁񖃱񓞇񹮬򴃢򲧁񝭻򛝳򬯆񴷪񸉛򀹃񳊋񊮺񵡼򒧍񉕟򫭌񠙧񙚪򕐍򭕸򡠿򋍄򞒛򪣋񆲡򂜜򲁕񑜨򕠘򦧴򏕣񎜵򆅥򶕀򥄸񯇗򝍺񙻝񃕍񍪂򽅽񪌊񍗕򗊨򤭽򙗇񍮢򺹙񵴵򴧜򎼎򤻉򋽷񎶧񂲮񮃳񿬉򻏄򜷟񼱼򲽙򭥟򫰬򜶈򒾵򛃣򳭬򈼪񠏐򗮹򖹵񸾁񽖡񔑙񭳢򻏨񟶋򫇁񝙘񃚶񵻳񞙝򛓚򬗾񛃮񜤞򃲯򖣾򀞽񭬄򈕐򀛪񺽌򘂑񼡁򡮫񁔡򵌕򎟾񿘄񹩼񭖢򡲨񂃽񻃊򈄆򲝪񣲖򪾘񥭰򋀋񛞭񱜴򯺵򑭩򵇧񔅶񺧟񿘻񨈟񥨕򻒐񈝋񷪐򐝠񋒃񤡛񘭡򄴣񳛣񩀝򳍸򃇵򀬒򩣩񃐬񽊀򂭟񋤁򜭀򸫖򇥷񧚋򡌶򵣰񿥨񫽇򱷹񶒺񲨳򫣳򩇹񘛂񏿕򷣣򯬼򭒢񋏁򧋺񷌃򷭾񟚽򫫨򭖭񖱉񥜼򛱯񨊴򙡭򼯱񊏱񻜫񚣷񾵦򸩿򆃗򉞰򹪷򳢑񙕷񭊼񑳛򯄂򆵈򖑄񵄒񆺺򂶽񪨙񪅀񘂚񩻙񽷲򵷥񩬸򭺏򊅤򠖐򂦫򔙖񮛁򂑙򫯣򖂋񽗲񀽬񭷃򤔾򔖺񖭫񆉘񇳤򪺖򖩑򚴐񻁪򀺻񖲻򊢃򝴔򘸍񬑧񝳁򁦬񨍶򬞟"
U"򅮭򮋋򚩖򮛌򌕸񱲒򋋠񁢳򀈑򫸳񩹧򋍲򵴇񌥵񎃊򁞶񉵛򂸑񩝦򢰤񉏪򏆛񆢶񼇆񳬒񐆮񘷽񮘜񽰹򙷕򐪫񌇼񁹔񩐉񍑑񾺺񈫶񭳺򙱶򭖰񄁶񬷛񊟀񰎡򃎙򕂺񮱰񮸢򠹼򴎤򧏧񂋜񵖡򡽦򐃭񤭉񡓙򁙁򀘒񇋫򗝠򷚳򵯊񬹌򽗤򗑋򀽐򰕇򀋽񳭹򲢲񰶑񞐟񣮼񔘘򬱒򪒁񹭞񣅇򁴺򋋤򭍨򧹮񀽦򂺳򭋙򢩗񒐡򬶠񔅦񍡓򃘢񶈝򗮉򤌎򧀩򙚥񁀕򹀕񷅶򼅸򢼮򚒄򭕆񚕢򏟽򞭋򛏌񟮩񁐆򭂇񻞪񞜶򘬳񖫋򊪃񛟐񑆲񮇸򅲎򷀒񗥦񓤅񭵛򟇟򄢴񤰐񐼲񅾳򍎜񁬱񿟛񧑟񋗋񹳱񻵨򬂪򪑸񫘍񪏟򨍂򤲴񗉞򰁾򂗳򮄤񱌺񵌯򢰪򏟗򌜬򺖇򥌷񫠼񆸵򅕭񹽣񠂞񑓯򈠡񐚃򲫰򈣉򮫤񰖬򝡇񆧚񟤘񉷘񭒶򈷂򬧶񆨶򡢤񴎤򩝲񚭙񠶴񇮇񈳛񕛪򏜋񶍚񼬔񕞼񫵇񬧯񡈏񍉢񬥨򦡏񢖉񻗣򋶈񞌲񎪷񙉓򽩺򏬐񂳸񍺊򆰦񙕾񠧹򒣄񴝶񎗼򗮠򃡷򥇜򘋝񥖋򘿎񛔃񵶲񍜰񶪮񁳮񬅘򫳼񪸂򅥗񳆯񓃰򯫅򩣚񶥜񺼷򜃣񍈷񶼾񨐠򥜾񽟪򖎠񉩁򋘍񟌑򄽐򆴠񣌌񢦟񍝘򡢰񭺕򫁾񁻚񹞣񇊜񫻨񛆶򣏁򉌟񗓩򽖹򨇤򩰚򙇔񘵑򠾝񂄠񏡐񚃃򦆏񥸭񗍲򄃣񼹛񯔤򞎸񨿋񹯘񜜯򌕡񘽚򇛽񤕱򻾐򶺌񪵝򚖳񺹦򃗌񦙁񕂝򫃱򂵁򩲊򤋨򽟧򫳪򎫘񣁟򆱠򵑥򎟖񸝓򄮁񌇕񪢻񴞻򟝄񛴕񶲲򵔮򨎂򶨇񼙣񫴗򆳝򞭠񆡤򧩌򂷥񬈯򏺃񎿡񙁾񴂦񊃕򺭮񐪬򤎒񔝫񞡜򰲛򚡞񋥀񥪽򝆺񌑊򭠨򨸛񌫧򝏱񶳷񉽙񭭪񱐨򌹁񦝶򡊣򭺍񇓵񁬝񿼠񢗏򚋘򚡯񫢐񹊐񽓓񻖠񜾭񠔄򨗃񬔍򶣄񓘻񁰻򍨉񣸀򈕸򼕦򰚬򍶖򍯤񘶳򄫊񼡡򸇙񰀕񳂔񎧁򅪹򊮴򁍅񍝭񩬔񏊆򦲂򇒂򇡥򂳴񭫁򑫆򈛪񹜸򁚊򒜞򇢵񮿊򧍷񑳇򭖐򩂔򣻜򕮜񪀴񉹸򾜶񥅡򀍚򜿧򪲬򍗒򘛶񹼁򇠗򕓧򻁞񚔚򨺂򆎀򥬛򏰜򏵢񾖸񅷒񞨾񹝱򝮔򫠭񑺯򱫌񆨀񭤙񮫌򮠯񲭑򫏀򋩵񙣼񉼸򦃃񚭰񲝑񎇬򰵕񻱲򮿷򖦧񆐿򃚐񱵰򫄽򧽺񮠲񼩻򎴃񣶫񔮹񻖟򞷢񵣷񛘆񃮴򺣶򆛖򚿁񢫧񖍿񭃖񽭰򮃀񊚫򦢪񠋧񁩗񝢕񟖇򈸖򀈖򜝦񟈑񐔙򛔻򟏯򹣔򔿜"
U"򼊙򪾽񭏰񲕖񬉡򁚄򼲹񵼾򦟀񒄺񲏄񜄇񋝥򋪖񠦦򁭼񆍆򻰳򪄕񠇌񑮜򰺱򠵹򕯉򍨜񍷘򕣳򊲤񜃛񚔹񬆂񠈛򿺿򹽳񁗍򕝞񢴹򧬕򙾧򇁠򗞝񬾸񷫖񖞅򃷗񦳻񟛡򡉂񽼙򲟷򷪅񮘊񃹍񇛖򄖳񽢢򭾱񈇇񪞥񋭫񾊷򯾹򁴹򄑇򽜩񻫳򓭌񡵮򼕈򠌊򱫘񆺭񵜕򌕆򚮤򾡍򮨒򵫃򋚿񎰮򮼇򹍊񷜨򜒴񷒏򃙷񵙆򻣨񬘙򃭵񐄀򰼸򈔺񢎽񬦱񘶻񞵣򼮐񃩮򺓊񀋫򖔍򦶻򔩺񕥝񷟫򭾔񨥛򢖿򵳏򭞀򾶾񽅬񙩉򜼂򗄘񊱀򨪜򳝸񂋄񵆚񓲲򵛘򪙎񾞴򬫗򪳣񝺔񍻶򫪲򪒒򭳤񘍮򐦢򼾻򤁨򜓭򰮳񽀠񊋢񂳬򏗁򚷝򝖘񿑴򝂍񇓬񥤜򻜛򋳲񀶏򃊱񮺁򅹆򗮹񯪨򗮵񵩿񬢿򕕨򽴭򥓔񼤁򊻗򩷘񵞋򩪟񓧿򔆋򬮤񷽿񷫳񾮸񼘔򯮉񭷚򧔹񷉉񥭣򘼵񰍰򺚷񶞵񃕘񭫠򀺽񳍏񴛡򐋱򂡕񵗥򠖏򬺘򵁺񞟞򟾩񫟓򯜀񈃉򑥿񍰝򋫹򳇫񵆶񷏤񹂯񐮒򵗤򭹹򵣤򕡈򱾞򙈁񑴌򕖼򙠣񈐾񝼅񺋫򚨗򯊿򬐩򠫉򙐅򫪸򴭀򟛊򞖖񝵏񰉜񙼓򪅏񳉱򠱆򨀓򪭵񁁭򏰖򕑥񻶲򁫖񆿛򷭵򑳘򳸌򭯱񟶿򯷍򮔕򾂅񬐏򆄣򺧇򜶱񁭬񴊿񀥭񹚥񗭹񙛐򛒻񷽮񣈨񧳁򳿔򲶮򃬘򃾡򮮖񖶐򧑇񭂱򡷀򷹌񋹌򵞁񰿠򂁵񴰏񷮃򜸹񾇾򋳉򕐗򔬭񕤈򺀕񝁻򫟇񛼺񋟉񃃟񸅣񸏭򠽪򕽤񫨹򿗯񫈸񄤧򁸛򳼄񲀻񿮮񁕁񺫁񜆰򤉯򗓬򷈈񰎽򪦧񼤅򩸎򃚤򆟶򖴵񷁣򬒪񢩻񐑄򎔕򍷤򫜸񉎴񃚻񯽭򞽬򝖐򠤌򺗏򠲞񪪇򚴔򘈨񑽚񌆂򝯘򓙫򫚸񀿸򗫡񋞇򠎉򎘿򏠅񟽿񿁞񘓝񆢓񽥌򛙠򈏮򸗞򒭥񥙛򜐅򯒁򤞆򮿛񳛣򙻋򁼻򺣰񐉂򾰀򬝵񺙦񘶋򔪁򐻿򲪧򗭅򯠄򆵮򑽅񼷉񯝂򧘶򮡹񻟀򸗔򖤵񏟣񝂢񒉵򶕻񸈌򸇧򛶭񓈂񏆓򶻊񣁱򚰿񭫺񞛜򾔅񝨷򃯬񃺁򜾑񴬦򤗗񯶏񏚷򋟢򷾹򹊇񛧟񛘁򍢁񮵻񮡨񶥲򜸨򷝩񤮋񗰂񳹆񝿨򺐝򺝱񳞠񳥝򛊽򧯧񥠺򢵺񺨅򂵷򠼕򖵋򪔮񻚷򠷱򧜃񕽫񬫓򉀋򅜡񗵰򇯺񢞖񫶾򶸽򞈀򈎵񹷺򁗴򼇪񷋍򝽻񭇓񻼘򯗃򐙀򺞋򋫣񷇅򚗰񿭝񐛜򹷱񶡾򍨂򽨽򊭓򱆮򻗮򷈩񝲁򜄠򀧦񖺚񿶑񲇡򚳙񼡁񯛐"
U"򚂴񏚯񽝩򀷍򀢍񟁙򊝓򻭾򽸃򣮃򁸃򻼊񂄾򵿬򝗯򚬋򠜦񋳭򛱘򽖝򈽁򭿝񽗴񗝤򰠄򋅧񠼂򪅪񀇥򮳚򱖼򖕿񳢂򕣣򉜿񍽝񰝹񒡝򈒵񳈢񝱘񞶎񏾼񑏛򧣺񹔾񧖑򬻤򳖏򠧣񣫳񋯧񼽜񼰑񧞧򞮀򇌼򢼐񷍄򣭩򈽾񣠂򱀩򩔪򩚥򗠗򧸄񬧠񷿇򂞞񝙭񷘺򍮾򗻧񇟗򺬰񊎵򛍈񔎗񴁼򛞍񿬱򌎥򮘄񛚽򛰳񼃘񿫽񬡻򓈻񓡘񷛇򵓻񄺢򂝺򣴬򊻖򢸶񞬰򬷵񯭵񤾢񴷔񶕶򐇛񓇦񤉧񰉡򻆱򭛶򷥱򖠢򾸞򇣢񪳳򷨐񸐅򷯡򗽼򪽂򃖎񗮡򇦅򣹪򳰒񾉥򳢧񸣈򞹦񅡯񴰄򕮁񷮓򚻻񝯤񇟨񟕰򍇒񲯀򜠴򶁆񾼁򭷤񬎿򽜔򣋓򻇠򼐨񼣭񷁟񣫴򾵦񼁌򢞊򅝹򺛔񒞕񶬬񧩲򁛧򨸡򂸃򓙩򛕭򾀎񂕷񇜽򒞮񅻿񕣳򮞑񳭡򽡔񲸅񇪊򼔇񞃙򾓇񵗬򶣷򂱌񗙮񭬆򕮅򎸷򧸳򰱯򫍶򢶉񅵳񷖄򷤋򣝐񢃽񎹻򾾄򿢽򡲩򂰅򾲉񑟗򻆷񅚭򌽽򚻚򯡈򻶆򫚦񂻳򲂿򞷙򂻮񶢵򚍨񮲲񻾿񯶩򣭚򶀜򙮅򛎻򺘍񢝱򳋝򬐹򗞷񆁝񵛉򞔘򊁽򎲏񟃋񫻛񾅸򇠲򿈙򜵭򙬗򰊕񒖔򘔿򘞔񶴕򕵞񷻩򄍐򻴺񵟝񅙄񺐏򄵵򴂑񣑳񭫻񻧛񾯑񼞷񻬭򭯑񘿭򤈬񲿶񱑫񇪧񪸏񙅆񵲆񀬋򌴛򘶋񍎽񱒣򎋲򭦢򍳟򭎣񱭄򞫘򙰴򡈅񻹄񮚋򐬙񱛔򻽽񭟒񪱚񀐎񹥁򬖵񫽬񿁿򈑋񄟑񺏣񞛘򺀴񠤇񲠌񁇆񝷭񺋩򇬠񈕞򸵜񱙅񍳕񫲔򎇜񘨳񕚐򡩀򕰬񔙏򛘊񰘋񽳈򙏺񛍥򐶗򥲌񀀀", 67072);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[128];
        l0.apply(x,z0,true);
        float z1[128];
        l1.apply(z0,z1,true);
        float z2[128];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const countdownModel countdown;
}
namespace tl::press {
struct Intent {
V center,contact,owner,other,one,two;
int wait=1,runner=2;
void prepare(const Field &s,const Situation &z,const V *prev){
runner=z.them;
wait=clip(z.b,0,13);
int t=min(z.path.n,wait);
contact=z.path.b[t].p;
if(z.b>15)runner=dist(s.p[2].p,contact)<=dist(s.p[3].p,contact)?2:3;
int u=clip(t+2,2,9);
auto forecast=[&](int j,int h){
return project(drift(s.p[j],h)+prev[j].scale(.42*tab.thrust[h]));
};
one=forecast(runner,3);two=forecast(runner^1,3);
owner=forecast(runner,u);other=forecast(runner^1,u);
V block=contact+accel(V{0,C}-contact)*17;
center=project((owner+block)/2);
}
void more(const Field&s,int flip,float *x)const{
int n=104;
auto put=[&](double v){x[n++]=clamp(v,-3.,3.);};
auto vec=[&](V d,double scale){put(d.x/scale);put(d.y*flip/scale);};
int t=clip(wait+2,3,9);
for(int i=0;i<2;i++){
V q=project(drift(s.p[i],t));V a=drift(s.p[i],3);
vec(center-q,1850);vec(other-q,1950);vec(one-a,1100);vec(two-a,1400);
put((dist(owner,q)-600-tab.radius[t])/1650.);
put((dist(other,q)-600-tab.radius[t])/1650.);
put((dist(one,a)-845)/1450.);
put((dist(two,a)-845)/1450.);
}
assert(n==128);
}
V move(const Field&s,int j,int k,int flip=1)const{
if(k<17){V d=decode(k);d.y*=flip;return d;}
auto &p=s.p[j];
int h=clip(wait+2,3,9);
switch(k){
case 17:return accel(center-drift(p,h));
case 18:return accel(other-drift(p,h));
case 19:return accel(one-drift(p,3));
case 20:return accel(two-drift(p,3));
case 21:return arrive(p,{510,clip(C+(contact.y-C)/5,3370,4630)});
case 22:return accel(contact-drift(p,clip(wait,2,12)));
default:return aim(p,project((other+contact)/2+V{-530,0}),h);
}
}
};
}
namespace tl::press {
struct Pulse {
int still=0,held=0,last=-2,carry=0,since=0,issued=0,turns=0,delay=-1;
V change{},start{},point{};bool possession=false;
void read(const Field&s,int age){
if(!age||age!=last+1){
*this=Pulse{};start=point=s.b.p;
}
last=age;
bool now=s.ready(2)||s.ready(3);
if(now!=possession){turns+=now;since=0;}
else ++since;
if(s.b.v.size()<sq(48))++still;else still=0;
if(now)++held;else held=0;
if(now&&s.b.v.size()>sq(80))carry++;
if(s.p[2].cd==5||s.p[3].cd==5){issued++;if(delay<0)delay=age-1;}
change=(change*3+s.b.p-point)/4;point=s.b.p;possession=now;
}
void extra(const Field&s,const Situation&z,const Intent&i,int left,int diff,int flip,float*x)const{
int k=128;
auto put=[&](double v){x[k++]=clamp(v,-3.,3.);};
put(diff>0);put(max(-1,min(1,diff)));put((left-280.)/240.);put((left-460.)/370.);
put(issued>0);put(issued/4.);put(delay>=0?delay/5.:-1.);put(still/5.);
put(carry/6.);put(held/4.);put(since/10.);put(turns/6.);
put(change.x/370.);put(change.y*flip/370.);
put((s.b.p.y-start.y)*flip/2600.);put((s.b.p.x-start.x)/3000.);
for(int j=2;j<=3;j++){
const Body &p=s.p[j];V d=s.b.p-p.p;
put((d.len()-475)/105.);put((d.x-p.v.x+s.b.v.x)/850.);
put((d.y-p.v.y+s.b.v.y)*flip/850.);put((p.v-s.b.v).dot(d)/max(1.,d.len())/105.);
put((dist(project(drift(p,1)),s.b.p+s.b.v)-465)/155.);
put((p.p.y-C)*flip/2300.);
}
put((dist(s.p[0].p,s.p[1].p)-2740.)/1700.);
put((dist(s.p[2].p,s.p[3].p)-3850.)/1900.);
put((dist(i.contact,{0,C})-3200.)/2600.);put((z.a-z.b)/9.);
assert(k==160);
}
V command(const Field&s,const Intent&i,int j,int action,int flip)const{
if(action<24)return i.move(s,j,action,flip);
auto &p=s.p[j];auto &man=s.p[i.runner];
V contact=i.contact;
V front=project(man.p+change*4+V{-385,0});
int t=clip(i.wait,2,8);
if(action==24)return accel(front-drift(p,4));
if(action==25)return accel(project(drift(man,4))-drift(p,4));
if(action==26)return accel(project(contact+V{-475,0})-drift(p,t));
if(action==27)return aim(p,project((contact+i.owner)/2),t);
if(action==28)return arrive(p,{370,clip(C+(contact.y-C)/8,3500,4500)});
if(action==29)return accel(project(i.other+V{392,0})-drift(p,t+1));
if(action==30)return accel(project(contact+V{180,0})-drift(p,clip(t-1,1,8)));
return (-p.v).cap(40);
}
};
}
namespace tl::press {
Duo anticipate(const Field &s,const V *prev,int age,int style,int scale=100,const Pulse *memory=nullptr,int left=1200,int diff=0){
Pulse local;
if(!memory){local.read(s,age);memory=&local;}
auto &pulse=*memory;
Situation info;info.scan(s);
Intent intent;intent.prepare(s,info,prev);
float logits[2][32]{};
for(int m=0;m<((style&1)?1:2);m++){
int flip=m?-1:1;float x[160],y[64];
info.features(s,prev,age,flip,x);intent.more(s,flip,x);pulse.extra(s,info,intent,left,diff,flip,x);
pressing.run(x,y);
for(int i=0;i<2;i++)for(int j=0;j<32;j++){
int k=m==0||j>=16?j:(16-j)%16;
logits[i][j]+=y[i*32+k];
}
}
Duo d;
for(int i=0;i<2;i++){
float *z=logits[i];int k=max_element(z,z+32)-z;
V a=pulse.command(s,intent,i,k,1);
if(style&2){
double x=0,y=0,total=0;
for(int j=0;j<32;j++){
double p=exp((z[j]-z[k])*(style&1?1.7:.85)*.01*scale);
auto v=pulse.command(s,intent,i,j,1);
x+=v.x*p;y+=v.y*p;total+=p;
}
a=V{ir(1.16*x/total),ir(1.16*y/total)}.cap(40);
}
d.u[i].a=a;
}
info.intercept(s,d);
return d;
}
}
namespace tl::press {
struct Coverage {
Intent intent;
V goal[2],ball;int count=1,team=0;
void prepare(const Field&s,const Situation&z,const V*prev){
intent.prepare(s,z,prev);
ball=intent.contact;count=min(14,z.b);
team=drift(s.p[0],4).y>drift(s.p[1],4).y;
int turn=clip((ball.y-C)*225/max(1250,ball.x),-235,235);
for(int i=0;i<2;i++){
int dir=i==team?-1:1;
int gap=clip(462+count*24,466,630);
goal[i]={475,C+dir*gap+turn};
}
}
void features(const Field&s,const Situation&z,const V*prev,int age,int left,int diff,int flip,float*x)const{
timedFeatures(z,s,prev,age,flip,left,x);
int n=112;
auto emit=[&](double v){x[n++]=clamp(v,-3.,3.);};
emit(diff>0);emit(clamp((left+age-60)/65.f,-1.f,2.f));
emit(clamp((left-75)/48.f,-1.f,2.f));emit(clamp((left-13)/5.f,-1.f,1.f));
emit(left<10);emit(left>38);emit(age>=40);emit(clamp((left+min(age,14)-35)/22.f,-1.f,1.f));
for(int j=0;j<2;j++){
auto &p=s.p[j];
V d=goal[j]-p.p;int sign=j==team?-1:1;
emit(d.x/500.);emit(flip*d.y/560.);
emit((p.p.x-300.)/129.);emit((p.p.y-C-sign*515.)*flip/210.);
emit(p.v.x/107.);emit(p.v.y*flip/98.);
d=goal[j]-drift(p,4);emit(d.x/461.);emit(flip*d.y/410.);
V t=drift(p,clip(count,1,9));
emit((dist(t,ball)-490-tab.radius[clip(count,1,9)])/950.);
emit((dist(t,intent.other)-600.)/1250.);
emit((p.p.y-C)*double(flip)/max(500,p.p.x*2));
emit((p.p.y-ball.y)*flip/1200.);
}
emit((dist(s.p[0].p,s.p[1].p)-1070.)/800.);
emit((s.p[0].p.y+s.p[1].p.y-2*C)*flip/690.);
emit((s.p[0].v.y-s.p[1].v.y)*flip/170.);
emit((ball.x-1910)/1380.);emit((ball.y-C)*flip/1700.);
emit((ball.y-C)*double(flip)/max(500,ball.x));
emit((count-3.)/4.);emit((left-count-7.)/5.);
for(int h:{16,24,34,49,91,157,242,317})emit((left-h)/(h<50?9.:42.));
emit((left+age-204.)/97.);
emit((age-35.)/49.);
emit(left<34&&diff>0);
emit(left<34&&diff<=0);
for(int k=0;k<2;k++){
auto &p=s.p[k];
double d=max(10.,(ball-V{0,C}).len());
V e=project(drift(p,clip(count+2,2,12)));
int sy=e.y>=C?1:-1;
double r=clip((ball.x-310)/710,1,15);
double y=C+clamp((ball.y-C)*e.x/max(300.,double(ball.x)),-950.,950.);
emit((e.y-y)*flip/515.);
emit((e.y-C-sy*750)*flip/246.);
emit((abs(e.y-C)-740)/230.);
emit((e.x-400)/510.);
emit((d/762.+count-left)/9.);
emit((r+count-6.)/5.);
}
assert(n==176);
}
V move(const Field&s,int i,int k,int flip=1)const{
if(k<24)return intent.move(s,i,k,flip);
auto &p=s.p[i];int dir=i==team?-1:1;
auto ctl=[&](V target,int xrate,int yrate){
V e=target-p.p;
return (V{e.x*xrate/100,e.y*yrate/100}.cap(349)-p.v).cap(40);
};
if(k==24)return ctl(goal[i],49,34);
if(k==25)return ctl({300,C+dir*478},68,42);
if(k==26)return ctl({495,C+dir*566},51,26);
if(k==27)return aim(p,goal[i],clip(count+1,2,9));
if(k==28)return ctl({658,C+dir*620+clip((ball.y-C)/7,-250,250)},32,41);
if(k==29)return arrive(p,{322,C+dir*459+clip((ball.y-C)*310/max(920,ball.x),-382,382)});
if(k==30)return accel(ball-drift(p,clip(count+1,2,10)));
return (-p.v).cap(40);
}
};
}
namespace tl::press {
Duo policy(const Field &s,const V *prev,int age,int style,int group=0,int left=1200,int blend=0){
if(!blend)return anticipate(s,prev,age,style);
Situation info;info.scan(s);
Coverage shape;shape.prepare(s,info,prev);
float logits[2][32]{};
int n=style&1?1:2;
for(int m=0;m<n;m++){
float x[176],z[64];
shape.features(s,info,prev,age,left,group,m?-1:1,x);
countdown.run(x,z);
for(int j=0;j<2;j++)for(int i=0;i<32;i++){
int k=m&&i<16?(16-i)%16:i;
logits[j][i]+=z[32*j+k];
}
}
Duo d;
for(int j=0;j<2;j++){
auto l=logits[j];int top=max_element(l,l+32)-l;
V v=shape.move(s,j,top);
if(style&2){
double x=0,y=0,total=0;
for(int i=0;i<32;i++){
double p=exp((l[i]-l[top])*(.017*blend/n));
auto u=shape.move(s,j,i);
x+=p*u.x;y+=p*u.y;total+=p;
}
v=V{ir(1.16*x/total),ir(1.16*y/total)}.cap(40);
}
d.u[j].a=v;
}
info.intercept(s,d);
return d;
}
}
namespace tl {
struct Wall {
V n,t;
bool post;
Wall(const Field &s){
auto b=s.b.p;
post=min(b.x,W-b.x)<min(b.y,H-b.y);
n=post?V{b.x<6000?1:-1,0}:V{0,b.y<4000?1:-1};
t=post?V{0,1}:V{1,0};
}
bool active(const Field&s,int radius=740)const{
auto b=s.b.p;
return min({b.x,W-b.x,b.y,H-b.y})<380&&dist(b,s.p[2].p)<radius&&dist(b,s.p[3].p)<radius;
}
int coord(V p)const{
if(post)return n.x>0?p.x:W-p.x;
return n.y>0?p.y:H-p.y;
}
V frame(int x,int y)const{return n*x+t*y;}
V position(int x,int y)const{return (post?(n.x>0?V{}:V{W,0}):(n.y>0?V{}:V{0,H}))+frame(x,y);}
V align(const Body&p,int at,int speed,int goal=300)const{
int gap=goal-coord(p.p);
int dx=clip(gap/2,-345,345)-p.v.dot(n);
int dy=clip((at-t.dot(p.p))*36/100+speed,-350,350)-p.v.dot(t);
return frame(dx,dy).cap(40);
}
};
}
namespace tl {
namespace presswall {
constexpr int dim=48;
struct Axis {
Wall w;
int sign;
int mid;
int order[4];
Axis(const Field &s):w(s){
sign=w.post?(s.b.p.y<4000?1:-1):-1;
mid=w.post?(sign>0?2510:5490):6000;
int i=dist(s.p[0].p,s.b.p)<=dist(s.p[1].p,s.b.p)?0:1;
if(w.post)i=(s.p[0].p.y-s.p[1].p.y)*sign>0?0:1;
int j=(s.p[2].p-s.p[3].p).dot(w.t)*sign>0?2:3;
order[0]=i;order[1]=1-i;order[2]=j;order[3]=j^1;
}
V convert(V v)const{return {v.dot(w.n),v.dot(w.t)*sign};}
V unflip(V v)const{return w.frame(v.x,v.y*sign);}
void features(const Field&s,int left,float*x)const{
int n=0;
auto vec=[&](V a,float k){V v=convert(a);x[n++]=v.x/k;x[n++]=v.y/k;};
x[n++]=w.post?1.f:-1.f;
x[n++]=clamp((w.coord(s.b.p)-150)/300.f,-1.f,2.f);
x[n++]=clamp(sign*(w.t.dot(s.b.p)-mid)/(w.post?630.f:5200.f),-3.f,3.f);
x[n++]=clamp((left-20)/20.f,-1.f,1.f);
vec(s.b.v,250);
for(int i=0;i<4;i++){
const auto &p=s.p[order[i]];
V delta=p.p-s.b.p;
vec(delta,i<2?2200:560);vec(p.v,290);
x[n++]=p.cd/5.f;
x[n++]=clamp((dist(p.p,s.b.p)-500)/450.f,-1.f,3.f);
auto r=convert(delta);
x[n++]=clamp(r.x/600.f,-2.f,2.f);x[n++]=clamp(r.y/600.f,-2.f,2.f);
}
V d=s.p[order[1]].p-s.p[order[0]].p;
vec(d,2400);vec(s.p[order[0]].v-s.p[order[1]].v,370);
for(int i=0;i<2;i++)for(int j=2;j<4;j++){
x[n++]=clamp((dist(s.p[order[i]].p,s.p[order[j]].p)-600)/1100.f,-1.f,2.f);
}
for(int j=0;j<2;j++)x[n++]=clamp((w.coord(s.p[order[j]].p)-300)/4000.f,-1.f,2.f);
assert(n==dim);
}
};
}
}
namespace tl {
struct splitterModel {
    Linear<48,80> l0;
    Linear<80,80> l1;
    Linear<80,80> l2;
    Linear<80,34> l3;
    splitterModel(){
        Unpack b(
U"񔱥񌘹򦌨򳧜񹳭񜹵򎝁򧎨򳧞򂄐񡂈񐡄񈐥񔨔򂔐񥉧򎡒񩒭񤩘򒕔񥒩񔩔򊔱񵊜򚥴񩚹򖭜򫘵񶋞򚵵񭚹򖭭񋘩񶈞񺵑񩒹񔥜򫖵񵊚򒥔񩒩񔩔򉒱񥉘򚔳񥊨򒥔񩒩񕉔򂄐񥊘򐡔񈒡񄈐򂄐񡂈񐡄񈐡񄈐񺃭񜹵򎝁򧎨򳧜񹳭񜹵򎙁򆼿򯽀򏋸򮲧򅘦񳧺򾰡򝾱򇊇񥿧񉺏򁖴򾸆򛰱񱗄񕦶򚾺񧼩򷿟񒏔򳂬񻓁񲟣򞞾񧸊򑆨񻲔񨦷򸗠񓾹򻍎򌻥򲂭񂧰򥀋񶿵򉼧򨝼򏐡򹡘򧟣򒟎򺆶񧰢򅈻񢼙񉧳򻬄񄾀񽵘񾄕򦅋񔀁򐊁򤿧񓿦򻭒򷻣򤥙򾘂򉼍񓣦򟜵񘓺򬽨򧵫񢎷򿧏򽁛񔣨򉣤񾺟򸘀񵒤򹨽򤾯򹮰񧗀򾖡򗯆񑐁񏓺񲞂򷟒򞽁񦓽񇇰񉿋񩂝򽔕򫊄򾛩򙭘񫿬򏱇񦪝򼰆񇖙񦸂򄽋򞕕񟋿򽫁򷨚񑊍򮝈򏾗򵻟񟷫򾪠򃻆񸥆򳼗񟩡򲒭򹸭񐒑򲎮񧳓򥀂񧻂񟰴񡷐򙏅򠝜򎾁򞲝򒽉񎓻򲬊򍪤򗖽򮄋򉏃񎚙򹐄򟎝򻍺񻞌򿛍񍩾񼻁񳼠񫿲򹩞񸅾򇨇򭞨񇚿񦼽򇯮񮼪򠴦񐾡򵆵񡯺򦞝򳟥񴞅򟺯򲰌򶲻򺴁򃚣񪵇򫪗򶼨񽫩񃭺򕹴򯏲򮛑򑜂񢛣򱟰򹶇񾛩򮀋򿿩򍰄񇋙򓻡򅼏񺸰񷫒򮬍򘥊񏽳񧦂򃼕򞕨񻱭򚈨򿞤񃰵򞧄񝰶񘆞񳽎񗤹򌋝񛮀񻿩򲭝񳸕񠴣򺦎򩰕򿝨񸧌򾟅򒞨򞵅򷾛񝶝򕠄񳹝򂶫񢎉򠗋򲿁򡷢񂪣򚖉򜹭񚂮񴻀򃿭򯌫򾻛򏽕񲦟򎕚񫓴򙰅񭁣򈡷񕧮򝷭򿂊򝺁񯣡񉿬򉮎񸗾񾤺򾿬񻳁򸣍򆮫򝼈򝹸񼋈򞟨򴺳򓧉򓸥񟻮򷽉򘘃򛿆򏹠񦣚򡿪򹮭񙢯񞥹񾽵񜏝򪶲򧄋񂼼򷿼񪺼򾤋򋴃򞭟򭹣񩸇񘔳򈿛򿈓򯊲򞘦򁃧򭗘񐇠򢛇򁄇񃱉񇜓񨜼򫢄򅪎򮧑򂶱񉤙򁨒񓮔򂅛򅀑񘀸񴟌򬴒򐓾񽈮򫧳񧇑񁁮񰕕񡄌򍅩񍽺񬶟񹀍񩤘򥀃񪨹񋲤񀜍򊖕񐦂񨴛񣊠򥂆񚌭򜧗񳢍񞹏񌏋񧦫񲹪񔣌򍩩񍜵򡋸򻼏򤚲񌝫񞊆򊚏񧣝񼂟񯒵񊳇񬧄񟗈񑣙򓂿񂄃򁪩򝐞򁑽򇸂񒠇򇛲򀷊񐃔񅆁񣜚򨟃񿊭񅣒򥭕򁓲񂊂򘜠񔔽񆴔񎑄񯟪򗧾򠈅񂨸򪜈򠆮򖌰򃽋񴲯򇧎񑷄򐩶񄤧񡅶񩃕񴥌񭬴񔑾򀓚򁵀񃦰򀜘񻸇򥁫񅋶񑷶񬊚򶉃񿅩񞁩򐥎񡐠񠡔򎐥򈙞򇾱񑱮򨊏򎛍񑧞񈄤񒕶򅜏"
U"򦤚򥅍񝿄񿬕򐣶񢑹򶓪񢝠򻇟򚳞񩬆񴪫򋀞񰐲򅈜񄸬򪜦񛃃񏏍񣴐򒈙񳇮񃐔񓺊񠠼򚅬򫓪򩥈񥵻򈘒񅄹񠊯񲀨򘧤򡳸񣩆򛑌񦋷񝙶񵛷񈶏񹧖񱃘񁵃񛂮򒪺򽂋񽾠񙀭򽏌򓵌򘅎񟿣򄇂򀾋񰀽񖌷񯶣򋊍򼗮񑚾񮠮򭃡򩁶񈢆񒊚񦽈񀪚񕾩񵅈򩰙򠖺񚷹򄫼򊤫򚼫򣱡򳯨򧬪񈨵񅱠򩽱񐵑񜶬򥂝񰳆񨰥򬍲򱿪񂺓񦚩򼊒򔊌񰄇򓕶򕨵򵝛򟕎񘅊񪃉򁏄򏵉񖖇򓄌񵼉񈉐񠓤񧎋񊟄򶎇񹼳񻱚񞷁񬺃񼆶񑳞񬫬򾈗񇝣񜚪񈮁򥥐񥖜񀏱򳙂񿟆񟋛񥄞򆬹򚖙񐇛򸢥񥈆񁾀򘊎򩮣񍊚򻲐򼀀򈋅򝠏񣃚񔓎񑤪񶭟򲰂򻯽񵏃򧕀񵐄񽜃򲲜򈦮򨓜񁎎򔙕񗣉򭝚򘁩򯀔񻦢񃲰򊀤򀓱񱊱񃪝񪮋񒛨򧁊񌬷򃠛򜊥񡊔񶠪񿃓򣜤񽶍򖮺񋰪񤨶񙼂򼐛񨼥񬾯񨮔򌵪򵔩񲙱񒡔򹖾񽍆򫃴򘒜򖏛񜭩񤱥򤱓񏖏񵈈򓓆񚧔򃡟񌍐򏭗񣫞񿱐򛗢񼃐񕏊򋒛񈗋򰦦񣆑񱗾񃱡򷺈򶛎񿬺򶉃򢡛򈩹򴱶򴎴񢩇񭤺򈾮򦳠񎱞񫤲򛾱򮬭򁞧񊅂񜕋񲈔򀄺򛪾񔷖򾍔򳐸񡏺򕖯򀃧񓓡񊞺򨸚򬕚񶧶򝛾򑄆򦭔񀁀񥚭񎞂񼽍򄧃񞹚񃠅򷕰񞓞񙛸򠥵񹭂򮢥񆣗򍂻񇋢񼵱񘟘񁲯񟵪񝦮񂖺񟗪򇭜񶨷񟁭򳭫񒂇򗳾򪼊򧁲񪐍򍓺񑘒򪗟񕱗񀆽񭏆񷚷򡑅񐁋򥬹򟇌񨖞񟆑򪧎򶢓񋖌򎣶񻗷򏜿򈣕񾩧񧂘񱀌򨱿񳂏򐂵򒵄񰞓񉆕񕋊򒾗񗁙񢉇񒩆򘔰񚆈򋢛򅔴򼥓񟏂񵉖򋎀񍐆򔱀򖛸񶢻򅖧񆚯򛚿񔆜񝡮񩲥񭜍򲖰򌦮򒉾򁪨񨀝񃬴񎩜򁧛񢒨񿜒񄟥񑫚񋣓񥪺񇹮񺲱򔃉񻧗򓂏񱰴񹹰񪎐񤈕򵆀򕿻񷡦򭆾򇶃򆝰񾎗򗥋񩚵񟢔򡗵򲔖񸩯񇙹򤖾񌹑񬸼򞶅񠇓򒡫񏎷򳁆񃅙򋎯򦙾򡥉򲿷񎙼򻱘񷭄򰙎񬑮򻕁񲵛񵝑򏃻򠒭򄥇񢻽񣌸񯪭񵊘򈿐񑕤򨖮򦫭񃨁򟻧񈌐񣖕񌢣񵴁񑾦򞼃򔂃񻂗򧛻񮀙񄿆񏑘񡅶򨘾񬆷񝵊򤨐񚏆񯧇򎌌񝨔򺱭񚪟񺮞񄬢񑀅򷾄񁬍񮏔򜽉񊉁񘣙񵜼򈢛򗅟񜗰񎓩򠶖񴙔򱑌򽁷񐙗򠆳򕓾񆱁򆁋򇏱򊶦򩃛򔁜򐋃񓸂򲔎񧗥񱗏񲽐򃖭񠧹񂴆򟌌񂊊񶝬񍴸񇄉򢮈򆿅񆟒򟐒񽉉񸛵򰳞򍅹򉠩"
U"򎇻򓯰򤁅񫎬򞗑񬙮򫗤򇗾򣠢򂪎򱯰񕐧򶓩򢄁򦷪򡸪򈋋򵜛򜉓򜧱񵼓򩐁򪘙򆢈򔪸򒒥򀐚򃅻񐤹񝒻񞤪񒮃򾼢򭁕򯵤񯽷򹅓񱈯򒉲򈹃򥖩񺝓񠠹񙨧񃾽񂚉񘶙񿪮򩮹򍔙񃔛񶩺񃰡񦡏򯜨񅦂񁯶򙔯򊬏򍵻񀨉񄇙򙭊񉹸񒘹򋻾򏎛򍢺򐾁񗂈򊍼񯂫񹴌񌔝򹇞򉮍񘽗񚌂񉨔򚚫񜀜񤏗񫹄񲸌򉅼񎋭򙇖򴇖񩙕񄁶򄮙񗍇򅒻򽰉񂜞򀋐򴕺񸻹򢁎򥕡򅅤񬛐񽤫򚹁򶮍񡸙򛆒񜜟񯾝򇀟򟡏򫐶񃸬򄾢񜀦񩯨񘭗򰘭񓷮񪿩񖪶򙊼񫍺񘠈򹖣򈒃򜶠񵼈򴫳򌏪񄷀򰹪򜔊񆁯񆏸򠑣򹌶򧥝򢏅񣂼񛢩񋷂򰘗򨽆񼲩񐍉򀵂񊋚񻬎򹢊񑵲񼚺򆭨񀤄񓱅򤓦񤕺򉒰򷂯򸪵񡭰򫞲񌉅񻾲񦾶񵮞򅷹񣔽񈀨񱹾򳥞񀠐򳨙񇿓񊘠񢈞򱯘񅺌񰡚񼜆񃆢򓕢񃚎񛕸򽦿򃀮򖔍񪏯񯐡򤥯񤧜򨦰񝥐񕈘򻂘񺣎򴵳򡕢񑝅񧛊򇮿񒏾񎧍񕂆񀂄򺙏򅩸򓹜񂔵򆱰򌵞񵉣񽥰򁄬񝁔񴇷񣜨򄎋񎔚򇣳񑟼񾇩񁤳򍒑񧮴񁭜򔢕񜨫񱴟򵆟񳠣򾤲򤊰򦴂򥻒򊑒񎬴򑒇򭝯򵧔񜆥򎵌򴒗񔂸򈣖񅊤񳹟򨮹񒵵񙬭񭈰򵣬򶅶򖫸򙉇򕞅񖝭񓈉򢧌򼭄񭉉򑐊񜎔񢇳򼠞򌃚񶝡򷦛񋕭򖘼񙌉򰙢򸸓񍚦򗳷񿘎򐍿񀃋񉡒򦤴񂄃򭓖򳵏񩷑񎴡񮎎򄳵񐚊񠃽񙜶񚄷򍾞񞱜򧕦򔃷򀌯򌕮񆣆񦇏񞡃򷋔򗒣򧐗񧬿򷣸񥶨򛮏򔓍򨁡򅕍񖌮򢴖񸕷񚁀򞛙񇪠򠋐򉦛񞅐򊇬򤴁񪕼񭃒񪣨񬩞򊑀񖬒򎫛񎶐񭡏򨝤񄶊񶋭򱯢񄆜򫺾񗃤򸕉񤞕򑷋񹼫񙈴򣯮򋄪񔛛񛒒񉅫񮘔񄡌񄵊񴞒񜎢򑇲򈀾򪆞򣠱򨫙񸜌񲢖񊂟򌨪򨤓򚻡񔬏񑒣򚂢򡽪򤟙񲁖񠧙򊶟򪞱񬽷񷥮񈏙񵃨򏇾񣁘򈺉򺅉񙇔򢰢򼞐񜈶񀡰񙔗򵬎򡚂񘮴򜯔񉀕񢘂񣖂񒨧񑰶򥨭򉕆񐎕񪒖򍞝񠿹򡀱򁉗񎨢򠅙򐊣򝗭񧵮򔽟񐅸򇻝񞔨񦴅򏹤򘩷񇛵񫡕򾱋򍟶򵐒򣒂򒺷򰐞򱸻񙽱񣌑򱟗򕌹򯤭񼺳񫥞񁭿񥇺񢤿񢃊񛩱򕓏񊤶񐃈򀍛򥨼񋧠򁄢򪭜򓼚򡜕򋅒񘖞񅏙񄄨񨓵򒋖򨸼򈌕򫵤񆢣򙱌򒀋񲉬񜎴򉦪񱱇򲫱򯯏򢉩񀃲񉰠񬬜򥔭񔜬򰄃򲶨򀌰򧴅򚟋񀑆񊀃񧷈񨴌򡙀"
U"񛵠񌀴񊥑򦥺򦳀񚃝򉭒񖭪񋧒򩐗񫞣񙬤񕁈򯘎򜯶򔪒򪞥򯚙񿱅񖮹񲸐򔸷񨠖񺛊񏏣򄐱񏄌򠨏򨔬򻇼񝬃񱨿򜘯򄯝񚣧򎻏򏻔񁙅񳐀񋉘񻃖򛨇򮍻򣇋񄊊򭾘񕂜򄫛񳯺񀼕򒕣򢓄񙯬񲖅򁧗񾣳򯬝񸍄򑍕򩏼򊔀򥡓򴎘񊭭򡆖񳽌򄴖񜁬񦘤򇮋񔶾񪣛򖌙񩶣񟝮򀵥񾾟񑂤񍂵񞨽򬭩񤩧򄸹򅁡򔶾񣀆񕶇񥣂򋂗񗴾񠷁򒞂򦠏򯪗񎇱񶒦񔶙񚱛񝪝򅉻񅚜򈉗񘤎񟗊򡈽񢺤񫺖򉨂򑀯򸧲򶈞񦃉񗋸񘬢򴔈򁾈򭫣񤷞򽈥򧻌񇿣񢍬񹬦򢁏񒡥񻤇򡺰򆜹񴬷򥏆򅶪񶛦񑉂򥍝򋝱򃵖򎡝񡙪񜀺񡣚񩪽񄄑򀱿񞋦򷞱򇝑񶖛򕟻񨽭򋂑񼒦񨛙򔅟񡫝񏶛򤁣򃈈񹂙񲕍򧿠񋆳򕡛򝺈򶜺񄘐򓻑򈣵򤊕򇢓񋎏򚻎񆕹򤞺񮸸񰙰񜌌򄻎򵞓򵟞񘤴񾎎񻾴򂕭񆍈򕰂򍪟񊡫򘗮򿈀򑸍񱲉򪤀񩦲򖜮񟎗񰇘񐳫򹒮񂣁񑙉񍩵򊌖񬸕񫲷񠳴򹜿񁐥񛃍񥎯򱺊񤖸񝾝񜵎񼒥񤒚񏙂񠈜񖳧򔖳񺘙򉘌񵕰򤇤񐵀򣺇񍿐񟍃񐭛񹟌񎣨򤆌񆜊򶑐򟐢񻡎򦩘񀖥񎍉񊚺񀽞񸔡򄦼񞎢򐓕򧾬򝣽񃜫񖆮򓫊񆊄񩛋򸘗񣮖򏉷򹚡򛑼񴁼򕮷򆧮򩼙񣮧򣩨񉚒񉁒򤗓񳣡򌿇񀛘񤊝񐏒񆂝򬩱񃼩񎰢򾊍򴻳񝁾񗻌񎏧񐉂񄰪񗏫񨽋򭄊񷳀񭧪񾏂򏝋񷳿򧹒򨇡򳞁򩋧񘟐򰀀򏕼򷋾򇕝򣤇񧰠򪠊򼡯񰚻񶏲򇴡񚦸񂒾񗓳򇉰񋑒򺹴񛝯򊽄񉣇񱽼񅵎񲸊򠧆򩲉򚥺񴾩񮨆򾷅񵊻񯰗񭙱񄰶񰀧򬚖񷸒򦝘򃂮񥢩򹕔񺖦򏠸򧙥򂬼񢋕񾡺񛰬񂝦򀊠򽨪򎊽񂤤򸡲򬡵񫐷򠗕򽘊򍰤񦔝򦽥򞑚񚑻򌭲񳿟񚒻򫥋񣵷򆠁񸘄򄹯򓱜񶆻򱒤򽾬񳢞򟈓򡻷񖓱񵧞񓰜򧰰򌧆򈨆񎯿񱏿򓜊򏻜򾆡򎃂򂝞񣬈򩆈򹏄򳝚򏃱񜴨򭾞񬧷񂙱񗷠򾈲򏱲򌿝򸃛򎥪񽔫򉍲򉶓񖜕񗲡򽅀򿫍򻛣򯷅򲖵򼟞񧂲񜔨򇼷򕉛񾇼򤼳򮿜񦗆񣙷򿸋򁏪򽇰񉾼򹁗򑽅񲓹򺷥񓺊򃫗򿀅񸱕򷿅򓊁񯽎񌹗򰽮򌴇򌬬򳙳񉿕򱄙񟢡򓟮򸷲򹱛񇌽񹏯񻋲򏴞򿞗򳏍򳂬򯝩񡎗򳮬񤀒񴧅򿿶񉿗򋎔򽼌򇽊񥈄򬺰򦚟򿗎򨅁񟤀񹍺񧭨򝐭񶙠򨛛񣾋򘉖򺂬򭷚򛁓򸧛񌳮"
U"񹷗񓱘򬸳񝱑񤓷񚳺򏟩򸩘񝿾򲑲򟹮򹫶񷗸񳏅򞎅򞇸񼄃򏻿򏭅򿱛񃖏򇚤򯬃򖧨򽐀򗛑򾅛򟻜񹅴򵱂򋞾򰌳򓽋񜵫񉤂񭽵񽹙񢋸񿪴򽴺򱶵򡷋񾚥򽮋򺸍񺾌򞟰򻵄򷹄񷨓񀾛򮷩򥌊񕯮񱔣򜇞򶦱񿼫񖤛򧦣򏫂򇃗򌾿򤷣򴞝򭗫򽫕񛬡򱹁񢸃򈓛򕿭򳆵򳕁񭸃񇋓򭽴񓁜񤿖񞷶񭽭򬀄񥯪򍓬򺎆򹷧򥹿򿠌򓓽򗿹񚟉򂩳񻰁򟺖򲏟򹖇񶺕򉚙񟑯򖿜񡩯򢌇񯌳񖯷򑽩򚫄򕰂򾹢񭹣򂓾򿾼򕡥򟷙񘴱򚧺򯌐򇉢񫮅򷶵򉺺񣓩򿾍򉨅򷂋򛒁򾐁򉽧񜍠񣪍򶠃򽗁򝏥񧻪򇧡򽣡򦾕򧷢񒏘񚞁򮃂򵠁񸍼񆇺򫬦񛞸򼭡򳫽򜠛񷠱򧚻񌾏򀯒񰪄񞡸򦺨򩿞񥲠򯛷򂉔򝙶򽪝񘤦񳗇򜟤򣽒񨔓񴞔񚆝񦬁򯙾򞖫򏋞񤳄񳈴񩦶򴻅񵼞񳸜񥹪򣳺񮸦򓘚񊟇񮫸񃻸񱓣򾏝񄨑򺯣򩸭򩻤񣔡򥎻򰊱򖁢򨺠򟵪򒀀򔛩񚷼򵊯񾼇񺴌񞣌򎉜񦀜񿆦򵔔򯪭񞳂򌞾򗮷񹰚񁴞򒫔񚏓򦓿򘙚򹍂򵰷򊲍񕸳򻞞򲧯񠡖񚖴񼺡򑈍򕻀񇓒򗳽񜞍񞮔񥈫񊅡񞲒񐢋򧱄񣫞񼌦񋝪񐂶񁔩򥛸򰘽񂯩񚸽򪴖񋫹򒛅򓎺򋝻򰾰񼮚򢓴򕝀򽂆񠨒񦘉񍣟򨆴񾒟񏨞񘾈򫅮񯮨򚢭񄟩򏧵񠷬򐻱񾫞򕴍񰅡򢤅񳧍򈬫򦲊񌺢򢶱񌌎򅬗񚻥򰫏򮫣򡮰򭲴񝒓򺀩񮞣򱾹򚸁񗬝򂲤񝞨򓂽򴷜򬔦򂩒򳡕񒸳򴪁򭙩򗈐򥠓񠵫򑡡򩖫񶮣򕗞񒻅򜾒򄾁񁪿񑚎񖻩򽍟񫳈񬀵񻓧񒥵񯛦򇥻񆆼񟶜񶄎񻶤񡃮򣴘򪎶򪈋򔷘񥸙񐳕񪈸򩀜򢻧񳎌񟋣񋖃򐧋񊑙񦴅񷦬򓘄񊬙񪁒񌄙򬴬򥊌񨢉򈝞򓫺򩮸򠯛񝏺񇐊񝖈񭭉򶍇񩪣򁟠򤊌񴝅񂛀򾅺񼃸򙃯򬚌񵶿򷟷񍞓񹹐񷐬񘞛񠵗򪑷񭺺򸾽򩕀񧹕򠤘򼩅򀘥񅿋򯊛򂑵򘷬񄜬񻙿񾯤񎌠򳿒񓶚򿃶򠩐򛏧񪓌򐯙򥤀򖌵򜅫򘪜򧸘񠯛򖘯򱑤򵲌򬺂񴢥񏆗񘮶񳒆񲟬򹫨񅪌񼟮񋪚򍁏񎰈򢪈򢆒򀞻򣐨񮥔򨐟򜉋񰯛񀒾򛤜񯍮񢇍򋕬񫞒򓷁򩤙񬏬񠈎񁚳򥫹񀒼򯗅񜶉򍴢񲹅򫻿򂜽򸬉򽳰񌨊񼾠򌌣񤵈򦤱񡏫򅻇񐏔򅮈񥒞񠄪񗍣񏛱򙓌򬄇򁒱񧉅򅲮򵸒񶶦򂫾񟚿񃡒򐙔񛊅񼖼򨷴񳤺񽧏񧓗򣔦"
U"򃹥񚡠񇺝񧹩񅶻򊘂򊟳򨞖򍾸򩟗򠀚񚱥񭆦񵨙񊧞򢴘񱹾򸊡񸂕񼉆񗝷񆦅񞭬񹘛򐺦񯕘򵝪񹚤񾅛񙠢񣌉񔞲򑄍񞣶򜩹񋻎򞄅򥧁򆗳񖴰񞦱񆰬񫥯򇁦򦏫򖔰򽊶񉖬񬻱򕌼򡱤򸴩񠊀񿙺񝢷򷣏񪧑򵰄򠗓񨇗񟱹񛟆򌒲򶮗򪵍񯠦񱂯񯀯񨜛򐋢񮶂񛢯򽪞񑠂񎖫񼖯񏵆򏔧򈒺򵭵򘯤򔔿򎚱򙽈񇒗򪽓򎂴񉊀񢆦񝗰񷿌򠑆񕡞򽑁񚏖򅥔񫫼񙙠򒤔񚨲򏹶񾖸򪹕򶤻񶁗񧙉񷇖򙳋򛏢򴸒򵨭򯑇򴵹񦪂򠡤򽟫򡴫򍔔񾇩񸾭򘅅񨎍񦮝񌒤򹌩򮝾򒡜򴫙񹆲񺲥򓒭򮔶񑗏򪠭񀱑񶪭񘅋񷵩񎈥񌙮򹕷񧔜񙢇񝓎񣲄򯽷񛭌򰹻񺗸񔪌򓖼򸒧񹥟񬣘񡲖򃘲򁙋򓗉򶶇񣕾򟧊񞑫񶁾򳒸񃅚򍼙򂨨񍽷񡎝񣮦򳯆򏔝񭄙񻸰񉚮򡽅򾇕񸭞񻘤񩜮񕕎񒼏򂺩񐂼򯁓񹘪񰜂򮞼򏓯񊛵򾛎񵢎񤄞񰪐򾶹򨺯򵨃񱀏񑲈򑣺򙒹񻩱񊍌񘞜򕡜򵟪򎴴򹰕񐗸񲄠񸬢񲈵񚀍򓬤񎫒񡩘񭨟񽍱񐼖񩣾񋕄򠺝򺎉򒛞񈭖񍯧񙎦񍄂񶝌򬉗񡙬򂼡񪇍򊆒򦡐񻯚񨺒򕤪򋁜񐽿񘾔򻤰񳗱񉹂񮹛񓪼񥋮򩯌򩒒򺤘񜗋򻅓򔲭񦟠򑅛񵟉񏲍񖥅񚀇򦧰򠖑񣇩񶄟򑁸񦕾񠰋򰧃񈅀򭧱񫪦򐨵򍝹񪫬񩶔򈦾򙴙򇎆񅳻񦂙񂅝򰢖򭆺򙰛񝢌򲆍񪨀񊵿򷨘򖖯񻖦񰴻񥺰񼕕򗟛񓈮񞮒򿟶񁘲򨻖񾑕򟪡򄕎򜏁򕆞񧷩񵌜򪗵򕋐򿞑򡲾񉉬񔷙񟑈򥓍򏥲򵨻򃗺񒻅񜥍򔠛񪆔򥣃񠻕񳼷򥳽񵪳򖅻񙥝񰦣򳛢񶢇񩩃򎒅񊭘򏡮񻒲򛒣򨓌򴼞򕊞򗧾񈫾񡗮񤈒񀹵񹭥񰲊񪩐񺇍򶹜򁌊񏮮񹤍򕫴򀹱񃀭񳞆򂫕񶌴򂘵򷲝񥩮򜾐򃧻򢱅񰌀򓜗򿯴򢽽򏽛򅽓񑲟򫡿򉆈񔥐򷵻򚭐򃈨񯝪񞝾񍞸񔀭񂁉񎪶񩈼򳽒񢙊򅱴򩒐򷐶񓻃񥒁񨼶񗇶򃣖񓃊񈡺򊩢򕘷񡄮򁧿򹊧񂔷򀏑򔍭񍑊򬑽񧦸񊰔򄿜򪽚񽇫񀑦񍡬񣥕񔆺񓣭񯛒񂅣񂅥񃫄񹪗񮢛򎌲򏉒񼛘򃎑򓺐򌝄򇨉񌱰򣐵񑲶񲢯񪀠򸹐񴀲򸾞񯖫񢱸򹸐򴚟񤫢򍒅񋊣񥳔񱶉򳕪򃾁򬮮񫸈򼿮򳉵񽱂򩪦򃉾򈪎򢎁򸕜򇻻򇙾򝟆򇰌򨾹񺭱򾷈񠨃򄨟򁿷񫎱񳴓񤕜򍮈񷄛򁝑񨃏񖏁񚲈񫋸򲖼"
U"񜈞򵡓񤡺񴞻򘬪򣱕򩼞񽵐񝥫񬝘񞸠񝄕񕶕񡁋񼟬򷱻񉈣򇢔񐉳񨶸򔧼򵧇򫽸񍞍򾞸񮇤񦲁񭕍򋆮񈈑񬷅򏨏񝻣򸾺񳌯񫣙񚯇񽔣򕘚򙬮񪙔񏪏񺪙񼺠򫐄򲠠񥏹񚹝򯉩񠒵򶣸񑮨򽹻򒋋񃙩򦤑򲁤򯓞񸾦򡺵񄞩񧺤򖭨򹗤򻲆򉃵񺲞򍣞򶷶񾣧񂙈񒉊򮭻򔿫񃟺񍺰񛰍񒩎򊛵񝿮򼟻򪻁񷪡񪒹񞗚򽔅򀉇򗰳򜼑񶠹򹯞򪹠򞙪򵄔񚤐򾲭򎹎򄔛񡫹񉐕񄏩򌐤񥺁񮳑򳔑񯙨񊦷򽇟򑻑񱐢񤆎񮍇򵘚򈹾񶽑򦡿򙒭񡝊򹋶򕽉񨡸񒝄񀊠񶢿񚡌򂚟񽏝񞎧򖈎񮕥򈺺򓭸򂲖򧐂򞲦򺒕񁇄񗃗񨵞񂽰򊲭򷗆򟴶񶩫򤛂񲾕򘟢򱆃񢋬򀛔򰎂򟥖񶮛񵃹򚝔񻋂򝆲񃑝񟚊򭖶񿊬񝨏񙻝򍰋򌮐񻵳򲑃򓛬񓡩򙦵񧓮򯊛񗏯񆽳򴮬򗈞񞋐򧤶򷓽񣃗񯐤򆅰񽖏񒝕񎣵񘕘򓯃񛛂򬩲񔒤򘆥򤥦񟇓񣱧򕴪񮵋򕅷񨛒򟉶񪭌򵗨򎩀򄨞򃓂򗢌򿫟񹥈񮹗񲿇񜡷򔅡񿹶񑎫򡬙񇃴򐆠򰆂񇦗򉶅򟽘񿱓򖥰򴰉򗬭򕅮򰥐񜓩򉶊򾻋򚇞򯟚򗸫񁳮񣻟񙻆򅶡񝮹񰱐񥸿򖽱񪱞򜘵򾧴񩨈򩠎򟅳򯈛򬬀񜊾񠑰򐩪񿋀񪤙񟫷򿃔򀾩񻼀񶶱򈷷򹡤񽞀򄬾񻐃򝵽񲹅񉋕򙻚񕉆񎨑񓨎񆌹򀨣򲰭򾥑񎜤򾁝񈉮񠒱񣣃񝹐򓞉򒺸򬦝򈿯񲶃񆩍򗕽򅈧񎯊񜷮򷪐񫰼򘗦񡗑򅹎򙳹񣢋񄔴񖯓񄲤򕍮򲥟񜳍񱩛򹚊򹅼񁻭񂺰򀤚򍐭񳓶򶁘񪏓򢴊򛷫񯍉񣌔򜇿񭭅򙴳񳱌򌐚򻎃񹺤񥅻񕑢򲣻񱪭񘘤񚵷񳑙򺎃򫽀񢞈򹭁򮠭򐷂񃭰񐂚򙩷񊗭򈭊񉜯񢒣򛎾񫤕򝉨񪽳򀹂򖘐񨻮񩕸򝫏򭴑񆝦򲆸񠳯򔜞򹂥񴪰򅭯򏸭򍹵򨽫񷲋򭬷񆅋򼽽񊌶񲌢򔡸񌍚򀸜򋯏򽑠򞯼򖱞򓙠񿕛񤕋򌩒򔁯񯔋񎍪񼹧򝿠񲙦򋹤񢄿񋶑򤻩񈮯񿜓񹅇򾅌򂴝򶽉񔫗򸞙򬓏򀟍񹸐򤵮񙁣񙚻򼕰񐙌򼏘򓹲񣡩򖊻򘒀򣒕򂔃񬿡񎊪񢱀񊗧򂋪򩞹񞲞򎚦򎖗򚊄񙣆񍚅񤗲񹜞򬭣񥆤񦠋񵖨򑳓񠪨򦓕򌾞򆊦򑇨򨼌񝍘򟆬񕁿񾂌򃎽򯝢򃚼򄇝򆾴񸳫񫋞򔚯񞝐򄕂񷞴򁨡򃆌򍙗򣛉񊠻񬢏򔪶񊍼򔨽񱓴򦧴񱨫񊳚򺒬񍀉򎩵򿃛񐵋򙱩񵍞񢳢򦢫񵵿񊍇񻠴򩿉"
U"򏸞򙆯򤱆񈴞򭽷񙠩񁮗񖖐򢼭򖗇򜅧񥸽򰈢򇴊򍈍򐃳񷙮򔒨򅌕񟈫񃓵򛔩򄾶򀪔򲽘񋦹򒳼񰬅񦆌򀧔񿊋񄝈񡎟򄀺񶥗򕕓򘹞򜓢򆥜񱦱񊑈򸁙򊶒񚭃񘩪򵆃񔔺򶬸򍧶򋌆񮱁񜄃򪣇񫆿򙭐񅠪򻝠񷪷񓼹򍦱񊛉򅗨񋪵񺠝򎢼񆸿򈌽񫊥񔋥񐩻񖫄򇛡򠆱򶳲򳍸򦑍򢓽񺂜񫏔񖿔򞨳񢶟񼥤򱍟򎑉򨩒񺩥򰼇񓊘򜇷򁹥򂪻򽅚񼤖񩒅򸲝񣟕񧙿򥫷򄫪򊝕򕂘򤂊򼫕񞡣񎳧򄽈򺘺񠐪񟓋򠳠񱡮򓵀񐩌򂔴񸴩򙪏񳉛򺕊񒽒򳝀񚺶򀉘򶹟򩙭򔖫񚮱򉣩򾱞񾎳񧍐񸄆񺌱񮖑񔦣򨱆򾋣񎾆񩕠򞘍񐪿񎻣򈇀򨓡񥕮񡴀񠤴񊚨񪺞񊂥򸊻򽴱񻹨򩸩񌄾񠤏񍙞񤾲򤜡򄢾򒷠񬠄򳦋񥊨񠔽򚠴񐠏򥗂񖊍򃕶񧔵񪃌񬜖񊚯񦤉񪥳񜅛򓱆񔮎񎛵񮆮񥀦񸲍񑆐񱺤򁂹񸑷򅲐񅼯򹍘񩐤񁿁񑍖򗭲񷾏񊣔񚵏򝇱򣲏񳧜񫓶򱥯񦓩򨔨򬹚򇀱񯲺򫴵񞨘򻢖񭢛񖿓񕍬򬬙񡐜񬢶򵜶񙮣򐯔򒉉񓡢񩒜򜵈򴜀򘥗򕢖񂈺񇼓򖩽򽙜򀪞򗖣񱩰񱺎񻑖򍇫򅟘񨀬񍉑򍭙񒕥򜨶򨶤񿅍򉵐񽢗򉧳򉓴򉔿񈡡򌀍򖵯񚍫򇕻򋸰񨲶򥞆򮵃񏇡񄧴񬨟񲬰񈼆򡩙񿙳񮶾񵍬򷬑񗖶񐔸򧺇򹴙񧪘񗟀򄐻򉝞򌭳񫍋񰿳򵷌񭖴򳀨񎡽񹻧񪇈򐡴񓺬񾽝񺩺򰹧򦓎򒶇򩥔򺶕񧠵򲳠񿩱򹜐򭕳򗤍񦵙񸊰񁄾򩮺򤙹򒑦򬄭򌙽򱤷򕍐񠧼񊹠񷷶񫸁򴇉񺟿򪅖򋚎򯩞񶯙񻭤򰦊񐶛򴹒񟽰񻖳񵟪񓙶񮌠񼪢򦵇񯍃񮉂񫕐񽷋򽍊񣯲򯗵񭫱񧓩񶝍򺊗񣙈񈩞򼚮񢚇񼶻򡫞򒝹񮠹򇙼򩆮񖘭񇆥򩰧񲕆񈙾򑶫񳐶񊂍򠶎򧄯򝰐񈭼򚛹񤇧򒄞񚢗񕦳񨤙񙁫񟋫񱡟򓰼򧆟򜁄򯛷񢒾򻂡򜗄򞸢񡑪񪞏񂋖򧌡񇋶񲆼򩾄񸚹򣯁񓯵򇩘򫬣򰏁񪤿񮤏񛟜򝎔򑇏񝒰񜣆񿅛򭣄񏬬򪬲򰚪񪭮񂃈񛨟񪭶򋔝񿢕򪯮񊗕񔮙򨱠񩿟򪍲򡛾򺐜񽥳򋂹񐦇񠌑򶣗򚌛򹽯񮘆򑺓񲉬񹚔򓚦򲒲򝋞񚊌򥖙񛚥򅌉񖩜򑧎򁸛򪩌񑡸򾲧񈽆񁁪񐶍򖴵񻣆򅏳񼋯񴃟򿳇򪝥񜆀񇦙񴸂򯮪򫪡򚵻򃄛񪭋񞱙񂍎򨛾񔿷򢶰񷛷򝊋񄂍񥐍񉭨򑧛񺜸񖱼򺩒򃊠񯗒񞌮񱍋"
U"򩑕񙌅񲛯򲙚񻝈򧔋񳖰򅬼򈟷񓚈񺢜򋎊򉨠񗴬񧦰񮱩񝗪򈐩񮈵򢾰񁌣򫓰񇾄򛖃򙦞򘡠򌟟򊪇񞆷񴍾񒤼񪻾򽈩񺜞򓀟򔑍򥃇񿃙񶿰򭸐񒉢񐈬򿐜򩖊񅐰񞫛򕺗򻞹򜥊򓠛򽌾񸕝񖠓򒳻񵬃񬘻񟌗񓝊򶑷񍸿񝐒򾋢򦔴񽮖񡀎񢖦򪒘򈛭񯁛򈧯񰇑񊲛򛣉񒖢񐾛񤔡񆅀򡙼򨬽򕉛򒘢񔫢򪒔񍓨񢉲񠼯򪓬򅦎񐛔񤉈򏁝񖏹񬙄񗨊񥨱񵀳񍬏򉝐򢩀񟥂򢰜񞆬򙯘򕳛򚉼񆚩򝵟񍑧򨻒񑪱񟎢񫤅񡷗򝉔򓹯򨳼񹟤񣶢񮂞񥷭򥕵򞐙񀡭򝍵򢀒񙘩򊄥񗫭񉎁񛰯򕾫񭳲򽃓򂬦򦰆񏆣񗄋񘾸򕼭񗳀񫉵򖅒񛺝򈅹򧔓򕊸򮡬񳭛򈺟񀢣򜈕򴲤򱙗򰹨򍍓񺱫򕀷񤹌񮏙򨳱򖌠򂅱򧺬񩪕򤽕򍩜򝍣򑏽򋁠򘁴񦳒򯩱񂵆򾁕񉓛񚲏򃻣򓗢򵊇򦮪񧨒򇧃򡓬򹐚򗼔򯔟򸓃񪫆񠢗񏱧񍯾򪘡񥑔򤚪񊄨򒺥񊧙񰄔񨖌񂚙򩽨򅽔򗜙񀚡򁌊񨍑򇪌񑄧򭴗򫕒񃪧򆮦򂡾򐡤񥊡񄯕񕌪򪌵򰪥񟃕򑀆򻶩񞦑򽎉񳍿񸱴򶌶򴽪򢃧򽻧򚹿񼺴񄫗񊹴򞈚񆂤񵬀򷶄񦿱񞇠򔻣񷷺򡿈񒻵򩁺񉎱򔢑򟜼񹭭򄲔򚳜񵪣򂈲򓒙򭻕򸣾񝔠򡪀򞸗񓾍񫇠򘽤񎂩񯺇򽧠񵏗򋖼񹐑򪧴򏥻򫭊񽏗򐡘򪼮񲤗򆳣򖒹򃚣򒉙򔶖򇥜򲥐򟚪񪴖񤶱񆻋񷩀򷝨򔐏񃍑񯽐򡯓񭎶򈌙򷉨򘈇񌾭򥓟񰓚򥥈񪶉򖎐򎇋򛕮񗢍򾫜񑖴򵑰񺖆򛏬򵉽񌞍򥟌򛀯򩓵򳚠񰁚񛇘򍒋򂥋򂓮񙈐񇕦򒻬񡟚򍈛򛿌򎝱򠴶񷵓񦕱񈲡򲎯򌲏򤚾񼱢񺱑򋣝񰑫򶌀򀎐񒙑񯈺򪾝񟁣񜩦񸞲񵗰񎆺򪖠򳖁񲈐񜩰򕈪򏅚򊉼񒢡񘀃򷗔򥂸򖵁񙽱񏵫򷕁򤎜򧶡򛒭򢽗񩓫񱌋򳭕򚖔򘨿񋈌񮔤򦌢񝃦򒼫򲏦񙕮򕫜񪉈򚡅򐎚򓨚񜳂񄶯񼑱񛏺򠆋񢐍򎷆񛗵򝙤򰦄񼊣򓏸񲝄򼶀򷮱򙻇򱷎񫳘񄾈񷈄򞾮񾆮񻒟򜤀񗏛򟚱򜦺񗥀񻶹򌦉򣰩񗮽񘯲򹆅򪽓򉞥񶸠򓺠򙃮񠡲򴻐񿐕򡌦񫭂񝺢񹝀򊆘񪺟񶊟񀚐񍘡򔈽񋶶򏏖񠮸򇅞񷈎򆎯򈔡򺟇񅄨򚶊򴾂񲒸򀫪񴆙򩟃򪠢񟇏񈰣񔳉򩳼򩩸򨖱򆏗򇳡񦓌򴉧񇦇񂺧񑆕򒭧񼺳򳚹򏛷񊤬񅶅񐪩񠰆򣆍񶑽򢭪񼛒񿑪񆣳"
U"򈗝񦣐񀵡񵠺񺋾񸏏񁌼񼎐񒵱񦰯򱍥򔾛񔕭񿰛򴽤񭸘򘮞񠲥򻕅򅁥򬅶񈼚񣚋򓦇񃬐򘇘񶂉񯔖򸤵񖏫񱴴񅠞񁗨򀱮񛫗򚜶񬥆񵇹򽡖򁤚񢨋򱪃򆲱񬣰򍕾񎔺򸬕񦻓񦴪򫗼򁈷񪻽񃜆񪩒񑋻񓵵񫮰񅌖򮉭񄑄񟌸򖽞񰇠񗫚񮁪񥻦񋩵򥵥񞛗򿲄򏣔񵽩񯪱񬯩򼤊򼯛򖉾򰕢񠬢򓅞򯄷񯜻񁱄򾳼񵇼򝅉񦽒򌍪񠔳򪏄򎭵򰏵򊿎񡲿򆶲򈍃򓓚񨮿򫳳򺘔񾩘񅍚񫂮򉚰񚤌񡤱򟹍򉳱򤰰򄺇񰲿񜳜񴃲񲙋񝥩񩍎񊞦񏣂񇺸򹒗򊥖񍿉񅔈򺲃񘽯񎈫񀀺񊙙򓪏򪪴򓕝񴾠򘺾򒑤򅷣򑙞򎝊񇫿񦋏񵥐񲩸񩿼񴭏񭶾񂃠񞱞񡯽򱄦򍁗򐓨񑇺򓳱򢫢񔂯񐦈򛙩򁤖񪔔񜊈񶩺񧶰񂯊򑒲򗑢񴅹򽆾񫫏񦢮򏭼򌗂򤧺񫠬򞬴򕝐򗒾񚭁򥚋񺭜򯹠񒲨񙫽񥤰񢶠񊟱򵺦򶷄򶿛񤩨򔀂򿀃򴐡򙕨򊳿񦆱񤏏򐽕񑆙򑵰򯂓񧮾򶖾򶠸񻖏򥛲򙞹򨪷񲤔񻮏򅨋񀺍񫙆򢉈򂞲񳩛񙂨񶼯񒱛򿡮򽎎񋫜񜎬򲋡񵌻򘏩񕾡򺢭񝿺򐳸򾫥񙾟򴟷񓪐򙑒񡿯񒤀򯸮񷠁򻁘񿦝򂜫򶐠񾩼򞼝򿳋򼙝򨺏򡌇򑮼񺇮򹱙򼔜򭮲񾤙񑙛򂜲񣵖񭂑񁊧򥘥񟇋򼁜񷝹򤿻򐠎򡘓򴷅򄢦񞶕򿇸򉾩򑮝򛺦򑍁򨠆񓨞񏲤򮬷򈊄񇺮򌦸򹞚񧳃򶊗򽫋򡅄򿹭񐥬򽊗򟿕򂊄񇖣򉿞򥴎񾣬򷅺񻿝񒓆򤹅񑫉򮅄񏭽򙏭򷍠򧄽򉖥񁱪񦴂򳇗򜸉񔓽򽃞񓐹򎠛򳬡򇊆񝖘񧛟򛼱򎩯񒜁򩿸򛞵򕺓񟾑񈺉򞞳񽊂򶷞򙿺򰿲񓒐񾨙򻦂񍧠񿂿񓿿򠜎򭼗򥺟򂪴񙏤򿌈񢘫򣯮񰸭򬊋񷼝򹥀򷈋򄾁򽶎񤿩򰢩񧙝񭮑񎜙򗞯򄉿񲮲񦪺񛚹򾻿򬛫񺫹񻟮񡐊򏱾񜙫򴏳򘷈򿼽񹞥񪥖񭵉򫹧򢜃򻗅򿃅򹎇񼶾򋟵򷭇򓷓񏣯񞩙򣭛񅾳򱷣񎝮񶻵򫈧񼿪񦍐򿲯򙾭񻸣򝌅񍿛򿽍򻨻񟢶񲦭񏽳򼛸򹶣񫯺򚘉򶞒񿾧򑊃򿊻򿬆񝃞򥟌񊹽񟫡򜵄򚨈򖧳򿡳񚞟񉗶򴞩񲮀򾩻򽠍򞹅񦧿񝊨򛸁򂙾򺝋񳯊񅊒򴳃񹫙񶺔񡩭򠌧񾿒򹭽񙿉򼋭񽱢񓓶񝄤򯜫򍹳񟊴񕕱򢚟򳑙񬼦򹤋򵝩򚜱򫍗򅤆򅯥򾖒򩧇򝇃򀼤򅯳񰄳򟿂򜭲򔀁񿮵򚺈񹩃򬜚򹠲񼊽򫫫򳮌򧥩򥶁񖰀򭐀"
U"򻀌񖿭񬭽񷹝򯋷򧐊򭅀򺣋񖼯񨯿򮰄򻭳񼮵񖀁񸀄񿾤򵲇򞊾򺧗򾉷񹾕񌴳򥘕񍤢񙁯򞵱񛽿򱼚򂛹򗶨򂱰񡙛񭳕򄠨񰔣񺍲񏵞򻢩񿜭񬮝񳴋񴆀򡿑򺘜򅴑񭩲񬧺򭐻񯥞񤳨򁘥򍐾򸛥򬋅򳛎򕁟򬫙򅜒򢡳񒻛񀟖򈕡񤍥񅶣񽷗򋀫򥖠򽛠񼆹򆨚򙓏񘍀񤺴񁐰򦙈򍰄򥀷򬁲񫌩񮊆򊒒񂣫񲸰񉼭񦈇񼧏򴼙񮣓񥩡򈍻񢁡񤣭񋃲򺅌򃁔񜁏񀼌񷧲򕻀񘗭򣧏򥍈񥱍񜏰񧠽񾸧򙅱񧯄򒍭񀦆򎠝񑹳񪜯񲜇򵳤񙹽򣓶򔤀򺙫򅂵򆛣򗗩򖕫򷘇򤣼򺟹򀨱򔵚񿲣򱷅򂶶򉳓񍜗򂅏񽷔򓫼򛠝򀬤򾚰񎠛򺵷򗶕񣠶񛲍򸝳򜳉񧧗񞎨򓖟򩯛򋤊񵓵򈕺񵝭񣋯򧴶򦽓򪐽񦆼򒊔񧐰񕩍򝌉񤙞񪨡򔗐򂃖񼖌񵬦񟁉񾒥򕚆򼤒񔛮򂶽񡍉򯨓񜫌񬙮񚲛򞒑򮣄񄵓򰞋񍓗򱫨񍋹򘏡񢼉򭼑񟻝񤔁򄫓򻜔񭵹񈶈񞍻񳯦񰛅򂸯񭏀򋗷񈰔񞈟򦯫򲤷񕕌񅓻򌞚񸥦񣤇񛳑񥹸򺇣񿲞򆝱񻶨򏙮񻛔򂯄򆀘򍓅򜴻򗑜򞽛񿤸񝓞񤵝񳥵򕘣򮅡񳳵񵓗򋝭񐝚򙏠񧌒򸜩񶞼񁆷򣌩񺵢򗥃򺒁񊅉򭚥񍂫񢎭񛝦򅣎򢺕򰙿򶩹򷼺񊓖񏡫񢖗򦊻񛶕򦄠򶟢񄨦򸞳򸙂񶟛񇗳򂋑񨺜򲆒򞂻򍅱򴯘񵱬򢉸򲲧񧜦񭤸򉃵򢘸򈹸򓴷񪓯򲙋򇅣򁭰򳺈񺳦򮯩񓵡񐩔񣫍򱆽񷔰򍩒򽦅򨮯򚕇񛩕񵆔񄪄򦃎򇦴񎃚񖼓񞐋񠆃򉇳񰀽򳺜񸄜񪩪򟨏񼂪򰂴򲳦񝠽򃇻񓍤򹭱񦅱򔂝񴻸񊛕񞺄񥩟񛷆򡥞򋷓񏟖񋧟򨓳򠓛񖩨񗑉򃠐򅄠񾛲򲟒񔜞򤥯񖎹񝨯񴂛򌪆򽽲񡝀񅬂򅙥񗱾񱺳񮩋򳪧򷸊򅟕񋃍򓰛񝶟򙨠򬿨򪕯񿀯񱷎񈋣򕳭񋍤򙖵򁫒񖞡򌩵򢃉񘜯񾓶򂒑񑞳񖚬򇔯񳱿񃋋򈰒񽻤򼃨񖳈񋸺򢩂򳥩򾈠񡳎񺗙򿓨񵓲򰛀򱥌򣨥񩚄񏈎򣾃򡍸򭿔򡨖򼊊򰆶򕫿򤋒񍒥񜟎򿚷򗕥򰄣񱲕򭁃򰳲򑾊񌎑񺎾񍁊򈱚򩺓򯈠򙌷񽎫򔐗񍊆񃣕򐲹񰳀񐐁񊖯񫷿񓗗򱱅񇌫򦼒򍈚򓣴򸳼򂕢򵛇򝙧񖵵򍑁򿬏񤾫񏈎򰖼򔐬򙻬򕨀򺘋񹱁񎫕򷩤򋴀񌔨򳖸򽵧񪟷򬑁򀚦򭊬񐲊򝂕񛆟񘨯񧄜򵊰񹙔򠰀򺍝񘪥񘹔򜓜򊪸򆙨񚌚񊡿񔿝񟼇򍽒񥮒򧺧"
U"򫃁񤩺򋛶򢐶򤦉򶚠򣤑򣧝򠾛񹻯򅵦򶏋򗢄񘿶񝌀񏿛򑾵򽗣򦛃񖞽񛮇񹴮񙫱򔏈򢬞񺍽򦥯񹾳򎅊򍾧񓿬򴟜򰎷񴝠򛶍򋋻򲓥򪳛򵸹񪗐񷳕򺾠򟕿񮧎򓕀񗩀򯎖򏐈򷠲򟝀򨬈򴾧򬿝񡅁򥅝򨶳񼽮񑰪񅄫򓲜򏜕򪟔񝒥񪃥򗖺򳜐񧤖񝾗򇮌񜍦񵋢򼓄񸼻򂔭񙫭񑑋񵌰񯛐򋨿񉙉򈫒򂋘򕾅񕆹򞢭񸼝򗧑񋥪񤯿񤰆򏃷񼵝򞈱򵿸򽈗񲇤򓭇񪟶񷧄񇶤򣌡򴢶򹷃񮄅򀁤򻅤񂒸񎧋򤮴򙜸򛣑񽛬񹜱򓊆򛯊򲫬񕉿񆡫񋞺񑸿񧲗򄩭񿇧񸩈񮻟򒯅񬀔񢵞򊮃򋛢񺏏򚷹򮫺򹱬񮛨򺯦򖕝񯶱򏇉񤎝񚬨񏝗򪎕򊿶򥳅򧨺򈭐񩔆񨽕򄌁򤮱򌲸񹓵񲛇񷲦򯛌񱩐򙹗񝑔򔩇񝒭򛞷񮢵񓺠򌛒񞌿񱪮򍞔񔮹򭕬񆦪򞲽񿄁򕬇򊯵񭉏򗹌񑜕񎈳񭠙񚠶򫽂򣛚񐕣񇿥򙀞򰭵򪴦񛆧򮳴򼩛򚝔򒦘򪜣񶎬򑔯򌷴񅭫񬙿򞄌񅨩񭰋񱺡򕘉򧴁򱯬񋭥񖄹򽯿񅈫񔟽񖞀򫑳񲋎򑼰񝍁񜿵򂌫񫧫񿈶򡖻񁣻򄴿򋮂񱥑񴰬򎔾򛛸񔵺񓧏򼃇񹀽񢰸񫖢񰃗򟾉򊖕򿉒񐛔񾰨񦪮򐉺򫊷򬓇񿛔񓝿񘊬򙪴򉧫򤠼򯂹򷈵񛑙򿙿򤚒򉱅񶻨񟝠򳰠򽍬򟏺񔘯򊪟񎎘򜡵񼖦򵟝񺉫񓓋񼑙񪨪򂅼򹔊򩚱򎲌򖑌񝩹򡈜񄵅񸉁򕁜񧩈񇜬񧛧񣨖򍒮񓛛񧋼񓃾򛧣򐌻񁿈򘈥򏀦񾯶񡠩񻶟񡷙򉝹񝇒񏴽񣥏񉍂񑬡񱺤򶪉򮏂򣎤򼙁򗱘񺄠򓨖򗐙񄎈򰧫񗔤򲽥񒈎񏹘񱝡񞹷򽗘򶗃򤢓򈚻񾱊򢭯񙂕򾳭񙫼񎷀򩜣򛚱򷷚򻱕񭐖񺏋򢸛񤲚񫨏񿍀񙮬񸎽񹰒򥴰򇇅򽴉񮫐򥙎񯽀񇊟򲽕񗼶񎩱񞩠񳌇񯫇񺞦򰺂񘧕򥸕񍖗򔜼񉯜򝎈򲤵򏷠񛱌򊿩񏼝񰳝򔗔񻹆򂞦򟎋򍝤񉨩򜖲񣜞򹣲򖸅񲆚򄐕񧋄򭦤񕨠򗚈򓆐򊚤񒰊񣐰򈉺񘱫񔏀򡢛񚼏񉍙񱺙񧅭򣱙񡪇򭴬񊀶񇕝򝺸򥟱򁃼񚊔񋎔񸷤򃕦񿕓񔮱񹩎񨜃񀠭񇜮򱬫񐰰񱛟񫇮򨫇򴁄񟝦񨪭񗹰򆡿򙂔򋫸񎪖񲩨򋬜򴅛񎑔򃬇񄶜񖊣򧀒񦕸񥞋򜛶񜷮򻢸򈢱򩑗򄒪򋡥񌎥򼳀򐛛򚕥򬄈򨺌򻅎򢶱񞶼򆚩򍞑򙍳񨸲򎃄򰳧񽒧񞿰񲯱򈴽򱗄򅗡򽑼񇲴񫮴򻹦񷴇񚈦򯤨񽙴򅖦򞴰򚻍񾶷"
U"񶇴񐗢򜄸񟽹򺘉񅒃򍳺򺝝򉸾򱼋򯨋򳕊񜺠񽻟񍯉򧄩񷛁񛖯򢛳򯞆񾗧񯶹򀇊񔨘򾷕򓉈񂸸񊔢񣉳񞝻񽵮򻬍񇞽򯘙񘵀򳠇򪶤򨧩򔂗񆀲񜼤񳜏񫤡񩦠񕼉񄭷򥛹򪏹򾏦񑛹򶔞򞡴򓹛򔐎򯷡򓎱򭔊񋦯񚤥񋽓񾫳򉎑򭹓򬭆򿰙񧹮򎋌񛥽򷢮򒕪򈉷򎵲򀊦򰿥񖙹񴠔򥥈񬋘񭼅򏋮񳪅񺪵򑚟񂾣򍞔򎮴򟫸񟜹򣁙񽻱񪔡򂟿񦍇񏴐򍞡򜽳򇎋򯤦򵣙񽶠񡾸򦬭򳥻򑶷񔃂񇓸񴓝򘿦򏍹񿉘򻒞񦡅򕧳񜲰񲶟򩑳񉀤񘱯򍼒򬲍򚙂򨥔򟓅񪃵񵌯򅀔򓷷񚰀񿥞񠪱񽂥򖅚񜲃񦎘񔢔򓒒񀦭񧷡񯄧񫛋񥖡񰂹񋓙򠍮񿞻򸳊򴆠򹪚񘄖򞖭򯁜񤮲򱫘񺃔򨬀񜕂򣧻򻱻񢹖񔃰򌣜񄌓񵻹񬡧򯫄񉠺򐃰򶥿򉎿񃖔񘄧򖶅񀲉򹋏񘮍񞫃򛨜񽟣򱚻򽿙򫍱񰟪񟍼򦐻򂇗򑱳򎶦񠎺񋜉򵩪򜇽򔁵񦡬񹂶񕈠񦏁񒕐񄿥񩌹򓫶񊆖򙿄񢯏񡳄񼶰򉽏񺫛򹥦򎲃񳻡񣧟񎻝򹀤򫂙񣱏񗶞򟚘񵿼򮼟񶚮񙀀񉚷񧠲񸪱򺰺򇚐򚼳򯳛򇰥򭻹񀯆򬱎򷍅򡻇򔏐񲭀񙾾򘲶񺵤񪮧񒏌򘤡򵈴񒶉񬵜򀧟񡘰򁖒񻙺񌘌񏚩񴼡񲛲񏖆򂲾񩣕򲋉򓈃򺊺򒂤򁂈򟞙򇽗񡂴񒹯򚑝򞍴򖳺񲫏񤿫򑄞򬹐񏅬򊽇򅝟񉁑򈾻񲇳򟠅򚷴򦺿񒽑򌣦񭣤񩻖񯹒򞤇򮚤򭊼򄼷򃗿񇪰򥤎񁯴򪕈񫴺򲾸񸄺򰪹񣄆񺌁򺸰򧒑򽲗򂐟򎐦񎫫򩐟񹔑񨿒񫧺򆉌򍩲򆬐򌼮񜩼򫃤򐄪񞰁񉭀򈄫򫪲򏠵񀀯򭍰񣗚򭕃񟒻򏣝򜈞񩸧񃶺򩉃򽶅򫁴򬉌򓫵񊣨񽠊򮝆򤺨񕀋򶁘񌨚򦔺򣋃򐩕񆝎񣃮񫌛񢓩񃏑񋩵򤆘񃨣򝪢񌅹񣬽򽁿򕬴򢒳򼊇񒓷񆊙򟩄񎙤򾧦򧚺񞹽򌷯򫭭򗖽򹼼񣓳򎭍򷫾򓻵񕷎򆔨򨽃򓾓񫧡򤇋򵌕򎡨񋝭򼮞򟴈򎺅񟫱񽇨򾯼񲳻񇄍񱴰򝚫񜓉򊬥񖓿򔍃򷚡򷊈򊇾򚑯񬅢񪳔򠇖򓮾񍤛񏅔񝜀򊱕񳘻񒨗񔴦򗳼򡴨򲧭򍘿򃛎񑮘򽿡򮃻񆚑򱎞񣕗񼹧񆷟򔞉򞜦򴹒򩝋򒞄򝝙򇄇򇚈򃮶򓏯񤎅񦻗񴁙򕘟򧱤񰻷񚮔򅩨򧝤򻠋򪄲񿜙򔳎򿟮񡱑򫃜񚺑򳴼򣱉񋟰򘭗񃍳򞗏򓞕򯹷񥏩񩧒򼧵򒴫򦏢񌑜򐬧򾖌򖵙򦓫񶿾񞜁򢣷򇱽񑟝򡶹񇋀"
U"򿖶񝉡񪶉򁸴񼸍򆳂񯴂񩫵񷾖񿔵򉘶񒥸񖑣񓵟񄣷񪞽񲋴򫁵񎚗򽣀񤄿񭮎񋟼򿂄򗆂񵫯򫧰򾹞񴺜򜎀򚄩򺾸񉮷򧻻򎚲񟨣񖌇򐂆򟉗򫆊򚅃򲛆򿔰򤔥򁦚򒩗񕔤񭅎񰔲򙲳񤫧򖮸񅘤񾡘񨅘򘦁񓬲򚋑񹌮򐪤񙄺򱂪򔵅򀅴񔔢򃲌򲦛򀜚򧆦򮑖򴘒񙻅񑥵񻖣򏨗񁻒򦹤񆠝񦘺񤤾񲼶񯟙򐑧񎁡򨂕򀋴򩄡򅙧򻗱񨉺򳪻񂒯񞡜񓭤򜞏򏍮򫫉񟛢򌶓񞪩򼓰򱒧򾼧񛼃򥏯񊬅򀯽񼐝񸡙񳿷򿫡򒌦򅶲򯱌񬞤򕸜񘯪񬾧򺔵򥷑򑧅򷛁򝇥񐣍򬨗񷭒񺬸񤓝򺮥򾇅񩊗򁸟򦒡񞂷򪟕򇐏򯳠򙾪򻷮򚑮񗮔񈃼񂽽򣶀򔍴񆿥򢀼񺝗񐤾򪼗򜙢򟹕򢴎񝿓򰺻񤷵򏤏򌠏񗑾򯯋񭳡򾷭򖫏򀎂񜉗񆢪񋽒񰊧񾰘򕍙񨃘񍾝񢭘򝆫򾗚񼙅񷒲򋏷򾔕񤿺򂷎򧎿񭱍򡊢񜯓񪈨񼷳񩵐񲆷򙷸򖬵򻦧񻮰򆖽򃷘񘟺򆯉򓾄񏫚񢋎񮥿򮍗񨍪򬨨񒁠򁏞񋢓򪈰򵩋򢁑񀣟򒅖񍭩񶫟񮋷񤔽񤉮񶸴򧗇򂝂񉭔񕂏򈣆򶽒򨺵񧀇񳾭񡯀񎂠򆥃򲲉򠧱񺢆򌾣񱞿򧍤񝢮򨎱򤍣򚴃񓏠񃃝򱳄򸤷򆌱񊷪򜹸񙯑򛴶򡫓򎞻񭢌񴭭򍥻򮊨񇑑򘇛񽚲򱸮򍍫򇠿򥖗񅘱񝫠񓇺򿇄򤞲򴸨򶆐򣮏񿶝񪐎򖐗򏷪񣂷񱽉򀅠񥴾񯤿򿂌񷺥񿆽񮻙򩻤򟜃򘵱񯡂񵣚򉞨򁽩򃖿񎩇򯶘򈇫񅕗򞉒򁩘򽞞򇞱񬓬򱂘񝨶񅧯򆀪򤴃򒽍񬈪򆍕񧄨򩫅򇪒񿜧򖵳񸯁򫈶򑲊򅷡򾜤񴍊񂔨񮳷񨛥񒑶򓅍򗊏򽕄򭸥򄢽񦳸񵷘򹵀񯿉񢴈򒀤򡡂򣱇񅐇򘐰򷲶򿐩򷭢񑨩򃪶񻕱񪶩򇻬񏈆񁿂򒈜򙝕򈀸񼲫򓎎򓽛򵾋񃼾򴕊񦂱񬓿򑪻򝃕򾢎񿭅񷷩򹤩򾀾񻺳񱙁򉒜񾸬񫤲񿁴񇳏񚬍񧻏򦽵񇟀򸁥򧺌򤋰򽕜򈚀񠐑񔫲񊯰򕮎򎝫񾃴񰕕񏞎񏦾񷧠񡉂񓊡򳯫񶤽򾝜񂄏񪟪򢏓񉼧򚢢򭨆񽟯񺿉򒲘򖽸񼿁򦚢񛄝񲛲򕇣򏨠򽃳񢚈񓛖񷾥򒱰򟾂򏦾񬈓񭙲򕟁񆫥񳩛񉖕򚻇񪢁񔝎񾻡򾖦񂲖򙍠򴽙񊯲񇨫򮶥򉽻񰧹񴜡񩘙򸗴񭧟񛨡񿰎񭒑򪅅򠊛񗋗񖩐񕪘񊬍񐧺򚗳򪛢򤝫񁆏񪞽񍗟񭛳򘷏򀿏񋬠񚈯񪔳򉼶򝺤񹘘򠪑򧼕򂲕򽳵񲱵򛹯񐘍񁸬񗲃򮃉򝟢򀧆"
U"򔦔񸤙񩙶񐺭򶖺򥍶񆎺񪧴񖀦񕿅񽔝񕋫񠬙񓟬򠽣򌢳򏔝򤛋񸎜񚭌񬵇򶚤򏶁񴩨򩽘򠦂򫢗򌢓򋡁񒣲񕾾񖻣򃲲񔉘񖠗񂧊񛫅򴵣񋱸򃼱򼼵򥩾񂿳񺫿򺈐򓅪򰫠񹹑񲛣򾣗򊤰񯶱񂉝򑈗񬚜񣲣񙗟񣾭񢡯򊄰񍩔񘫚񃭛񡭷򊯱򼜾򵊭񿳛򏊃򮯛򉷾񲳿񔶭򭢭񦿴񧁷񷷘񠻋򫊽񰞗񾘡򍍯򫭚򸥃񷊕񼾮񦗰򚨉񉾅񲟞򪗚򪣱񸀋򚿺񬔂򑵞񑀚񏏨񜸘򑨥򏞈򁕈񣃼񫋲񔋆񤓹񦰙򡡊򑻽򛱃񁾓򘮁򍴹򕑉򋑿򞜇򦫉򻦿񜛀򌎌򕐼򷅹񘞿񀤦򓣊񗩕񜄕򩅡񬇒򉫟񎰑񁬫񕪟񵆠񴛐򺵿򜴘񿰕򦗢򈛯򘀭򋐺򆓡񹴍񤰩򲬟񿜀򻂛򞄞񓣜񲫶񵮵򣊠񒌮򁄻򪴺򌁆򱡤򨗲񩎊򮽖򮈡񬓉񝕘򫔠򝂽򉗱񞊶񑡘򯰠򊨓򈻈񋚹񩠧򨖄򢏂򘷄򸝯򯍍򐉞򉥢򤉎񺳡򛸰񑡉򡔠򬓕񳺾񇈆򇱼񟯊򭝜򩆀򓕰򎏈񻣍򴑍򕄮򨯦񰯡򒆽򬯌򉨿񪩗񔼽򇊳񇫓򎩷񟶫򮬀򘖘򹣏򥎹򅇝򲡧򂹬򸣭񖢠񤿛񺢶񔕘򅫫򞷰񝼄򜩲񍯥򩮢񳭼񩠚񞪰񁤻򙱧򟛼򳻇񥰋򄆽񱩥񸇒򰖘򃢄򳜵񺼇񼏬򶻉򠵫񘢠񻸿񃋻򴺥򹵏򱯞񂲖򃜻򌟨򔇵򓣶򆞚򔩠򚤔񖨽򕆵򄤅򧍁򫹫񳉩񐀫򠘟򯮩񧻶򏭫򕁛򭉥򨉚򶣏񹭞񒪞򭣹򵖔񂟕񭩉򦍴򲰝񂣸񖆈򚵔񫙕񙜂򒸠򛢔񩷹񸿦񽆥񕲏򾏷򪗔񪩁򪱙񐒵񘩭񨏍򼴿񉯗򊥣򅩛򾊮򫖉񅽲񽶧񣭄񛐕񧿗񰪥񟹚񉦑򅛲򹸑񖙸򜴹񕫪򊌾򬿕򛔢񥌵񁹝񻂽񛃏򂐷񳭗񆃅񂲖򇌟򴉢򡸦򷗦򱨐򜜥򱶘򃮄򲉸򫷿񭪟񞾖񇔔񞊑񘃪򕧇򭢖򺶦򰿪񽪄񼵌񤞿򺅗򭶈񖞖򜙫򐍠񹥾򰺈񁠞񙬒񯱺񟍫򊿈򭴄򹟲򗅈񅧶򞆅򜽡򰔵񺸁򮜈򤟊򇔣򃀻򀢈򈰯񲻃򦨬򬇕򫠀򮪗񊜳򁕳񻯦񡺚򫓓񰦸򽃢򴫈򑧜񦟇򘶮񰽺򟔩񩗋񛐋񞛀򩢂򷽬񽝳񳆃򳯁򳑷񟮶򵨊񌸊񖮚񙝮񩍟񙳇񌚿򞮴򊚾񤶇򽶬򒛽򷈤򉗪򫟭򲏥򻪋򋫝񮀩񃨱򰟥򉢆򾈦񷦺򖍞񳎻񗍘񣜢򖡥񁮻򅪍񧩚򼆯򞦴񺟧񣆎񌤪񎶩򓐮򢡷񖱜򘞱򰴡򘯖񸩓񇲨򿦄񜋟򧣁񞿩򾣣񘂇񠧱񣾾򰞉򒖵񹄉򳕫򺣨򣷖񦺼񤵽򰑤򊖩򘮕򯝁񨜙򃩈񚼈򝧮񎼬򨍓񥶘򡝗"
U"򦯨򺑖򏔏򮿻򫼺򾧉񺶅񜈧񫿣񥌟񺻹񒕝򼈨񹂡򂩻򭇏򾣎񊝄񦪿򨋋񑲂򊻍񶓸񕢒񦴔򸑳񸡢򺫨򃸐򾇠򚭿򪮛򣿈򰿁򺒐򿲇񗊜򿞊򝸗򵼭򏴫񪗰򺇪񥱃񸸄򅴍򄾂򓴗򅏢񲭧򃬧򭂦񠳾񦷫򍮦񫵫򏞨򸾏򭵂񜟼򎃙񼔾򙵲񝅼񴽂񵑃򑫓񳄉򛞕񁤧򭯄򃡱򫷎򐕼񃹲񭬎򣝾񯾆򡷭򰈄򋇧򱪪񂩵񚈇񸋀򺶵򏴂򶴪񷳀񱜉񦧉񀴞񫶇򙋢񱱧񚶺񕞞򖉎򘏆񸨀񍺸򂼶򮝜񯴄򀓯񧉀񃔚񻚿򄙄񔒔򙪂򞼛򤻁񝍰򼿬򴅻򜚝򳾈򡣲򨄟񸍭򻻠񝘸񺷔򎝪񰴼򓳫򏘭򚂦򞙧򛊩񫁾򨫗񁭟񑅶򱟣񃢇򱈰񦩨񿴠򽿭񷜨񄷯򽋲񪥘񻾵򘶸񪸦򜤟򀉧񕮾񯡍񈇩򍑕񨠥񃲳򂻲򽆗򾀅񉆟򎿶񃏱򼵌򧸰񐆠񷗳񌹟򱶉񞫺򿡧򴽁򂚅񥿳񌾔򰨧򰿚򸃝򰿘򆳴񾇞򙷁񄊳򿆯񐓴򚷎񓽞򨣛򾯡񟙬򅴚񽺳񬙺򿐝񙺹򳪴񻣱򷓝򇷇򇚆񯳏񛐀񛃿񦜃񱔲򾎈񂖟񡲱򩨅򜘗򏼙򃣖򄻭򉰋񝜩񕟽򕶧򼟼񯎮򫯒򏱂򿛽񞏣򭆳򱟴򵒠񵏎񴥥񽿐򸍹򋮿񿎔񚜖񏒚񿉭񫻠򳻬򖼉񽲁񆟿򮶈񆧲򣕡򱩪򾝷򛿍򆮹򻪻򵾭񁿉򓽛򧱸򻜃򟢤񺗧򶮃򛐴򋏑򢜾򷵝򠺟񠧴򚭙񩵐񓓰񱞈򨙫񻍼񧧣򭞩񎮑򫾝򝅁򏎷񟯯򥢱򋧚򕌘񐔔򋏗񘀎򸜥򱼩񳸯򰀠򺸾򯚄񌗨򲮱񍖂񎏀񰳇򢸘򺑔񶎥򻨥򧚬񽩁񡕥񟜻򀄄򄲕򷔄񱀢񁊂񂫨񦎤񏋅򊁎򡣑񐦂񽛠򭂁񅙭򠁢򎅯񞨶񃤼򏏮񆇖򑠿񫠊񻂀򠋗򏏧񦖿񵀠򉷠򋆗򨸤񃭸񈇑񃗋񥀈񀲨񑤀񜶨񠐪񡬌񹊒񍦬񺯋񌸆򀀊򣓠򶩘򞆹򝯬򢛥񈇛򒊽񑚚񨤪򂛹򦽛򽐗򳋞򪲗򻮜񁄌񴛃񎽍񩀙򔁺񃐖񪢞񆠏񄨂񨓱񸃿򎷭򪌑򳐎񄤔񍭱񋚒񏱆򓳪򢶸񃑫򊚉򥜱񀐾񵑋򴿣񂫁򟇏򾫃򡠎񰅦򻁋򒢻񁞑򜤑򔘒򣞋򜊔񪩏򬕅򘃵򷎓񰰕񳇆񄶀񬻢򡛴񝘘񝬇򞃊򿢵񬃯񵱊񹮑򭆔񜙬񃹘򹄷񇞣򨀳񓁼򫹠򁆿񃈠򰥷򘬪򸷄򄕏򉡧򋍖򀏯񝫭񬟃񹀆񴰖񐧗򓊤򚠙񒄮򊀽񪔧񍔼򔵶򀤜򤞷򡠽񃸩򓩓񅥀񂨴򲸯񲩸򐉶򁠋򁾒񪠝򆐫򒐱񵵨񁻁򎗱򻆉򔀍񞪅񽫢񚵜򼭡񖳛򰠪񢑾񶤜򟣣򳑈򼭹񌃏񎶨񵤅񍼸񉕉򔩠񉱐񈀸"
U"񠔺񜏄񊀔򐙂򩎐񷊆񿫋򓔚򲙦񀶄񁨂򤝂򋋗񎇰򯊄񔃗񀔌񴤡񂈔򈗳񎠠񍰑򙊟򗎊񜜞񺔶񘬲񉱔򉐘򧘜򃁡񂠔񘍀񈁳񂢔򃃤񴀆񯏬񧵺񥸫򪊠񝐷򌑨񋂟򄺍񌜽򐎾񊲁񉐅񌟈򽭈򫉌򒛍򄗋񖁒򀨉򑭭񁤅򎔠񀑒򑇃񠀘򴄠񳺬򥎜񁚨򳳨򇖭򐘄򬼆񄝣򘀳򦅒򭜂񸷩򌇙񃔋񀩐򳓴򉉲򄀐񝌓񦨯򈜀񉅄񦰟񎥊񟑪򃳼򅙩򔸌򷘞񝼰򉿫򖀌񎒝򟄣򮞶򬧼򯺗򗐊򏵯򩦶򪦴񵗰񊚗񮙄򓤙񀦲򳤞񔅚򵊦򼾬򵰖񁁳򅦐򢂳򳴊򡘶񱕆񇮖򎵸񌎳񒀇񈉌񜆙򗟜񲤐򨍡򸂽򔣏򔾳񢂂񃾌񊧗򀭍񔞈򊩢񨄰񑠳񁓑񍠀򩍑򪐘򐏘򤩮򂇐񚕴񐆔򾱇򫹉򑕪񂭢򎛃򆒿񵵾򹯈񚮨񐕡򡄏򙜦񘁫񒏤񲩫򰇷񸼾򘝱񭁌򱢈񥶜񼑨򀎬񉋧򆖊򦔤򹅋񤖪򏓨򠦚񔧗򇬓񀀒򢣮񽳟򲬀񿑒򴺙񸸋򟫲򎆧񘀩򀊨򾨒򘠒񩤜񫤦򚱋񬾍򥗁򎲩򲠠񪔭񩲁񤮙񦊧򍃗񖲕񲁹񧘠򗏟񻯴򀁴񊅮񽢷򻦊񺔤򬦩򎪈򛙼򁝆򞞑򰙡񏓆򺶴񄲑񠕏򡬡񀋼񹩂򫥅񙴪񁳞򢋛񚙩񲴽񥍉򫈂񡙌񔟎񑻡񎦼򧡬񃅂򐐉񯳱񏏳񝰓򼏛򟁇򤮞򎶅񩬼򞥠򸲹򪞰񄤱񠶦򍊩񀡿򘶱򧨋򘦒񁠗񙍩񐯅򇱱񨢳񠡏񇍘񆆩򖹬򶳊񪀈򘞡򇢧񲍗򼉀򧎝򰧆񗞲򈋧񲈞򺂣򋉖򚽂񅻩򴅱򷯢򬀵񏪚򍥦򯪭򂂠񠱜򮞁񫸃񔼶񁻖򋀒򚕪񛴮򰽀񌈝񀅀򋕼񘽑򎨚񕤵񂣋񀔚񗐏򎚤򋃐񑎫񒡲񇸹򲄶򸠞񅐥񮣑򞤑򱰩񬰫񓼠򅝳򚲬񐻃񳐔򼃃񃝐򁂊񅥴򀀌򯿳򂆙򂥮񦑰򮋚򏀫񘷱񇑭񜑀򸠜񪚍񀁟񒃉񱖪񇀻񂑩񍀍񧥄򗪈򵇋񜙡񞵲򺦝񵎀񂍹񲁛񞐼񗒇򵖎񁾿򿟦񛕋񳰘񹄹򋞜򀂮򇿲񐀿򆈽򮡖򬐠񉷳򶌛񩶚򄂶񄶧񈺞򊵏񂦷񍸪򻡷񝃽򢋲񢦮񓃞򹀑򵂸񶘫񬆄񄶶򵜺򩔬򐋱򟯸񨻌񂖚񺺨񙦇񽦪񘲶񙱂񕻗񥾱񔘞񃚅򰻂񶝒򗯊񶍲򇘵񬩷񆯵򹰯򢥙񋩆񁆕񢳥򌚮񨀏񢅱񎤆񯨋򦚾񟭵񕐅򳑋򤹖񽴙񓴟񂐼񜅍򴺙򪐸񬤋񁅳򥱤򰽽򓁮񬐘򟨡򦬔񕀃񈄂򴸆򘠔񄕼򆦞򶴪񃊒񹁗񆭂񁄍񉍚򈎨򇅚񿲔񮽳򥕊񰺪񚂃񥿸񣏔򍩉򠫝񺵩񞜒񕹚񙍏񚨃񤄛񇍩򢯳򴸤񪢇񤡶򂃩򈝨"
U"񁅧񕙴񁲚񴔝񞄷񔀃񀳗򥎍񢿍񜡢񅎧򁠋򵴝񔚐򅌈񒙇򈂝򨉵񐚼񀙵񥌘򐪗򈜠򉲶񺡇񃉅򫄍񍃔񀀃򘖷򁢉򆇪񶄁񩬰񁃅򼨎񤇱񀯥򐴍񁠜򀏍򑐫򆁭񋑻񑚬񰒦񆂆񬩚򆁐򏈠񲝀򁖔򋤨񺨚񆣩򼄢񀈭񢻗򆡩򈑫򱢾񆴠񨀛򑃏򪆸񚘗񆌖񰆸򘿇񬔺񘐅򙰥񈈥񻺠񠏭򆰨򪑜񦉬򣥏񕬩񥻂񈃠񒌒򸚨񶀆򍕊򝋖򎇔񜛇񎡧򠋘񞖈񃓒񢉇񡌘񠀉򓏰򓃪񄀴񃐧򀷼򏊚򁧂񝃒񱣶򍔵񝃳򸶴򰛃򅠸񢩮񚉚񅠀򬖹򓔣򨒄򢞠򁔏񊀓񒸟񠱆򌧋򑪺񺘖񠎾񹷬򣆍񈁼򁢀򣩺񷢒򀮥񷅼񪎢񹿧񠼪򊲑񟬏򱩮񑓆򘼗򴴎񀑸򳚗񂟌񛦋񗰴򜉄񀄬񒪤򀞛񊚣񌶙򰠐򙆾񠇄򇠖񓐥񴄾񵴦񂁩񵞺򊵪񰕏򴱩򁧥򁄹񌄺򄐒񕬠񀀁򙮤񨻐򏨛򦚮񝈉񆀬򯩵񠇫򩅃񵩚񉠰񀽖򆪲񗩣񠔍򚍖񜌕񜊂񸦓򶽭򅟀񽟍򞛸񊟅񛕌򀜋򍤖򼼾񘀑򼝸򏊬񀊁񃰤񵲔򀁰񷯰񁧉񊱡򧐳򹊂񠉆򤅵񅆑񤀤򈆴񣤙򗩾񍱶򚳤򻲰򮏂񏭔򤌪򈍟񃀮񠅖򘛔񲌆񃹛񫨰򲓝񋄻򚲎򁁈񴟴񴒩򭝤򁡯񀂐񨠇򉓽񈃘򪠏񬛱򉳛򝑃񎂳򽓀񶹾񱮽򺺽򎓾񚣏񅭅񐛘񰍅򖥺򕠊񐋘򜮓񞜣񐧀񁇢򒇊񔄡񳒮򓰐񃯮򱩟򺙈񆯞򶥣񙫊򑠞񉝻񡆵񈜼򠏉򵋜񓉣񃥳񕆣򺴔񲴚򏋻񖈻򁡳񀠐񀪑򿋂򀇧񖷽򦘡򪀓񀂾򂔨񛱹򚀏򱥡񄠆񇃏񮓊򑒪񡨊񗓫񔲋񔘥򁌈", 21552);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[80];
        l0.apply(x,z0,true);
        float z1[80];
        l1.apply(z0,z1,true);
        float z2[80];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const splitterModel splitter;
}
namespace tl::presswall {
Duo recover(const Field&s,int left,int mode){
Axis ax(s);
float x[dim],z[34];ax.features(s,left,x);splitter.run(x,z);
Duo out;
for(int j=0;j<2;j++){
auto q=z+17*j;int best=max_element(q,q+17)-q;
V v=best==16?V{}:tab.dirs[3*best];
if(mode>0){
double sum=0,dx=0,dy=0;
for(int i=0;i<17;i++){
double p=exp((q[i]-q[best])*(mode==1?1.:2.));
V a=i==16?V{}:tab.dirs[i*3];
sum+=p;dx+=a.x*p;dy+=a.y*p;
}
v=V{ir(dx*1.2/sum),ir(dy*1.2/sum)}.cap(40);
}
out.u[ax.order[j]].a=ax.unflip(v);
}
return out;
}
}
namespace tl {
constexpr int FV=100;
void proposal(const PlanSearch &sl,const Route &p,int q,const int *forecast,float *x){
const auto &s=sl.s;
int k=0;
int sy=p.at.y>C?1:-1;
auto add=[&](double v){x[k++]=clamp(v,-3.,3.);};
auto vec=[&](V a,double m){add(a.x/m);add(a.y*sy/m);};
auto pos=[&](V a){add((a.x-8000)/4000.);add((a.y-C)*sy/3000.);};
int r=p.target,j=r^1;
pos(s.b.p);vec(p.kick,800);
pos(p.at);add(p.n*.17-1);add(r==sl.owner);
add(p.safe/600.);add(p.sure/600.);add(p.body/650.);add(q/4000.);
add((p.at.x-s.b.p.x)/3000.);add(min(p.at.y,H-p.at.y)/2400.);
vec((p.men[r][p.n]-p.at),480);
add(clip(sl.left,0,64)/32.-1);
for(int h=0;h<3;h++)add(forecast[h]/2600.);
V receive=p.men[r][p.n];V run=p.men[j][p.n];
for(int i:{r,j}){
auto &u=s.p[i];pos(u.p);vec(u.v,345);
V next=p.men[i][p.n];pos(next);vec((next-(p.n==1?u.p:p.men[i][p.n-1])),380);
add(u.cd/5.);add(dist(next,p.at)/3800.);
}
int ix=dist(p.at,sl.opp[0].guess[p.n])<=dist(p.at,sl.opp[1].guess[p.n])?0:1;
for(int id:{ix,1-ix}){
auto &v=s.p[id+2];const Opp &a=sl.opp[id];
pos(v.p);vec(v.v,350);vec(a.next[1]-v.p-v.v,40);add(v.cd/5.);
pos(a.guess[p.n]);pos(a.free[p.n]);
vec(p.at-a.guess[p.n],2200);vec(run-a.guess[p.n],3200);
add(dist(receive,a.guess[p.n])/3000.);
add(dist(run,a.guess[p.n])/2700.);
add(dist(p.at,a.guess[p.n])/2700.);
add(dist(p.at,a.free[p.n])/2700.);
add(dist(p.at,v.p)/3400.);
int margin=5000,pad=5000,body=5000,inter=5000;
for(int t=1;t<=p.n;t++){
margin=min(margin,a.margin(p.ball[t],t));pad=min(pad,dist(p.ball[t],a.guess[t])-500);
body=min(body,dist(p.men[r][t],a.guess[t])-600);
inter=min(inter,dist(p.men[j][t],a.guess[t])-600);
}
add(margin/600.);add(pad/800.);add(body/1200.);add(inter/1200.);
add(a.safety(p.at,p.n)/1000.);
add(a.safety(run,p.n)/1500.);
add((a.guess[p.n].x-p.at.x)/1500.);
add((a.guess[p.n].y-p.at.y)*sy/1500.);
}
vec(receive-run,4100);add(dist(receive,run)/4200.);
add(dist(p.at,{W,C})/3800.);
assert(k==FV);
}
}
namespace tl {
struct valuationModel {
    Linear<100,80> l0;
    Linear<80,80> l1;
    Linear<80,80> l2;
    Linear<80,4> l3;
    valuationModel(){
        Unpack b(
U"񘱥񌘱򆌠򣆘񹳭񜹵򎝁򨎭񃨐򂄐񡂈񒡄񉒡񔉔򊔱񥉷򐡔򊔱񥊘򒥕񭒩򖩤򊖵񵫚򒥵񱚫񖭤򫖽򅫞򛖕񱚼򘱭񌖱򆈠񺵱񭚹񖭜򋖵񵪚򚥴񩒹򔩔򊔱񥊘򒥔񩒨򔥔򉔭񤩖򊔐񡒘򔥔񩒩񔩒򊔑񥂈񐡄񈐡񄈐򁴐񠺇򎝁򧎨򳦜񹳌񘱥񌘱򆽴򖟎򯞖񞋾򿽽򼱖򻀸񗴠񶁋򴐀򠑪򋼟򛢘񟼁򯄻򞓈򆀂򹪒񧃀򎅌򦙙򎌇򿨢񑋠򞶬򿀉񍽅򹿸񭭿򟹅򴕔򳻒񦺃򣠝񓿲򾿓򩟺񁅶򜋰񢟫򾄍򴔉񂣨򟆇񏱑񕏴񱸭񺳥򓣉򉄴񻸀򝖛񉹧񴫾򟌅񦫈򶳩򠜃򪗁򫟋򂘯񉲼򕊓򯝽񺣅򡄇򔗐򸭠񑏻򿂅򜳦񼆑񻿩򳸴񺹲򱝥򙸖񭲃򍹍򿼋򥥑񷽶񜕅򙿜򄟦񳑨񺖧򊢗򝹈򅇊򱘵򲻸񏞿򫠣򘯭򼬅񑏬򍪙񏑟򣣈򇤦򢊇񖡊򗵹򤑚񛦾񜒧򿓒򄿙񿻩񽯕񒃇񀵹򽼌򌐁񱏭񿺿򈥷򼞇񋻔򸬤񳯍񘯈񟾘񗵱񄙅򾂮񚋺򛘸񖲁񘆍񋶷򤢫񮻢񢾝򲚪񢁎񸣹򣓴򐀆񎃯񿙅񤿂򞟅񿱄򥑠򡟉򼔍񅽣򵈻򺟲񼯄򟰸򩟑򺠍񞒫򼟻񯯼򯣈񟠟򪉫򿩜򹎓򟸱񧡣򆞀񼋥򷀆񸏤񼐃񨧾񑿈򄸗򊹇񓳾񐆉򾀁򿾆񻳽򻿏򹏰򼇌򾓒򶞑򶐯򘗞񩾞񗻹򯻣򉰃򱦋򱿼򽧐񍬯򖰱򏭸򘗻򥚢񋼟򨿷򡠃򽼅񘗩񈭬񟿸򭷁򹼷򽞓򼑴򃂇򇹷񹰳򓞆񞅵񜠁򶄁򛀿򿾣񒕿򊷣򮈇񚱙񅾅򌳆򺅃񬗾񉬆򿟩񿶒񌰓򻬍񼧖񷳡񝰞񔤥򺌗򦱺񷸎򦌆񳂀񌊝򿚻򡝱򴟃򟪅񶾶򥿯򛸞򇛘񗼵򜠄񰪥񵿛񉻏򌾂񗿑򷧌񏴭񷅶񾑐򿏐򦿬򟘁񴿁񁟺񾿄򦾿򽶥򂱷򤴘񒜇򣂋򭙫򛟸񛥯򁹷򿛹񅕺򇦏򽏲򽗏򽴹򝘡򖯘򧡩񄯻򜄏򺳯򛩧򊆚񠑸򐪀񕬴񭬱񤒏񀂟񶣊񥃲񃌆򘈭򪝊򩮙򒮌񁎗򴛄򨩎񔵖񴺮򇂢񇔙򈙨񳹒򊣬񱰮񽚤򗗥񟤉񇀩򘃟񂖊򅼰򔠽񰝼񏳝򕘟񀪨񼾠񾧖񘄺񾘸񦢯񁮔򴺞򧔽򛙀򌁒񅼩񀻥񚜰򶈨񁭉򠒶񠞀򅒷񆉋񷂱򚵩򧉆񁱭򑷵򑐲򁆓񲶊񔀌񁩡񲍦񽙝񗠑񑟶򧁚򘤉񶋜򳨥򲺚򸅅񤍖򀽠񶙺򝅁򎍂񾥎񤝟򛸕񷶏񯾒򃇰򡐷񯢂򶢃򹆍򔌷񏚢񧰩򝨄򲋫񿾴򒐌񶩓򣝦񱐽񮶠񠓽򓾨򻯙񬿝񝜲򮓡򵒒񇓪򜱜񁅀񭪺򖍎򙊚񁋬񣪍򧁎򇴭򗧝򖋥񟉥񇕲򯁬"
U"򑱾񙂞򠠟򃅈򁕂񭀚򢋞񞘑򣰷񖰹񈈙򧣡򹱉񡂔񄁽񢳇򂰜򹲪򀓓񇬉񀈣񏴙򆦻򨕄򘡺򧝰񒬆񙘄񀞺򕚬񣂪񴥣񻢜񉖆񟀖򞃾񅨗򛗘񎫓񣒩򥠸򵑛񈮍񲉇򴢤򋀳񜀷񀫊񘘐񎂲򅱖񊿪򅊑񀰖򬺄򻖀񻖼򰩞񁤴񂀣񂈜񜃘򷴎򤜷񞃅񻈛񖇋򇣍񵍛񎎘򘍣򭏲򎉑򒩐򒍥񙑩񓫾򕑴񬻽񼞙񺀈򨀬򈞭񄆕񜷜񀆈񨭊򖚸񜬪򖾌񼫋񞷮򈔮򢱏򕆻򆓨򶡿򪎾򐃃򮧖񊧢򵱳񧶺񄅢񛝳򚶸񈣢򑽇򓍛򠅕񸡉򪓤񭣨򐑡򵢭򒭚񵒟񗒚򴉉򨽉񭎨򐰗򤍵񲎀򡋞򜿣򿹌򜏲򨬌򋶗񧊌򩣺񁧃򋷇񧜺򎾧򞦀񄖳򺍼񧁢񷮦򫽰񦮖񍁛򓻵񶻨򍼑񏥝񎩐򎅍򍲄򮅯񩭢򚏄񦅎򨥡򘘹񲌷򮍚򍐰񚟇񹵙񕲡񶛹񋔀񹺙򃵸񽆆򴔘򸆼򈚮񸏥񤩿񊏓񶲀򥽻񳀘񙔚򈃖򿻹񪐉񟬼򲂠򎂹񇤆񨃏񃁋񩕮򾆼򊹵򯕠򕜦򪸨򸕆򫲄򸖸򥡝񀄬񚺚񰠰򬏞򃙆򁁅򫔵񍦳򡒌񔡮񫥷򒡿񢒭񊓬񉍖򰨼򍖱񉳩򋛎񜇃򳛅񌂎򉵢񚫣򆁫񨵬񖠦򾃑񥠝򅢟񽩣򶣣񛅏񻃗񻨞򄱸򌹴򱓓񣫝񫗲񛿹򓻖򫰯񯧄򷍽񲬝񛒞򺩀񏂖򼇶񑍹񀟺񻾖򫀬򸈴򗧁񻸤񝃕򍺗񈅌򙌟񖱢򠈚򖪔򱨙򌪄򋪤񚔰񿘻񼪠򅩼򬲨񝂘񢝐񇇄񼗉񩭋񝍮򺞕򕺲񔲸񲥆򀠬򗆯򙞲񓗭񬙼򹠰񖠂񴶼񡚤񾅪񝮲񡒮񩛇񭝑񰘘򚂵񐅴򔁀򊟥򾮚򰶤񀫓򙊊񔑘񪴫񦀈񀅡񫐞򲅎񛧑񾞜񼑕򘈣򘳳򢲎򪭑񂁖񆹷񬛡񆭧񪺓򖯥񍎸򼧧򶈍񓄞򩊵򍣞򹰾񐧮򔊜񬥯򏤸񟤽򅅏򲯆򚾶򤌶򛳢񛗉򚓃񃾯򫺕񓅤򟋆򈶣򒘐񙃙񄛊񛯂񪪑񑃨񎙔񌧋򛕄񕙕򖚔򰱹񦌎񘔰񱶘񬑃񅧄񳁙򱘗򣅽񓲴񔰢񕙍񕝋񺊹򎁴򓭄񅌋񲶳򭌭򆰌񄥻񲖛񲬈򝤏򑡢񔳋򪱩򕦲񌝜򁀈򂥨񯦞򖦁񆖂񴨶򽔼򰄔񊲛񹼣񾫙򗕏򀩰񗧇򔉒񢊎񸽶񠄍򘎴񙟋񕉭򌁜򤢩񓢬񩩤򌹬򨫗񢧅񉻋񕙟񟳔񫐲򤸊񷾮򌝻񏩝򫚀򘡪򜷬񼃼򮰅򳽷򘤧򿪭񠝸񙮼򺮫򲲌򓲉򓽡񼎿񀟖񠭶򂞕򴳦򯣉񦄩򃤦񸏴񿶅񖟻񛸐񺲃񏉸񨒠񗭧񏵯򳪌򊍗򷟨򲬤񋲟񋻖򥯘񶶈򴔕򢎧񛒖񎙔񳊛񌨄񪪵񮃣񆭾򇉋򷴶򈓢򖧍򠅬񹠁񉆀񖋩򩹿񡲮񕐄"
U"򂣏񝧫򆓊񥒮򓬐򊢜򍤍򰆨򾥀񙥢񀈈򠓡񔢨񮑵񩞪򇽣򳎑򭳓򅢏񃍽򆝼򶦱򕬆񫞸񩬨񄎇񣥊򈂊򷮜񊩶򌄁񝃸򥮯񕀲򧺔򀥪򡩳򔇿򭱂񬛚򿤺򛮻򚡤񦵬򎁗򔗥򘠸򢅹򰳖򳛦񨁢򪻻񺆽񟇟򍔰򄘺򖇿򳲁񚥝񩷒򳸱򃇫񾬳򎔓򇷪򻒫򴽯򫀐򻌕򦫖񾏚򬳳򝤊񺐉񫤗򯖹򝶗򍒾񮁨򰪑񐋝񬹼򙥛񡥦򶱡񺏪񬺡񼨴񩬏񣑹񤮎򔚵񗀏񃸦񂢒򒤒򕽟񗂬򓨍򆲼򺍏򦢾򄪡񌨻񉁺򹠡񆊐񰰠򁥜򬬘񕔂񖪞񝌳򩓻񱹻򜑰񴕆񊘂򠠜񌂀񀖗񒚢񅩌񙻄񰓠򬧳򳲁񦭷򐤊񥶇򋺺񞕕򭩅񱌛򮢜񡁨񳆫򀩲򿯥񹙎򦦨򜼃񎄁򃁰򕋌񃧉񅡳򓒍򷽈򬦦򜧬񖻖򚡋򖐬񧑺񔅨񭷾񵷳񈂳򮹃򞑨򵼺񎄟񬢓򅚋񚨉򉿃򛒴򬛪򳺄񗚟񂞺򭈩򡷁򝝤򇝖򮯪򇦭񮝞򺆹򎧣񮰎񽷱򴌫򭾣񼊱񲪗򨒳򯥹򁈪񬬮򯆊񐯎򪚈򞝙񓱝򆍈񝴛񾠵񾬾񬺶򹗂򪚾򪞙򗃮񟉻񩟝򬍄򮧉򌭂򛯊񤁂񳪋򥼔򍻴񨽱򑁍򗷷򡵱񍵾򍒜񇘧򆀋򀴕񮺫񄮉򊅊򮞽񱃴򔋃򳡾񺁣񝉧񬫊򛵤򄩽񲴼񷞻񀢊񟍹񙪒򢊇񋑥򊲄򃚎񫞔񇅪񬠗򥣦򷑇򏁳񊏗򟓍򂮩񯌰򅡑򘇿򲡅򺖺񜰏򕗗񻵆񮈶򺍢񒵠򄔥񈸂񔦇򭱣񁓇񳔷񢍍򍥙򳂁񬾡򣬲񪫇򗐣񥭣񃄠񕪖񧌖񮏬񵸒񙹔򧒉򘂉񣛀򕚠񁄙񶧲񄧭񁑇񊟓򀹹񅃐򡎕񽤀򘳼񡘡򳘌񀺀񰢌򕕏򬬵񅗨񓍝񄞉񛦺򁝯񤎌񞎯񘛄򐔖񀌊񨀚򥅁򡇪򹭬򐛜򻮸񓸯򡟧򻣀񯬞򥚽񬏠񳝟񔬶񓈬񶔗񩇑򕫦򢀅򑦁񶗊򘾠񐾹򌪜򬄷򖆤򈉯񧴠򂑆񴦴񊦞񕹯򥌗񪵊񨬄򃄡񶛨򝒪򥤮򁯢񴨸񀁈񄆃񊀹򦚜񪑜񰓖񇁓򬔟򈁒񖒣񆔄񟒀񳮇򗢿񙨺񆻋򒻖򲲾򡆍񢩦񓉑񀮴򭻣򘵸񳋉򴈑򯲉򷒭񬯫񪜫򁛿񿹂򮊋񯫵򛠄񏂱򤿷񮻱񷿯񾓫򳬨񏭬񿝃򯪊񒑦򖫒񾞗򓾍񋛛񠏘񟻻񾭮򾢅򉟳򡘋򎿬񸿻򲸥񶭑򆤫򢙺򻿉򬞞񶤟򑽕򰝝򪡁򐭚򳛷򉙞񘆉񗍴򉩛񦚇򮻅򀡹򵽪񭺴񢿆񲒍򙇍񸮶򻋫񃈩򟸴򷁇񗓌򔦯򤆰򚶏򨊂򝥐򙭔񑭦񧎊񎅆񮐸򉧊񎗂񁏪񇍈񚣬򅎦򧋻񪐧򪃭񤀤񅘞񖑘񢚧񅦎򳴺򸭩񦮺򶮪񂳂񧠚񭔔񚨵򐊧񙍖񵐋򶺥򎙊"
U"񖂴񓺹񯀭񾕣񊢖򪺶񆖑񡋩򦳘򾯅򨂟򣍱򀒼򹧨񶺯򨽲񩏜񸃭򈻩񂅍񽙍򵎘򤢿򬩸򩢔򱡢񭥚򤗊񀇿񛕗񩖶񍿫񣫸򲍋񊐖񢷪򴵛򉳞񌦚򢺎򥒯񋩒񔱥򲊼񚛖񹖋񯎶񙃻򕉼񞨷򶿙񧡀񟼙򏫧񹨴񖴝񡺛򳛛򮿆򞓼򹗔򗜟򤠄񶜆񘴵񔰅򋫧񕤑򡵳񱡿򎲃񯐿񧥰񖿰򣒉񮓔򪿌򳇔񱛟򮧌򁣃񭃼񷙌򔚓򮍓򌴷򰿭򐹩񋧉񨖂򫝢򿍈򙳱򳺅򬻷򖽦򧆈򻈣񳬒򠑺򚻫򣽻񿋗򻯆򱍡򎺩񋣧򹇈򲾃򲏘򿗊񰾿񎵱񜣤񓱏򓽙򀶷񭷒񟹳򻳜򹏽򬔪򳒊򜔃񮅯򞣥򶿛򢿧򎺓񻓪񗜠򞎾򓶙񸯜񿿢򳟠򥌧񬨀򜾶񼫺񭽙񼣝񳗙򤓌򂝵񟝟񣼛򕨊򳧸񌟪񫱣񗚗񲭯򾧢򊰨񺸝񧮎񆙥򀷐񴯭򙷗񇇘򢥘񳎑򙘐񫮴񘵒񑡇򉹣񵧜񣒵񴦙񆍭򔊢񲦼񄸞񳞝񞖁񻳜򣥢򉋊򽈎񣌥򵖳񁧬񪎞򨒖񇬥򭡮񲌢򈋢񼣈񞎅񧐷񔵓񪒷񬵎񚙖񛭗򭲺򁺱򫹓񲆈򃧕򌋬򤍑򉊕񴻈񄽔񈙪񃀋񈬱񼇌񭊇񊷝򔨋񪬪򨣆򢅯򄄞񧆸񄆧񚇓񐳍򆍠񰓹򪽩񻕵񝒂񮢫񨨐򤞦񈐤񙂴򧮚򘃡񸆙򊶂񱢷񍥤򢵟񄪠򁚡򕧗򠂗񪛹򠕾񀺻񐊩񨻈񄎊񈴠񸶴򥴑񔤂򚨍񔿘񐀛򔂣򐟄򻌧򀤶򄘤񊉀񁒠򯦒򶕰񄀍񥓵򱤧򐖓񀎰񤅩򱶖񬤔񒘍񖅜񵸈񦤸򆯟񠷗򳂟񖻫򌺻򒀕򕬔񤻯񪇀񦟻򕽧񳺁򫇀򯐊򵣭񱓲򸓧񜸗򥰡񄤄񉨔񂼦񝴼򒤑򥒚򻆟񽯇򡎱򻑦񌡄򋂹򹠼򖺑񛔎񭝐򊟃񞡳񥹙񟻍񏯒񱻾򂷼򸹠񾐧򜽌򳰙񄴯񉕁񡵀򟒨򸙋򛨦򗥚򽧷񻚼񱜏򷌉񍗛򯵹񿫤񲵻򜋶񳍑򲲭񹷽񓒪򱰪򖑸񝢺򶉤񯭿򂭫򟥴񮟟򱉩񞶢񹶇򷨵񄎎񁨔񈢻񐱔񀀅񁚃񮐘򨾚񭕘򬭬񡛚򕼒񤺐񁅞񏺑񸋎񊘫򨁟񐀸򍁐򀚒񆢖񩟮񋷓򹥟򐞄򄩩񁄠򈀡򀠭񀠀򀒖񴆺񊓻򕮽򧮷񪯁򃅑񎾮񵼆򾋵񢶁񷾔񼣢񰏃򱿑򽟓򪖲򧳬񥜾򵿱򃯆򷸨򊕱񼼑񭢟񠓉񒪱򶕫񳺭򵇱񾸺񝉩񆺻򩖵񓌵񰳓򢼷򋃟񞺊򐈁񍎺򔩈򭓒򗊾񬵭񑉇򅰢񖷄񗫸񓡹򆩁񣞪񀸆򯹝񑕸񮧖򗃼񘟬򳰸򫋤񋈕񃝜񈊉񑥵򳶴򂅂򥵒򊩪򜊾򍀔񏕙񀏑񦀯񟑕򔇡񩏞񰞼񎜢񠑥򀢴򣃝򐢤񱦛򁋴򀐝񷀠񎱆񰞊򲐴򔰎򫉨򹲐"
U"򴶮񃠱򬢘񖙄񴪚򤕬񪲌񦡜񫫝򂜉񗩄񬢤򌠔񙚛񊬮񼡪񂫀򐐟򠓱򠔢񶨁򕒑񰆓񪸨򠣄񺣿򉍄񡑊񊨖򩷋񠫘򬨼򼖁񳺞򦐏򬭦򢲜񅕄񊩔򨇾򡢆򥵷򅧧񴄇񌆾񑬇񩒭񦋐񇌟񔆖񊃃񒜴񌕕򾰔񑭄񽢞񩥴򬊖񎦚򈱂񺇘򗻦񤣩򥏂򢪉񽺸򇇫񈗤򮯝򂟳򎧏񰥸򴁣񭍏񕧯򃫯񒂬񚤽򅷞򫀓򦆦򐂮񠕙򡔢񉤩򈀐񂮜񨘍񸫔񴝍񅫤򪒞񧍩񋣰򌌩򬀏򢬀񿆌񩮤񅢶򨮺񷺮񨏶򮠋򶉘򶦩񢢹񠬹񸴏񤴔񪣑򥥤񺮍񋠚񶸶񎄘񩤼򋀐񱚚򳸚񈚝񪪊򐡟򓷹򠤩񅟙򿉠񟳘񚅚򐓥򊋮񃚞񐼯򺕪񱻎򓵭񣿀򚛥򯕴򭮋򛜚񹳵񑷖񗞮򄧻򗄈񄍳򙳚򉏎򩖳򽅡򆰖򰂗򩻟򲖻񸀷򒘽񹛾񔌑񞃴򁅶򵻵򴟶򆴷򈻵񑫷񷐗񱼪򔰓򜘒򽽎򶘄򮗞򓗜򮍶򬠤񝣼񾢁򘜲򞘈򨓰򐖯񟎭򻠰񡊦򊐔򍲤򎨧񡦟񏎽񜺩񤮺񌱲򆰉򹧜񶲿򊕇񒜣򗈳񒝗򧑠򾔳򞺄񚶎򙳤򰦽򏾷򆯕񎫵򾀙񷬏򄿹򹝽򮘈򂐌򂇽򼌓񙅀񵬎񅒔򮯃񄪆򎼱񕫖񺓖񺭂򚈏񇎉򺬳񫖱򒐿񤤒񶜪񝔢񛖲򍍥򔰒񪢧򐝝񳞍򇆑򂫎񀔤򧺯񓇖񕎆򹦂񧚨򶆶򊲄򅻐񺠷򟚚򰛀򵞽񦠘񦹒򤷎񈠷򈁜򘩇񨩾񡪮򞬿򭠫򉭸񺁊񺜒򜆊򇆌񮍀񶥠񷁓񍌴񽄷򄋌򬼳񯸔񇌢򘺳򗎍򔟽񧛓򒱹򃥚񔝜񷓍񬸂򲕺񱯘򵅉񇫝򞍢򪭞񨛗򬭁񣒡򅣟񭋝򡳦񗠕򢆥񘿾򯟢򴐏򝣘򐨒򀗋򗨏񚠑򵇴񦳏񄰛񐥥򹧄򺇪򿤆򋏶񙷰򁾂򏵅񗧡񂭮񗇑򧷫򣾛񹸏񿗳򵿜򇼢񇦨񽇌򱃉񭳬񳿆򏻛򼄽񋷐򟜇򚷽򞤃񌓳򟈅򊟪򠛫򳺞򜣹򽬋򁯄򹏐򦜄򅽎򁼯񭑽򏅆񟃿񟜁񣽂񈱛񠫋򒗧񄱕򒧛񇰱򃃙򬣱񦏅򨏬񦕞򁳯򡋭򴦯򪜩򝙈񋕜򾤖񠥔򸊾򆕊򩩮񌪈򙕗񆨑򙪻򒺍񁲑񬁱񉄆񰬨񀌰񑪋򶄏񪥦򮘘񷍸򻋮񝂯򲬁򭶗򱦅򔺙򹵻򻩙򺾁򑦧򭓨򫪺򹷽񹬔򦇙򵷍򯾧򚈏򲫱򗂵񵯾񝫔򍝊򜗝񿔺򭮳񏦚򾴩񶧼򿌛򏻽򕛞򍼁򰋟򇦱񓅊򴄭򇗶򻽔򃝼񭥩򚭇򉊁񔇅򂒠񦕦򉫩񧃗񓺷񔙧񥟮񊏠򘼅򊪥񴸁񴁜򱧛񃅇񬳓򀈈񀮌򴶲񏕕򀁕򡼾񅏻񕙨񡏬򋂕򝵌񨫒񂡇񊌟򄌠򋁌񛂠򆇞񢜆񤘘򹈠򶐠񤵦񙐣񺪞񽱈"
U"񼪓񏐟򟚨򎭈򥱴񠓄򢀞򩌴񪎕񨡹񫄭񛔧񓢅򈡜򚔒񠚾򪫤񘣏򑄺񥀔񻨚񽂞򥥻񜿄񅹁򼤁򯽢򁰚򤗔񼌯񝔺򱬵񒌭򷘧򝵪񮦿򓸽񏫩򻋉񻈈񝼹򀴸򚨁񵮽򑃐򠣕򋂤򇃮򍒠񬯂򟝙񿓐񩍐񥛷򯄸񥊝񙧌򙆚񾹫񉃊򫒇񾉑򍘵񬕥񒰹񗊰񺚴򉘵򦵟򋣸򭏩򫏤򋑾򴝸򢱁񸝉򳋱򄬪񱒁񛬰򮢺򨤜򢻝񁔡񇤭򅊮񼒓򿿦񄀟񃭾򸬎񐬞񻒿򶦞򥌡򃖕񻍐񰀹񮵭򊫜񌠋򙧲񅧩򘅫񓟈񋧆򠄃򺔋򨚱򕄻񻺿񸴆񔜪񼈰򕆝򢦙񇫂򨬍򟥽񃒲򘾺򆻃񷿌񃜚񶢕򼽹򺝄򇘭񒅘򛤸񠊑񇭢򰂂񆃺񎣗򢘿񶋡񒁉򑝋񣴷񉨕񋆽񞕷򥁻򛉿񰡂񱯝񨏾򽳥񥙺񻈀񥵀򚭑񗘑񥪋񊡇򐋖򒵿򶚚򙿕򆨇򱲔񕝋򎘣񬐊񀍉򌵞򖽖򉤵򚜜񌪳򫼋򔩭񍌔񷟚񌭪񍡍񱂞򮢖񚎐񏄰򶫌򝖴񓛌񘳥򉗫񫐡񩪕񜣜򫄦򱐼񲦥񥥄򐞬񻅼򳇭񲸽򼅜򦄘񩦪񨕱򓏗򪉷񨯋򭑏򙵚񺓘򉮑򮬳񫢢񧹟񁾡򠖁򧅈񕭭򵎻񃻧񡲒񡵵񑜥򫙂򥴉򏪐񾴓򀺏򠏘񽷒񎥘񥤑򜆰򄣛񧿁򚻚񹳴򟙥񚧮񯭹򬝶򯼊񦯽򫗰񇩍񂺻񿚃򓐽񜛡򽋴򵄇񫓯򝤨񶮷򱻎񃲍򴶞񁉹񁐄񀎋񰁧򧡔񗀤򺡛񡻩򌭐񒅤򵦣񛤺򰐫񠖮򘹽񔨮򨞶򖨪򔀬򐽌񦭩򑛭񕀙򪏞񤫭񪨰򤺽񑅳񉻂򣲞򄍋򱞧򎦽񾯿񧕕񇞚񼓑񛻹񑰴򘧊򯼦򉃜񑑧򜌣񜋡򫕳򻟙򺆹򅨡򝣣񲿂򼟞򭝖򥷨񷬟񽚗񅻶򇓰񫉩򠤚򷈺򯎁򕸌񏤯񐿰򞟵򱎽򴐇򗼽򆾏񦹽񶾯򨞟򋙷񕭋򦠾򺽵񏇋񃓢򗦼񫔨򼕖򰟇򕷝񳵵񕏽񛜐򵽠򅲡򀛕򻥔񧷼򓚺񦳥򉵫񮷹򎢒񫙱񺺂񇼮򷙓򴄒򤍈񢚵񡖜񨀛񸊍񴊼񍬏򙂄򢂟򄥼񨻗򳡵񒒻񝡒򵄧򪸝򬪝򴤡򳌳򂼍򏖮򔓆򎒯򙫜񏇟񲒌򶤚򦱓񭏟򕃍񶭠򜔌򒛇񼻝񩆱򖥒񵊉񅑎򉃙򘬫񭞾񰋖񲅂񆜆񝚥񝌏򉏣񘘈񵑊񴃑񢄊򝑾񰂵򈆉񖔆񙯷񁲵񁔨򥜾򶽗񼡆񓠼򚸊񚝂򐙃񽝢񀑙򔆐񺍇򵆱񒴸񺵆񵐯򙀽񰚘򅕸񣥬򉐠񘬌񹒠򤜣򬺤񁡀򵛐򛌕񮯔񊘹񴽇򵡛񤎺񉕐񽖙򌣐򭅊򴹣򵁵򠻕򞥞񠨈򚕕򪵀񔆑򈷥񍇩񹻇񽴒򗬋򪣲򞮌񨠫񌚒񖦞򶀓񢔴񔩞򎯮򋣶򠃷񭙔񭗚񄿚򑹦򻼹򒅵"
U"򙤣񠳡򴓥񳵆񷑍򠾽񶸍񺔈򫅞񮢩񭤦񡂭񑁐򖯐񠫆򚾩򭜷񭶖񵬇򦹓򊔼򴵧򶒓񈭋񕎉򗵊񄣪񝀇򦴬񓶪񄅐񭎹񌢓򦕥񊰵񪐅򞤬򘦄񦨤򚪲񺣗񃟡񕚪򴺷񁕂񥣦򓒝񃏪򗒌񬏰񷝣򺽓򥨗򅴔񂠺񳓋򭦌򢭍򁕚񪰌򘩴򵛛򎠍񌧍񵐒򶢒򐍫򨞼򼔑򞺬񚨎񺂣򖸾򉥲񹪣򵆹򤀁򠚹񽐑񋓨񇆃񜄮򠮶񴽂򔌮񠟊򇶽񶤦񎧐򣲮򤖂򸃇񔈆򝌩򈠟񶕿򅖀򺮾񪪽񟌣񝯸񦯚񴠛򠕲򪶞򗋘򳽾򂛕񎹗򁬍򊴇򶂻򿖽򸆸򶑅򈭗򣧸򪂏򙠲񛔄򎖢򗽤񐒑򧒚򵗗򁑜򪥓򀘉񂮰񱢨񀦩򔨗򉬛񕖂򺈜񘷉򃙲񑚶񶰈񗻋򈀈򶒻񙲷񼅾򕵈򋓧򧷱񽍜򿒂򅁕񔭌񒅆򬣵򜈶򔙘򕩝򪠱񪶘񵜑񄵍񷣻򱡰񐕻񠤪񅠀򘈥򋪓򖉫񨼘񼲤򣭊򝨖񺻷񩰌񐠒򚒤򚓏񨍝򬉶򇌾񈄚򷧯򘥥񯞲򥡵򩋒򯓜򤌚񌮒򡀡񕉻񡶙򯏲򇰒򦊴񳭽򮺌򈕬򕆌񽜻񠍈򀡷򕠪򐔍򍚤񞤅񝣃񋅉򫊬򂃤򂝗򡬭򱁰񔽆񄄗򲕖򵔼򇳘򻯋򙘙񸫆򊽆򴇝񓐞򩀿񕁨񀋭򒻟򪛱񨕳񃝱򀲢񈾤򬜧񀮄򉤸񂈠򀌐򺲘򱧷򹵹򜄴򅬸񠐝񀪃񪒎񼯔򨺷򢀞򗹑򏴰񑺼򨸕򧀉񽠯򿑇񼗑򃗦򻒺򥓛򉐜񪆮񶄧򇝖򡥎񯭧񀱼򆾿񲋃򨿘򔧫񕕻񊸑񳜜򏖍򧀙򓦎񔤍򜁯򭂯򹭞񋉰񆵖񰝸񦡲񴗳򠚣򘓹񍴅񄉀񨭴򛃖񘌛򩚠򜏙񒖢񽨒񤽠򻸔񶬠񆚒񛰿򳍍򗗻񉣳򛚆񝉏򉈓񗌆򽆢򌃀񤀊񂚴򼚰񻒉򱾻񔜢򧗥򐼺񠌳񮺺򦭦񤊷򩥼񌋇񑹳򣎍򫡠񼷔򠀑򁕦򪵾񣉧񑳴򋌈򫆽񖦒򧵶񿆥򃄝񅶴򭈑񵕞񻝴򐸦񋞨򲘸񢂶񁳐񅏮򌔑򕲡񈄭򤮭񦨷񨛔򬞅򝠿񮚕񙩿񒀹򡥀񞽯򄵆򴩄񱦳񛔘񻦭񩤋򕍷񉕃򢵟񔄊񀞧򟑹򇠲򓇽񣵶򄺂򪘠񽓮򨠚򫮑񰖁񺰶񂫃򉼶񏡺񎔚񻃕񣪾񁝗񝽁񴲤򣴆򿛈򡫷񀡕񍢞񲾷򚖳򉸖򋑨񨰀򰇛򫜱򣞦򿼙񵕳򆽟񝢺񩹽򓉜򷞿򅯡򨜏򅫮񎊻򱃴񸟶񺽝񃴽򿦦򆘧񈾊򩝟򩝏򦘰񧵳򿏖򟇁򿍅򔿗򿽽񾌄񦻦򾧕񃅶򽼊񘪪򹤡򐻯򢋏򲭜񓸑񜛇򔲲򈬐񖣆򳾽򧱙򇷉򱓍򜻠񗧺񚺍򢽻򽼡򃾃򦑛񩱳񟅁򥕕򅽣򺯽򷭵򀼧񽤄򉒑򼸌򝊓򺆾򻆄񽻰򢑺򼯒򿋿񞫆򙼩񏄼"
U"񻭵񊼺򯘮񾽱񹌙򚀆񿓊򈴳򄕫򮿉񉿭򢐄򟠭񟑡򹾧򳮈򟰼񱟔򀺬񤵵򼔥򃺇򻱛򫻛򋢦񟻥򴘁򼕨񓫡񴡊򸘵򹑝򥓼򑐇񷷋򄼟򉮰򞈃򟥬񿭼򗴡񃧲񻷼򡹘񧳎񌾉򞓎򑐇򻺵񉑰񳸭򤽏򥑛򼾣򩱍񜗉򄼗򶡦򟿻򗬡򶎑򽯋񳲔񂉱񻀃򛸀򞎆򘧯񽯺򱌹񿹤򻲌񇱭򷽍򳝌񓳴򟵁򞰁񿏨񥜗򱑕򠙸񥹺򋺓򳸉򜗿񟢿򔑍򽈊񯰣򷿅񿓶񟯱򀜧򰘥񎸼񤓸񽜄񜐀񈯣򢾮񺇧񣿰򷶋򺩭򯘋򆿝򸬙򟿕񭰃񓾻򯃃񟾱񩄰񟅽񼌄񿩈򯸃򺼐򽼭򱖻򿇍򚧩񿍼񮍣񻳂򿗌򺿷񳸰򧽩򂾽񼽥񅝾񇼎񋷉񊕽򻉥򀰴򇒿񬐃񯃿򭽽򰰌򷲌񧱿򿛭񯶢񏻧򼰌򗼁񴖵򞖉񧨻򯷾񵶃񩵿񎆅򿷹񯯚򰜈񗝁򀵩񯰁񓌌񆅀򟾧򃾳򁜇򲼐򿾫򳷶򙻙򰸝򾇕򾬋񯾡񆃂񻻸򽅮񽧄񠻱򗷰񿶍򡠊򾯿񸔧񏰑񿿥򇀸򸵈񻂿򏽒򷊉񞐿򟺞򼇑򃽓񸣂򿹋򫂋򻡭򑲩򌵄򕽤񃣘񯜃򴾾򾍤񯛾򻱵򻿿򛟟򡒩򢅭򿷂򻳍򸟯񽷈򹷱񭫿򼮮򭡦򼸊񨪣򷏉򿴽򏼓񅶬񗡙򭲊񿙾񯷃򡼁򻽑񿾬񋼮򧉼򂠴򥺫񴕽񍽪򪎡򜬗񚝻񘭊򛖓򤮘򬃵񂬢񉷓򓋀򨶧񺥳񃆷񈽐񮘻򩠸񙻪򄁿򖈶򄐘򣵃򴛡򩺰򻿁񸎢򠃡񣕅򨦁򽛚򭳇򨚺񩄕򨋒񪪾򇦙򋲝񍿊򊗑񃤉򆳽򓎴򿱘򼽪񶈂񎨨񍣁򐎲񲽎򚱈򨆢񩓟򘪶񥖸򌣩򖢀򡎕񅎴񖴜񀰧񧲢򿤬񧨚򮐈񛛺򄵒򘄙򖮅񻧈򠯍򒝄񧫅񷗋򮝶񯬜򵍙򎅽񚭕񨱹򹪽񝁫񄠌򯽣񛺞񻷀򵕷񒠏򗨦򎯪񣚢񛅻񩝷򃭶񶏲񳫍񨋵񆸠񠄽񃾓򫛭򧇵򩩞񒵼򥯖򚓸񯢜񨮡񗵱򃧶򜶉򷮩񭺠򱾣򱹌򎓄񨽼񞅷򬕫򇡇򗍠񳯢񈣉񖸅򺃞򉥎򵦦񢶊񮶔񩑯񣻜򀁉񪘻򖢋򀪵򋠳򮷡񅯯񊈅򠔬񫀸򉻦򑌊򔝋񲫗򳑤򚖥񜜩򐑵򻃉򒡚򃰵񵈑񢖷񍷷򤦕򖝊񟍧򰞯򒛡򚛛񚴳򀆰򸀢񝬗򒜑򸀫񡻃򛫠򋢓򪼀񐮳򘑊򔔦񕫮񊯬򸈘򦞷򷁅򔡐򁨍񓙃򵚬򅴝񦞖񁘠񢲷򍂠򤱑򊮿񮂹򫌌񎌙񮼉񞮸񥇋񆞴񈎘񓘉񎪩񆀌񈩄򭊙򇘛򲺠򗹫򩋟򂁸񽕠򥛎򤵛񀓶򌰱򥪇񡞡򀵐򴯃񢝠񯤨񼇊񝡜򠥊񫎧񥖾򥧺򭴢򶭁񱶓򣪁񆲝򈒞񑭙񄛖񊶋򦥚򉚍񪞠񂵥񇛣򹅸򧋏"
U"򵎶򕬨񝈲񳮓񰟦񛪦񇸃򐊤򞡱򒉊񍚵򨟿񎬺򖡌򐨯񀡁񨓤񴛊񒸌񆍍򴿫򑞧񪻿򋧁񔽥񎡇񬃱񥭤񻟌񓫯񣇶񋷰򒰩򅑡񅖫񬂋񸞤񡫍񐮙񴖂򍭛򃵘񢯏񝞀򓼏򨓹񔤟򉡖򀪸񧢰򉗘񼆻򲨁񫱊񹮊򮓅򛃒񍰲򳉜򧠛򅌪򂛈򹏻򟋎򍤫򡹠򒹉񤹜񨒆񎩖񺋟񋢛񩩛򣰍񒁉򽝊񡥦򣭜򇔲򘁀򍲳򐄗򡰽򲲕򥔖򾠦񿫐񗥘񫺢񠐎񞪎񞀴򯬼񭱤񨛔񈜘򫊷򳑽񰏢򨈓񴡓񮨚񈫓򤥐񉲕񏅢񬄥򕫴񣪤񱁭񉵚񞨳񝩎򌐘򳍥򓥯񭝒񢢋򜵷񘂭򐪫򡎔񁷥񏒈񘠞򸋣򴻷򧻒򼈟񱣟񶍢񌁖򇯠񹵨񋢔򸍠򑔦򬂵򣚺򢮣򀏰񶒓񏍕򘉇򖓛򶊹򇳙񛊰񢘼񰐣񅯺򟻙񅤝򬛄񎖼񗀪򹲥򁷨񥪮񺕆򸗄򂈲񯞱񥯚񳺵񾒺񠭩񵹛񤙀񯪞񺦿򸇬򆆒񴾪򌹶񒫀񶸜񂧓񶅺񁣕񏡃򯏂򸰁񨠿񮰸񁴨񒎚򄪙񬩚򗋓򯺌򳺙񪙱񮠕񃡀񟊲񔳛񷙤򛯑񊀛򺸶򂖭񃔜򱌘򪗈񠠄񚴶񕺥򗬏򁞠񹺖񃅐򎧯򈗠򁂆񪑮򂥍񏅝񨻱򜖝񦬩񘢼򆞏򒻍񪃂񧵛򯊨򸍖򧱯񴡀񦿐񁗠񀗣򇌎򓦞񛓌򊈞񷖑񷉮򏗐񒮌񳞫򂂫񙗝򖚛򓊨򺻷񩍘򚰤򢍥򸨚򿒛򘍞񠭌񋕙񘠠񮫑򊐖򏈩򋭝򢛐񧲛񞍊򭿦򐎦񺭂򱐀񳅙򔞣򿊆񂠎򚩳򐲪񣡴򻥕񀟙򗊇񟴰򲃂򍻹򼝼񊼤񽝌񀅕򣜻򛨰񓝮񡷈񸷡񳄫񛃏񏅋򂢊񮊋򉽬򯺭񄡴񇶀򛴍򌫼򤆰񭓨񵮕񕧔򴿤򻰭񉉮񃸏񓵮򬼒򬌄񴶐򷙪򥣁򸷌񭰕񵑫񰏢򮟶򝢟򝕪򕆤򯝀񕚞񳑤򯹥񾠿񰘖񆫩򡯹򰊳򠣓򽋇񠫧򫥌񭠰򥺡򛛨򎁋򁓿񖹔񸝳񬻓񠋺򾄛򪂗򤙈񀁼򄶽񹖥񖫟񰸒񐔍򎞝򝊋򖟕񻦸񊊺򔑧񞡧񔾲򻿖򑎾񒦕򩃌񗓊񘹪񿥠񁄊򡳴򶸨񾟐񿜹򂚾񀘐񽖲񠞺񰒑񨊫򩭖򥠤񯢁񷑲򂝫򱻵򃱦񃸞񻸒򽢂񕥭򩟉򵷢񄽧񙵐񏫚񴫟򟔃򦏃򦓂򿙿񿆄򿂅񌋷񽟡򣎵񾝘򲬩񕺸򋠚򙏟򺉼򭥮񴸍򥽯񷽘򘂯򨞣򷅈񟞫񸾧򅍶򤜾򭩋򨚏򊬚񔪉񱵜񜾏򜘙񩮬񌿡񶌵񟰋򭂻򳩿򨻣񧖠򆓅򲼦򿻝񭧀򞬁񝗤򿚈񸊅񧲂񟩴򯽭򷢵񥺅򶰹򥒝񓛖񪉖򰋄񁩉򢜔񂙙򛊎񜢑򌠔񕯆񲁨񤙑񣠛򚋲񔁷򌁵񊮂񢫉񡄹򑚃򈈐򻯥򿂚򇑟񑡨򆎐񩈚񐩙"
U"񟡁񯆓򭼣񪄹񤃮򲈍򑲾򌅭򁗀񘻃񈺈񤲈񔶔񖥥򐂡񿤛򌵌򽀲򓴨򶨺򌐙򟘪񶲅򫄮򓛘򾂺򾨪񍦂񦜆񣜤񒰼񯚚񚁁񺍡򗭜򀅜񽤎򁒶񊵃񂒠򌍥򵮥򞏊񍄸񹲰򆼎򣇱򊉰򇁼򄠴򦠞򱬺򅞈񦏙񹝧򲭎񈄀񱼸򶟉򠗼򚙗򂛰񡝏񱟘򎉋򠁺񳝇񘺋񌶛򗗶񍧧򨭾񥶻񍄬򤫪򪖗򕵘򋔨񦨼񑾹򢞌򞨐򷊑񐒙򚄎񀠉򞢼򊅥񞢳񌏄񩂊񟘔򰮻򤬑񽔢򢴓򽏴򇄋򏵒񆱥򺭏񀀹򗗗񰏞򁅒򝿔򭘿򭬱򘏠񇬵񀖵򶡉򨦄򁞤񔏪񄛀򏙵򕞴񃂨񮉺񱾊򣗎񸷬򽓻򖸳񻁵񸰔򸒶򗖪񘜯񛛶򻲸񩦃񙶬򖵟򢛟򤩡򖷼򍑅񡕠򲽐򇭗򀅯򹮋򯖜򮄹򮷑񙵼񾅦񆵞񣮈򟄊񈯊񡏒򲍦񶺻񛨔񫺞񢀱򚔙򴺮񏬺򋯥񢕑򝠈񾬀򥑖򎸀񊃹򪫏򀒌񦳓򂮝񴯚򔱖򞊃򁷇񠚀񽠍񨹰񍮁񻀽񍗔򲨨񳨓򚭡򴧗򻘘񘆟򌾄񓒍񺿘񄃳񰧋񱵶򺸷񫣼򚉄򻏠򏾞񆾑񂃹񐝧򐳓񫕰񕸿񚟍򚷰򴲕򉓰񺣿񇨭񜗙򰗻񒻅򶧶򲻖񽮼򪭾򫴹񟏅񃨉񇳫򒖎򈠟񵘽񀽁񗀮򃺳񾷅򱗀񖘾񰅗񶤚򗫬񰞫򙗀򓬴򣕨򻐒񺂥򣚬򒾾򨬁򻧘񻄥򃒕񶿅򙍇򺯅򦑖񖻛򇯻񫠓񢾋򯳘򏟼񕕴񼼑񜁘򦽟񱘾򵳹򘇨򀤖񻧗򌦧򟎔򌊡񞑙񘊵񳋰񆱍򿘍񨏬񰸱򵙄񡈩񗬁򓲋򽳺򻮴񘆱񻛦񡓝򼦾򬽴񯂶񐣅񺇪񻯀񌣘򽻩񮿋򝄂񖏩񐷈񥟋򚸏򽬘򼈉򱍁񻎉񄚖򺝄򩗮򑑏򳧐򉩋򸑗򰚼򴝕񴁊򧬗򥋺񧭥񴩀򐌳񜽕񌚂򰱦򀆔񰀩񟆛򱔾򡥀񶔫򕋝򓚋񯛄񗳾򓃅򕓁񥮤񜋷񻽝񔶻򝯺񸮡򿇎򍾗򵋚򈯧񺢾񱣣򓷴򰯟񻅕򅷶򗞉񝮁򁧓񹗮񆷆򠹻񟙌񁁶񰊄񒮮򺧒򹏯򅽗򍻏򦀹񍨬򛔸򳯿񠚲򏛬򎃳񚳗񋪊񚑈񚊆򽚤򅦭򩰄񂱰򚀰񿏙񼥀򷗀򑃘񯈊񲳗򕻢񁢽񫀧񹬬򆥘򁠞򇡒򁔘򳍥򚲍񞱉򧹌򎑓򙂎񀥅񶌂񻩮񵄓񤛳񂄎񢃅񶆓񅸒򮡛񤁲񠻤򘛦򝟁򔪥񾮌񤅩񹍂򎯧򴷬򕎵񳆙򀑀񴟜򬟃򆾋򑲙񴇤򖲹񥞯񱰵򱱘򶹷򷏺򲋭򊭦򼀑򈥢򢾣򦕰񷗨񢙀񽱐񸬁񖺾򮓃򘝉򕲈򑏮񹌽򏈁񉇫񱍻򕵙񹚞񠊙񻒪򅌳򕹍򇓉򪡠񳫲񈄝񫑸񠆥񕮎񿢦򞯡񤱨򦢘򁘿񞟋񋳲񕜵򞩔񙔆񤑶񜖷򙹉񮇊񔇬"
U"񕤖򐩄񸩭򑶃񪝠񉸺򌪻񅀏񖗳񋐖򱍦񡱐򥿮񏇛񨨶񩢁򆎜򂟞򷵮񩭗񑗟򘶘񧩕򔍄򤴏򯠩򛨩򒇋򣇋򢏣񛝻򞒧񆴽򅾔򗮹񭃲񁃩񋃎񅀣񓙙񟴒򪪱򩅵񦳘򔇌񌹝񦺖񴵡򆌋񖲼񆜨򴊎񖢠򍈜񞫘񶹁񦐧񂉀򛄲򂌈򣨷򆖺򥵖񦍨񊭔񎊼򮛦򻝩򝧉򗄰򲳦򾿖񬻩񫌄񉾹򩫗򘆣򃂚򽔇򒿠򛭖򪝟񴡯񪋱򙶖򱬜񕴷񟴖򚓞򆙭򅾺񭓘򍬴񖚠򡪪򹀌򴼥񵌹򮟳񒲯򵑓򡐒򳚪򣏪񫰀򫫲򼑪񕡀򗕸򪈈򶷪񚽰񽖱񤵝򫖍򰹄񌩫򁭃񀷵񦔨򥶲򚰼򲯆򦒕򞢧񆈧򍩷񡊱򲱧򕐀򧨘򂭍񧹭񘴲򇜼򟎒񶷽񵀇񴖚򮘏򖏋򝞆񱞴񶦱򃄣򕠸񃇓򊕈񚠶򼭖񠚼򽑾񔧡񲣾񣃌񶝥򙺖򉬌񺝼񑐿񯲣񴃭򵛋񊬙񦢬򣍁򌉷񰫀򥎣򈆽񦝠򐲆񻬓񩍴򇃣򈵟򷾄񊿖񐦬򤌞򭪜񥵹򤝽񥑛񴰾򮱥񫟏񟵠񚳌򂂏񺔮򶒁񻧒񭷜򦥘񫒣񴉆񌨵񅢍񞛖񈓠򇫥񫠪񼖅񨀄񲲊񑨎񄌀񢎍򥫷򬊘񱛃񰍷򤈦򼈷񏸚򹷺򵯄񕬄񯍹񱭃򆓝򶽜򓛿񦿞򾀫񟟸񂟄񜶯񸧄񹾴򲓇򎸌񶂴򸞀򏚯񝍣򺹣򵻣򫩧񒕰񂲽񡧰򒮳򾺩򊍭񡿴񴦍򉥴򪏳񕤻򥊥򼮛񢙵񓦃񐶟񈀿򹍵񕗪񛝩񴛖񁡝򣓇򆟇񰪫򙍋򩕵񌡟򏕞񤉝񋺊񺝐񅮿񄪚򏄞򚣐񑱻򷑴򷹞򤕌񌦕񷎢񤊖򭬺򄕃򘼫򋀠񝤽񘓨񮗣񺿐񘱨񶌾򫩾񊾄򙍲񣒵񓅂񧚬񭊾򶕠򽦹񫍜򋅉򜍿񕌭񓒝񾪵񌮌񕛛򪥓񫂚򋵅񞤏񟶍򳃑񥢭񖥻򳭗񉙸񩦹򬑊򍙆򐇥񛯌򢚦򽡤򎖈򕷒񩖳򭫑񑣨񰈒򹌑򡭐򺿃񃩿񼹹񦅬򟡹񰜸񡷢򜲿񕓛򔀹񮠷񸬗򵮚񈟢񦐹񬜋񚫗򈌁򨾲񣍘򯂛񌮨򵑓񣆯񬛑񟲜񊀑񑥦񭤲򐶷򝏚񡹌򚺄񎄿񙔂񅩀򶉨򱡞񑠗񙊾򊢀򅕸񶄾񰨽񞯎񦰝򈳣񄾞񔷰񁋁򔫌򬮙񊫞򀑻񲅊񜵷񹚼򃈫񸿖򣏪񶮰񵞋񭊫򷽜񴅏򇯮򴗰򜠂򊓶񳏗򊶕񟎩񹍓򕇴񹟍򦏣񩏎򖽈򩥹񪾳򆌁򥯛򓾡򐵹񢋾򉋫񥘁񷱕񶖯񭛾񩡁񖶩񩩹򆼂򮭜򦂶񱭼򺧤򨷷񖎍򟁔񰈆񃝤񠶘򨞈񹨺񬆀򠉲򘽗񭏚񾬪񼥦񪡲񾝷򿨲񻅟񃔜񟃱񊓁񦂒򤫧񬰷񗧗򌸖򸒯򓷑񦿅򈤁򦓊򖒾񢡓򈌓񏂼򬋣򭂭񎭊򫬡򦥴򩮺򵲓񍽚򗗛񧩝򩻼񦙜"
U"򴑷򲊰򆦭񴢉򞤏񣾈򣕻񰩸񇩘򽡣򦽲򝮂򤚍񇥵򈖎򞶲򣑾򖝶񣊶񌢛񌇔򉀚򮜂񧉽򌕚񤘪򁎄񩋳򹿠򮠤򖃆򹈻񸊶񝴳񨌻򍓥񧑎򴛼񖚶񁻯񑊂򓏽򝚽񒓹򮒌򤽳񩌌񲫽򊮹򘧟񡜐񽆬񐍵񧐐򛎧񬌖򅑏񤺙򒫣񺅩򩛲򧗛򳵃򊓾񆏩񷍽򷔎򮎑򙫭񥴦񋲴򲿉񱸩񚗼򛭐򔢘񍩶򚁝񯇃񵻜򍞆򽔞򒽱񢧃򐱻񜽐񤅳򇖹񰚬򼜄򖾣򫧙񍚻򒝁񶵳򗖉򥉢񜑈򥬱򁂌򰇵򌬶񛾸񫱅񝷹񝝰򱜵򾙦񵄡򿃋򇼘񐘝򾃮򃳘򷦧򛝎񃎼򉬨񽄴񲰦򶚌򫱣񫦬򆵷񀽒񲨈򼶪򗭨򟶫񪾎񰍘򏒍񜪹񭪓򖹕񲃘򄓌񌰘񶩑񱃮򞥾򎇤򸏙򊃑񍢯񴆯񌊴򵖏򥆟򗢝񬛠򆫧񻑩񖂩񂝄򁯭򂁛򏜻򚽫񏮭񆲪򫩇򋼇򙦼񎤂񪣓򠌉񖴇򳺎񪆙񀹣񫨜򥛯򚕞񅹛򷎶񤸁򍜣񨋧򈷄򰏨񩹫򀾖񗗎򎺪񺘩񵴴񗩚򸴒򫯾򡬐񇛄񛸱򸗛񊄷򀓜򱤲򭀚򐒺񕁲񭫲񰴴񳝃񮷇񎳱񪺩񡴮񴅨򣒢񗌢񥕛򙱖񃉳񓆅񶰿򡌰򫞉򛙶񰯹񺠎򁷻񸱒򴜑򈉳򀦂򈺲򚋾񓜲񔟻񃦳񁭁񺷊򴶄񲣗򬀹򁕙񁷈񶃑񧠪񫜨񻆫񩴀򥋣񣶎򉖣򽯿񞌿򀲿񄑹񙯌򻥧򳞐񦵂򋅂񞚖򭳽򎜐񽱱򸛊񖻶񹤱񏮄򽙶񴯾򽝭򃟿񎣍򨜲񘐽򐤆񔜽񵸵񩵲񛞫򤵌񠽣򑘓񽳑񃪫򶾇񧼢򓯛񤉪񠻬򯳗򲨵񺜙򄏆򮂳񫧸񌺎񥪍񄩵񺆻񹳴񔗠񗉚񘬔򎝟񎰁񄳻򂅉񳐒񈽨򚔷񵉝񮯸򍮱򏰬򵷑򃹤򉨃񘡉򣛪񣿂򹪧򍆹򺗤񑼬򻙕򎴑񯶬򵻇񕋷򽶭򦙭񖞃򃇂񛢱򹿷񣒢񿉳򟉺򭞿򲸝񠮾򣟇򦙚񫢑򝟒򢎂򶥻򋴣򕲌񿑻񟧸򶀫񀻋񿀮򚆹񍑦񵸀򟶑񡶼򞳚񰦽񠌁񏾓򱯿񹶟򲷧񑭖򟱅򅥒򴐘񻁰񴛔򓪨񘳫򨀍񺤺񯖤򶁻򌦸񰏡񶂍񭥭򺇤񁙺򪳶񟥿񲲘򜤒򛢽񄁗񬚧񼁥񫬛񞨹񵋁򯌀񰵊񀼢򬚢򽊁򝾷򧬣򚲇񮌧񡀘񷆉򔅀񏶖򕪛򝇲񨱐򆭖񨘀񬩺򹬆񽠌򢒽򎶀򬝹򫦾򺯽򨉖񰥥򲹨򦭛񪼾򾱖򠹔򋓖񟲟񍵱򜛕򳎪񹴇񝵿񧽒񋍧񗾅񢩬񠫘򂞳򃭷񘛫񙊍򢺒񋗞񰙋򧳢򻙇򼆭񗌾򤸣򩶊񅇋򎽍򧊵򭞑򩿇񸼯򷌉򒎼򻎽񁺟򑣥񮯴񲞤񻥬񯖶񏔥񽑦񾺘򡺃򥮧򛐷򂼩񆽓񴘁񷪜񃺽񸛷򏞄񳩸򖩷񛵏򨣁"
U"񒦻񪺹򅀧򱣡򘼘򝉃򠝡񚂅򿐟򻂄񙉃򡏥񗝷񵯕򦿦򱪲򁨆񔭘򛱝񽋲񺕖򆛃򶍭񢓫򱞡񝥠򷢊񎍳򜳏򳵐򖎾򵜙򑴧񞣷򛟱񸨡򕪜򫇄񫔮򛳕񞇸񮟄򰭄򻻿򯸣񭘦򳣅񶭅򅧱򵩄񿥳򗌈񫹁񙘗񳢓񨘺򯈫񻺝򕈊񛛗򇉻񦵱򭗋򶌶򮽾񠋜򬷻񢘲񝍽񍥺򎹂񮕍򾺄񊮷񌓩񫷙򑵭򘛾򽑚򙼔򻵜򳭨񡯟򖜳񚸅񿚹񛋗򣑀򳋉񅠕񺐼򯩎񳽽񃈝񬹙񀦱񫶵񆍱񻶳򢮟򌽞򥷘񊪼򎱩񼌒񮥨򗪔񎈬򖲁򐎏񡇘򿯷񧗩񷍋򘋠򽞄񄖛񊅴񮰜񵯪򩽸񛜥򡈻򷙣񋤪񍅥񱺄򾦺񽂼񨆒񼞕򉼍񜌠򯖂񜴇򲡙񬡞񭝟񵆳򤗌񨎊񓖰񲸸򦑉񣷀񂹗񫧿񢍴򶌟񸯀񁃕񻅊񢼩񇊕򝋩񀋘򿀓򀏂񌎜񰊵򖩅񗐫񲆦򳼄򐇜򖂭򏑣򉪨򣌔񖊽򕝚񊽥򞎌񃤛񀛀񽈿򹒅򖥯񺬵򑝊񄁨򠃏񪔋񛍐򞂧񸯆񀑲򆧔򄷭򳙈򪨜򺧨򖘌񀡤񌁐񉀦񜭊򑝷򔴾񱫫򏍠򎆥񤴴򗕱񽵣񐱑򖟁򍢴򹓙򁷁񝮋򯧤򎭥񐪻񡛓񳀂񤏼򰩬񿮝񜕵򓸡񑴍񃣴򕎓񲔻򢗜񌯐򯙢򑦗񦓜򷌔񄟘񊸴񯊁򢕅򌞳򕮠񙵧񣝞񮅯񭊁񣀍򹵭򕨗򍃶񾂎񫌷򀢹򃖕򑑜񿫒񛙬򷒼򧢭񄗡񸇓򛴝񖉝񸮮򆎮򵮑򞀼򝰽񣴠򁺠򲟶񄢱񞝿񴗡򫝻񊯺򏱣򩏍򸧋򼎟򿒙񽸈񘧦񲿹򢄕򯨹񻳄򭆄񈧹򛵹򯘀񨥛򟑦򟤉򝅆񗠿򄗱񷿳񢔁򻾒񯍉򯈻򱾕򷨰򎻳򱠊򚴘񕹯񽽊򻊥򪑞񰾇񉽬򗿾񮙾򲨽򲞮񂾼񽱔򄷌񗿦񮍐򳨵򷞙򑢨񺚾򅿅񛹦񧝃񰍋򼸉򼾖򧬨񼔂񴹢񤇫񽂏񼾩񃅱򻰋񨯪񟿤򄬖򦍑򕼅򪑛񟰁򼼅򮿫򸌤򏱿񈯶򺇪򢼏򴟘򅗄򯺔򗗶򷌥򿧇򞱩򁻄񬖁񷉨򟮅񤗶񰏹򢷺򻬟񗍞񖋯򟣃򈦌򽶆򍀃񫚏򷯿򬨸򯻛񕅁񫶒񂉡򽔅񱏶񿓞񢹣񷿓񋮯񷥗񏬱򺌋񶷄񜓝򸇏򄿁򷸺񯽒򧿆񗹡򘻴񗎀򯺰񯳗񞹆򛾙񱢹񾦀񘥙򨟝򅤦񋽄񯰣񽺢񧌻򶾑򿓖򽷌򾈄񣘣򵠍񳬑񙜤򯭵򎏪񾡓򼖓񽱭񫿗򠚪񊥺񿿂񟟒򿷾򓂇񶅕򩟁򂾵򾸌򬀋񃷷񱞕򿿉򟻱񻮁򾅷񋢻򴋌򡞅򒾔񖫂򯬇򸐉򺞋򽷚򸞍򰮇򜗾񏿆񿃮򽛹򢾗򯮽򂶭򓫁򯵫򼹚񯮺򿕽򑟺񆰿񑾁򯗼򽴄񬇲񷇫򰿺򰘓򾊒񯄂򧜊񂿿򓺓򫽈򳆑򠽛"
U"񏡖񋣠򯯜򶺴񋥟񱖽򿚿񯻾񋿳򪸣򶗍򈰷򸟵򿋏񺾠򭠋򸿣񴰅򘿃򼞊񫾃񷰅򮶳񱡑򾢅񻾺򗞷򃿛򻷻򰫅򠻪򿿓񿐶򷯵񰼁񆅷񼍕򲭹򾮟򝘙񲾝򶜉򽏽񻛅򿟤򽧐򸟯񸮃򰯄򠸫򆺦򫆋񾳅񖾾񧭠񝽉򿘁񱟭񢼏񅨗񌞾򹏸򈷿򓮇򒉑򬷑򿸽򝝡򾴺񟻺񾼹򿠽򿲹򟤺񹮅򦘁򇉚񅼳򱍺򖾷񲂎򠝵򥑂򖮂򮵁򷽸񑖶򴚩񐫖򵴋򈿡񄶙򺭒򗠺񲉵񗠹񝼠񛈵򭮡񩴯񷇵񋁚򕩖񚪎򐚿񃦒񺌗񟆙񰸜񳌢򶍪򞝫򕼫򼖟򨝙򃁶񸏉򏅓򚆝򃧿򖇒񨉜򓓌񂇕񴐡񁂚򝋶񒑼򢛲񋉠򚇡񵵫񌅠񛧂񙘜򂬡򐐡򏔨񸤠򈩤񱕷򢛼񗌓򴀣򏜷򋵸񣶧񩥃񇍲򼯓񵜎򟝜򫡭񫌙񽉻򢛡򁋽򺭷񂴄򉃈򙃟򋆊񈀺񥦜񫄥񯎣򾃍򯎈򹿁񫨽򦪃򡻏򗆂򃬯򰽙򛒄񑄠񓇳񛆍򣑛񗍾򘌉򘷝򸼁򽐭񯃟񆖬񍼡񬾑򡁊񫄽򃽯񺏁򃖟򪄚򻏠򞀁򑹍򾼃񻫾񞿯񎺻򫗻񣢽񮣣񺼙򮘲񳕴򞥕򸿑򈶧򖿚񣟨򷏴򘵣򨋫񖸿񏁼򧯤񚻙򮨣򣳚򛭎򤅖򲈾񌯨򸦩򨙫򟙃򏙄򮭵򼮓򠭻񻵩򱠓򠹁񔋮򮥖򊽨񜦪񳑻񠁥񳠰񽆬򆥘񞜎򊲏򋛅򐵇򩐽򉳱񑴮񡑂񦓯򞫗򨻁񱨎񺸺򨘧򣁆񠊤򖇑񠰲񈨋򎭃򣚉񡭬񺰀򑹽򺷀񬐉򺞃񭌪򆏁򮫴񛲹򩹉񤦿򌸗򸯠򀣕񵳨򆯓򬟼񘅶򌳬񩉸񂓩򰠸񖍌򉐦򘋀򞟚񸜙򒕡񼂇񟈍򕀅򃞈򗔱񚜕򻦌򻝳񍧢򺐫򙹂򲈥򷮛򓔲򳨑򡳂򤅱򏘑򶵪򍽝򻪱򰁻򵌘򲴼񪧏񳩚񃺆񫧲񌋼򾵠񾶚񆬠񛬠򻜜򉺄񆒮򪟺񽙵񨋚񭍣򔳺񗋫񨣄򡔳򖲟񋼨񛘍򌔉򁩬򉸜񵟕񞭭񀇳򡀧񀷷񨪭񻚱򸡹񖆌򴫹򬁣򕲭򚿢񸴲񽈛񺰚򬃞񜺼񮰶򝉺򕠪񧮇񖊶񱲖񢔝򨝩񢉙򼵦򨘻񠼯񅁄򁣉򖂭򕪊򉲴񕍜񼗓򬡚񻙀򘇷򍮆񃣸򩫳񕭁񱀼򉿳񪙓񠹵򒵘񢀥񏢌򸍡򊭆򏕈򦾻񁂵򜾣򷟱򞕢򻥭򉹴񴎩񷺕񟬃򶅇񬘗򰚍񰅁򱩧񽉟򏑸񸯊򬹯򵡉򩲐򖉓񦤚򀍅񭓶񡍼򠱬򽎹񒶚񇔞񚧾򜎌񑵗񋇜񆂣򜃳񖧟񪄾񥑡񰈮񥊖򦅞򕫎򅄊񨡛򧚙򲓔񔚊񤯛򀲎񳷏򶠠򽷇񰢙򗵣򹍆򺛅򓗴򪠠򜫐񬚸񐟴񳑬񣖑񚖸񣐗񶝧򗇝񰂺񁠤񓣡򡫢򷽾񘍅񭢸򷲺񟊯񺰄򉝽񤓙򛇴"
U"񛿭񣺍򨞫򐻪򟚳񰁒򠄐񔁿񝵭򉵿񯠲񲊠򨍪򰅿񭾊򸚊񥽕򖺁򄦎񢱻񕙸򫕱򂬈񬄰񲒒񥘏񛑎񅊄񦎆򘈎򉝙񘚢񔁖񌴵򊵈񱪦񓿸񍗐񤊊񩠩򊓠񠼵򀘋񁐡񬱹򭌵񚁃񉔃񬪼񐲝񿗤򛳰񀸮򑋣񽚴񜭗򝡓򤼾򇦒򈣶񶬍񺶒񅫃񁛒񨆑򶰰񚹫򕦶򍾾񌘫򍠶񰱚񊒕򛌦񀴮򕩖񐋼򚺄򍺸񀾌򲅺򢯖򒅽򆭓񩚍񖑿񴭰򡫘򞖢񄇕񓝞񢾸򊦬񍟎񣏞򄻤񚱍񲡞񣀅񢫳񭀆񫶶򦇼򎇚򑍴򈊂񊪰񽡌򖟢񫡚񝙯񝶬񱎗񔘰򧘎򐀴򦯛򭀌򌛦񂔒򢌦򀷅򽞵񢤨򌌼񩘉񢃱򄇄񠒎񍀪򡕝񴨺񤬮񶓞򛰖񑠩񾒈񳆷򯇛񤃩񱩙򅡆񜬢򿼋񯥳񧗆򷏂񸶓򉞐񏿈򂵛񭘋򜃏򄡞򈈝񷍙򦼬򆵌񹔓򋊃򢹌񐲳񯃯򄈡򡯀񅞍񙩕񎑑򭧵򛓥񀊺򦪜񶢰򣹱񸒁򈁩򢎪򡤻򰲄񔑖񌍴򡆚񸡈򔂽񈻥򎓁񘂌񰖩񔪈򰬧񒍭񥇌񛏃񊽡񋭛򐡪򥄁򧨊򓑗񌽙񸙅񹔔񛍶񺋿򒲙񦵞񚣋񊟻񉣱򈒠򭇕񄀨򮋺򻐥򕂸񭢍򠣆񖥪񰶪񜶙򉪯񕬢򆿨򖞉򞄸񖗑򲔋򋴦򤴒񃬡򐭕򼩽򇕓򔏅񝵹򼿎򽗽񗇞򺦻񸞥񣯁񞼒񕸐񟊃񓭇򳊼򫅃񓔬񞣐򭻂򲀴򷘈򷚯򟀀򨖪񉦭򞋖򑚝񶺏򴙲񌮲񟒆񅨩򾎻񅒮񵇯񧲋񦅮񕦉񴃽򭵸񥺧񌹯񹺨򺮂񞜒񖆌񬬄򈜠񀣒򐅖򺼯򻕫򝢷򆶾򚶴򛲽񕍂򱯺򶐭򃦚񄁙񟚉򳛏򃫡򭆷񘎅񄔱򀥊񬫄񙸷򮲡񽭖򰚵񚡵񼮜񒏷񖸏񡇝򴢐򚃈򒶜򝍱񒦊򠖏򽀐򛝟򦕧򒙐򱧖򳳨򐵰򧸎񵵬򢥓񊸅򓥏򖮮򦛷񸞲񌔘񓲺򑒥򋦍򥳙񛢹򉅬򗖌񂆂򖨷񪩮񛃸񸩎񳧬񒍽򷍺򻴞񼕏򤝄򋘍򋫿񧼕򩓥񭆎񂚧򬈉򱎈񹏓񝠉򶍧򙤜򫌌򓲶񦸓񍜗񃫔񍐖񮦸񁀘񓰸񤍔񸺶񦦪򬜴񊹀򈺥񞐲񡝬񀀁񉑂򤠾򪊯񣒤񚸵񂃉񕁜򥌮򍍑񋀘񠧖򳷎򇫈򕦯񭖌񐠫񐒨򁓭򡲌򊡈򬓊񲌍񠶮򸊟񩆾񣁐򪥍򆱻񽡼񏞢򮻭򹺍򀲎򂃡򴾘񙷑򦧿򤣹򥤥򞩞򵃾񺵦񽥔񱛷񯱉򬪻񵑱񫻗򖡞򡋡򶃥򣺴񀝠񰄞񸭠򉡡񲕇򊱁񁀡򀍩񗠊񖇢򅱨񣭌񁚙񐊂򨇠񴁭񇎀񦴐񭦸񤆆򨈘񈡘񠢺񿔒񏽁񿩢򭍜񢧪򓯩񢈰񚇊񰒧򊎫񡀟񧮄򠤾񟔭򳤛򽺔񪮦񃵥򲦉򦼌񑥀񱻾򳲛򥋀񠭞񓻢"
U"򰠹򊍉񰠓񉛹򿾾򂗑򨷭񾶼򜕮񶣛򧕝񝞔񝈜򳽕򑽿񞰾򭬺񅞴򹷿񽀥򾾆򻩼򺒾򆚇񱭃񾈠񢓀񷾬򧖳򀶌򳄝񁝎򦏒򓎶񾎶򿙣򍉱񭼯񃇰񴔠񚀴񈱪򨐬򐥳򌒳򏖋򂛵򆱂񭜐񂿚򚐌񀮄򜴿񖳮򡃳򤲩񇀕񚍓񤐈񧞊򜂞򡢌򛶕򈱕򇜓񘧮񸟓򼷧񪥚񐲑򟫛񩂍򝤎񶝯񬇠񹰁򎴖򒝮񃾍򆃞񌩐򜩹񀠙򞡣񔢙򁸓񶀾򕗷򻈬򎫼񮥵򃪮񃀪񨤽򲎜񠃇򲟃򷘁򭝦񯛙񛸳򜬲񩂖򼣎򗠕򹂑򁥧񁛢򀗟򼏥񬣙򴨘򍅯򛄽򲳶񧐥򫁸򕩟񪋱񶖚򌊈򢱏񦙝򦺌򞐤򑽃򩷈񲡷񾠳񯸌򓫅񬰸񞓨򒊠򓯢񀝹񯶝񃺵񵩲񭧱񮹮򤆶񙯊񰲠񼺭򈲚񴹪򫭐񨏦񄞊򟤹񫁦񔘚񑧉򕾧򻟍򽬋񝫎򱾨񫰔򂴇񌠈񸦣񟀞򔊒򩍻򒯧񯶥񟔗򆟸񆜼񋛈򎪑򻊐񮩞񕈿񇇖򳣚򎔉񨲃򎢦񞚉񡙠򰻬򶁟񂌫񺣕򠈻򟸈񣇽򟔁򬄕򚥁񵓿򷇠򒁳򵺚򴮽񕭋񫌋񧙙򋀲򣀚򴿡򚽥񺡺򺞢񚲨򕨄񮗷񋶐񏛶񧊕򅇧򻏡򍅦񒮋񦏨򺚋򳪥񑲼򘇃򆠎򽤘񠑨񋵣򉠖񰻰񬶺򐉣񠓾򌖻񟢑򡔆񍭮򨳢񌃑񀹛򍺬򢬥񸫐򒋜򁬈򫜭񉲢򚆲򱤮񖻁򗄁񽫄򔘫񃷜񰡕񰷘񀌋񊸫򮀵񍮫񖢛򃧒򉹰񆽊򏥬򛨰򝣲򛭍񞩸򟤏򊘤񌪵񄙹򠅜򡇳񖪵򠪸񮦥񷣥񍒱񪆧񨬹񑠇񭺌򥰐򺭥򬁙񆩢򞠍򌄌񵷗񓢔񋢨򑅴񘜏񂑵񥆝񤪸񢒕񑰍򚸕񆆑񠧓񊍍򻣎񶛅򕜗񏟗񳊓򕫺򝟉񸲇񓆅񒋳񘫍򜽲񮬊򷟛򿉦򹛬񆝓򢿘񈐃򝯖򔹫򎹳򕍳񅴋񵰠򄼳򘶢򈅨򅔺񧓎񟈎񲨭񦻚򪝍򵬾񄟏򹸮򷻳򘄎񌙋򥩕񶚨񃑅񗋜񠗂򘕔򥰯񙌛򌨛񐄔򏮪򌙥򪻖񷖑򇘼񴧘򶱀񃪵򄆀񤋺򊄙򚮴򛾸񾁱򨅢񭁲񸼴򨪘򚎑򳑡򓷳񖿝򵇮򲶲񺼄򓇫񌨖򳃑񌆣񗶻򏘽򖹥񉵌򖭂򞐊񕑨򧙿򛢿񹆰򪛿򋈅򰤨򇸊񂺖򂽜򼇼񯉀񟬯򏽓򏺀򯛇񗰞򗐸񭳄򮏄򺾱򍶇񩣿񯅁򧬂򥲩򶹐򁸔򂗶򆻕򕋨򿝺򘮓򇹷񕴑񥨀񄶮򵮘򎌺񄾒򪡻򖈒򊲨񭬒򧫒򃀠񲾞񨊋򧇘򐇎򧣸򇹀򊱚񳽀򑡤񳕠񠵺򏪆򳘶򤂺񡭖򬩯񇀔񪰘񶧏񲺔򔁤򳎧򇮟򸓙򕬓񣯬񪿐񄎈񁑰򏬻򣟕򓕶񝎣񂙗񈅵򬒨򈕘򘝝򯼣񨰕񞐱򪊎񐲿򠰍񭖠񞤅񌂎"
U"򷬓񦵤񱅷񀴒񸯙򣰽񠰭򽟳񤨨򒔤񲑹򠧔򘣗򣥉񮩃򨏀򱁐񋩟򞴐򙴵򤫍򄄏񲏴򍋏񟅍񓖻񶐖򲀴򣁫񸆰򪘨񌌢򰄿񠅖񷧠񳡙񝘴񽅦񈜁񬋺񂑹񽊒򠾊񞽛򝯭񢄪񲤸񕧿񚫠򌉖򍎝񅣢񒟖򁆈񺲈򦤂򙇙񿌑񹠬򬐬񌭚򎹫񕂃񴍯򜂐񤓊񭍙񨲰񚳕򋙄񫐚򄴴񇢫񉩡򞃪򪇒򖙙񀲤񥰺񀿋񈊬񹐮򛀓򐲾񉄤񧀹򏞍񍩭򑪸򔥺򼡇򩭡񎅧򅐘򢚝񬮲񘝉񒇛򁺆򋝨򇟰񺸳񥉕񐬇񭜼񰲚򣖖񾥑򉘐񬙛񥇆򂚳񤮀򲽲򀍴񑧎򒎤򼎀򪚇򴀺򌟑򯥜򠁬񳅮򏈁򻦧򶧻򅤌򴉡񜍶򆷗򶱮򣓆򨇈򓕥񷧙򰬱򄬥򾀚񆘳񅡊򖵺񐣇򃎊񃌠򄂸񐂋񎲠򚍒񘭉񸫀򡺤򊭙򜂻򫽛򖽢񴽣򬲱򚌫񡉥񝽫񐤸򈽊񎯅񴁠񃽹񘳼񱺪񅾛񐲖񈉘񻤝򓕮񆩽򡡱򶷩򴮐򄕃񚉶򱨉񶲉񷕙񳺲򭒪򂲞񉞐򁖓򜍑򜕄񑘟򊪶򢏿񐽦򌩯򍌆񎄱񈏉񚬲򚆨񅝑񩱝񽡴񰤌򠈕񬮜򹦝񧍤򰷠񸴂񛹫򀐩򞱟񠬷񽨯񫛕򍴮񸐇򐲍񶻰񩬌񨶺򶐕򗺵񷅷񌖈񑃗򤁫񘮌񍰄񀭩񨈅񁹀񥩺򘛶񩦈񆭳򲙄񡪬񨸜񑀪򀦙򼠏򀆮񼑧񢣠񈻊񎖢񜠈򇑬񐓆񼓱񶩀񐶳񱚩񬕝񠄸񐹕񴼇񡂏򘲸򧴨񭇖򒮣򋁞򝆯򃣪򉊐񓤽񊙣򕥴񌫈񩼚򵛯񯧄򷔆񑄫򼶁񭵒񨝓򗧖񪏯񼍤񸷯򒫬񍡁򊣴񟩄񧯟񆚮񏴯򗿯򹇬񨀻񣱰򔛡񶡵񝰰񂥸򑣹򇦸򲖹򡶻򁭮񉞄򒜩񣺗򞫔񊩘񸅎񥐢򹙝񕤸򇬞񁎖򪡯򙓑񦣗򧉁򩭄񗃐񑚃򭔴򩪥򙘱񗴖򁯘񤥍񨹤򁭠񥳠񁀎򕤏򭰛򸄏񌊫񚭔򠞼򅳋񯔪򔘄񃋵򜾂򩨓򢌛򣚴񂊼񿠌񨶶򜁫򓨄򋈚񲆿񙮷񶖉񶛤񗌦񁄴򗄅򷖝򶵉򙽧򭃋񥑍񖑽񺕔򧽥񝌙򼾌򗜞񫎐񿼄񫥌񯩑򪸤򩄦񲲇񂪍򒈄񵇈򀊂򕭺򰤳򳸋񰆓񥫁򰢰񹼒񈁤򹐤򁕼򲨨񭂣񝝷񿖤򘇷񝦨񽧍򤺁򔸜񢸜񨖆򳏄򩛞򰈈򡵩񰊐򧪦񌪚򟩌񗪽򾾮򰁘򚫛򧝟񰴒񬡤񢸃򳯌񈡁򯊁񙀩򡦉񁏄򫍠񊟀򍤬񫣚򌁉񫶥򇭴񓟩򟯏򌀝򇚨񣥹񃧖򅕹򟷖񬃾񐩘򖷈򶑪򌻶򊊾񺲕򧌴򆜿񙗵򿶉򗸩򗃵񴬹򷷄񔗧񲉘񗗹򮙳򢸡򒲗񉫛򦬕򈰊򿏅񌋼񑍞򃹕񩗬򋹃򧕹򎻿񱙃򍬓򄦃򹸅񵡗񨋳򛭠򖶸򎜖򔷧"
U"򛯽񅂳򩊀񢭮򏑋򆋩񩢞򫊐񲇜񂨬񓖯򏆻򀞮򴚎񝼐򂁝񙗨񊛵񓢏񜶻򏪊򍹼񳿘򮭖򤶫򓻸񹫇򛀓򍜧񬺬񬇧򘑃񪛖񚦌񏣊򣨡񟳏񻳧񖳘񹴆񌅩򇴓򃮼񕒜򊀡򓑛񘔟񦼗򔟃򋃦򖂀򗸷񃳒򚍦񛕟򅗯򳷈񶁪򝙢񎯨񱸻򇛋򳏵򦳡򿑫򀀒򸎼򿖂񜑌򬎖򩔫񉼍񐇌򑧖񘅼񔵗񐁺񉰼򩾨񤟖񆴾򲴢񽡓򮡌򨛒򟡥񌾁򓃌񕀍񢎓񑣥򪞻򖎭񲵠򪝫򅙰򹫲񠟔񬄠񈵂񧜔񂽨򤋶񂴀򼺂񅫥򗀰򊸙񩉝񿩒򙶯񺍐񽫜򰋣򡻮򀒭򇋉񥌺򥅖񩶳򩵾򋁰񳾂񂑐񢕐򺵦񅍞򖸻񨢅򓪼񝶝񨒊񜔿񞔿򑘵򬍰򕢛񂥘򽪜򙲫򛕹򫥛򯎵񱰎򎡯򺼰񼀫򍴵񶀓򨯍򙱀򞺙򰵺򥉌򙽉񴶖񳛲򻦰򥉀񷵆򍝗񣨦񒓓򩕼򅶸񅆱򷔸򍭢򻭦򷩘򐩢񇲵񝞑򿇇򞫳񑒘񩑠򌜘򎆟񖆕񆓶񹋱񎇂򎓂򷸠򑸍򞟱򊓃򉙆򵃁񮱉񮠘򤎌򩶭򧆹򖅗񳫔򛹧񜛻񋐪򛶈񞻭񝥟򆨹򮳐򀨟񖨟򂓗񾘫򝇎򛽚񟤐򠣁񑸋񂸝򠫗񽈫򶐢򭘭񘌖򙩛򖌐򙞂񌬍񏑴񃔐򾨺򐓛򃻪񥅪򚶌򙝼񡽗񉪫񚕱񢚍񁭝򊖮򰖁񸰖򌊴񷳢򔙽񒎟򛭢񕵼򝬴񮁓򉘧򊗫򂩴򀀐񨩘񍹮񼕸񘘒񍘌򈇳񔌜񀰸򆕏񷪳񀃂񤰤񔄇񳬿򭢦񁼴񮢳񨠦򡠸񒕖򨘜񚓔񮦶񍕈񸚾񢢄򀫨񒚆񷋟񝓆񮭟򿛪򠠄򈋘񋩧񰅊򻯳񛌆񴘳񦽫񊱊򰟢򋾝򁥕񷪎򝵯񨙰򅥛򰺽񫳄򰆻񵡯򤓰򦅏񙃷񏅀򪍩񓄯񕒚񋘣񄀡񸝏򞹗񪇾񺙪򐵃򤹨񠚛񦦫򖖀򾗡񾞊򅏼񩿊򱨂򮧤񳙪򰙧񹂪򰩋򛍐񷳚򵨡񦝙񊠉񀊵񭟖񥊒򙟝񄣎񟆌񋗇񙉂򟜸񀓌񨲲򄂵񭢌񕶎񭪶񴨢򏲮򺄎򽍥񦺠񝃘񐈿񚪝񱎳򞵼򖽦򰗞񱎣񩪔񋏅񃸺񅪖񼼧񦳰򷻴򞸠򎜭񔸒򃌱򤄰򅢐򋉲񜻆򃮜񷘁򂶦񢁯򨦅񏅟񝫒򁫐򚇵񸻔򹋫񔖖򕀴񁣂񗙪񗎇񌨰򦪵񖴈񎃠򹎔񠶝򾭴񄭗񧭹񛢦񚸥񥪧򖤋򚹝򭟽򤞎򋛚񚗾񕝫񟨿񉒭񱴲񄼜򰏤򥻺򃑨񪎈񷫪񹜬򋔵򚠭񘓞񄼁񶕎򈗵񍦡񁃝򿥰񩰹񇭋񁀒򔁑򐇋񳂏񨈢񆍑񫩩񜦅򌗥򭈩񪢶񕱅񅈣񄕋񪇝򂗡򔚘񀂐񸘆򃠕򎻻򴪤񸎦񪌆񜻄񟖰񔑒񮑪񀔐񍨆񴎩򨃎񫐮򭩯򙒴򪆗򛴯򎚠񞤹񦷹񬛁񌅲򦨿񂰤"
U"򛁢񜺕񊔰񆃎񶘶򱭒򗵝񇪤񅻿򴹓񿗓񎜚򷿹򚷆񙜭򒚮񩫁񃏤񈽭򴪧򧼥򬢲񦉤򽕧񅝙񯁛񑌫򌍬򔭁򖜶񗔛񈿴򖎦񸟼񔯵򣀃򥼦񗼺񏰑񩛞򥆋򯿋򮱫򑑓򠲋񫾺򿺞򏎸򶿡򯆲񕴾񏚀񂜬񀓩򷕉񞚫񥝐񫂌򵊉񜫗񞼨򶾭򐙸򵚍񰴵򘅹񨑱򳉎򦒙򃹏򒲺񩪝񫋧񕯆񔭅񏯫񕁞񼺈񿦅񙬸񠝷򞫻򼱹񫢄򱱚񷱨񨛰񞈛򺌙򙂌򋭪򊑈񘵗򔢶񮌈񋦽򫙨񶔇񍷓򠞸񗢅񿆃񆏯򋌄񷞐򠫖񿮡򋽝򆝳򖺯񯭣񙰢򌙭򌻪򙗴񲗐񣞒򉔤򑏓񾴢򼜊񁺾򲸒򦗓񱞆񃺩񰒬򍫴񧎱򨿗򮮇򬮧񬻆񯆿񵡞򉘬񿨙򃛯񋟞򟊔򚐒񝔚򭖜򈊱򖕿񟞇򶓻񮼏񑀛񦢠񜩓񭒯񣧤򘚜򔠊񗌃񂸁񰼹񜭢񚱞򷘉񗳣򃒜񧣷񨂒򑣏񡂹񭟎񹨡񖮟񭀄", 23072);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[80];
        l0.apply(x,z0,true);
        float z1[80];
        l1.apply(z0,z1,true);
        float z2[80];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const valuationModel valuation;
}
namespace tl {
double adjustValue(const float *z,const Options&opt,const Route&p,int left){
auto logistic=[](float a){return 1./(1+exp(-double(a)));};
double lost=logistic(z[0]),shot=logistic(z[1]),goal=logistic(z[2]),time=logistic(z[3]);
double risk=opt.turnover*(7900*lost+4400*(1-goal));
double threat=opt.deliver*(2200*shot+1750*goal);
double tempo=opt.urgency*(left<48?3600:450)*(time-.35);
return opt.quality*(threat-risk-tempo-1600.);
}
}
namespace tl {
constexpr int CF=136;
void clutchInput(const PlanSearch &sl,const Route &p,int score,const int *q,float *x){
proposal(sl,p,score,q,x);
int k=FV;auto put=[&](double a){x[k++]=clamp(a,-3.,3.);};
int lo=1;while(lo<=18&&tab.advance[lo][800]<=W-p.at.x)lo++;
int remain=sl.left-p.n,margin=remain-lo;
put(margin/6.);put(remain/16.-1);put(lo/7.);
put(margin<0);put(margin>=4);put(margin>=6);
put(sl.mode==2);put(p.target==sl.owner);put(p.n/11.);
put((p.at.x-9300)/1550.);put(abs(p.at.y-C)/1760.);
put((dist(p.at,{W,C})-2400)/1650.);
int sign=p.at.y>=C?1:-1;
V here=p.at;int other=1-p.target;
V a=p.men[other][p.n];V b=p.men[p.target][p.n];
V flow=b-(p.n==1?sl.s.p[p.target].p:p.men[p.target][p.n-1]);
put((a.x-9300)/1760.);put((a.y-C)*sign/2200.);
put(dist(a,here)/3000.);
put(flow.x/240.);put(flow.y*sign/240.);
int rx=dist(here,sl.opp[0].guess[p.n])<=dist(here,sl.opp[1].guess[p.n])?0:1;
V to=V{W,C}-here;
for(int j:{rx,rx^1}){
V ghost=sl.opp[j].guess[p.n];V r=ghost-here;
put(r.x/1700.);put((r.y*sign)/1700.);
put((r.len()-900)/1600.);put((W-ghost.x)/1500.);
put((ghost.y-C)*sign/1350.);
put(r.dot(to)/max(1.,to.len())/1500.);
put(V{-to.y,to.x}.dot(r)*sign/max(1.,to.len())/1000.);
put(dist(a,ghost)/2200.);put(dist(b,ghost)/2200.);
}
put(clip((W-here.x)*2-int(tab.advance[min(32,max(0,remain))][800]),-4000,4000)/2500.);
assert(k==CF);
}
}
namespace tl {
struct endNetModel {
    Linear<208,72> l0;
    Linear<72,72> l1;
    Linear<72,48> l2;
    Linear<48,8> l3;
    endNetModel(){
        Unpack b(
U"񘱥񌘱򆌠򣆘񱳭񜹵򎝂񇎡񄈐򂄐񡂈򐡔񈒥񔩔򊔱񥁸񐥔񩔭񥊘򚥔񭚹򔩤򫖹񵪜򣆗񱚻򖱬򫖹񵬜򣆙񭣊񘱝񍘱򆉠񺵱񭚹򖩤򋔱񥊘򒥔񩒩񔩔򊔱񔪖򒥔񩒨򔥔񪔩񔪔򊔰񥒘򒥔񩒩񔨔򊔐񡂈񒥄񈐡񄈐򂃰񡁷򎝁򧎨򳧚񹣌񘱥񌘱򆾎򵗥򝱢񊯩񈗺񑦁򨱔򧿶򾒛򑱉񇆿񪟇򞭧򻶦򯴩򯥽򎫗񛆺񫩆񛻘򳺺񷤅򧾲򻥪򼪛򸟬򱉄񟤚򨷶򼇙򆈇򩀻񰶴򢍅򾼐򽘭򴿟񍻛򌚔򇚣򍼝򸢩򶵅򟈭񷶵񉟅򻔨򽻍񿺢񶒧򷙁񞱦򣞻򺶫񍸏񕪓򊽧򩸃򄺜򬛣򵏔򆖳򷖋򢗖򈸃񖎇񍼘񼾓򢴏񷷥򼖹񌑻򟙭񿸻򟒭񾨂񞇈񧂁򼜈񼈌򽿹򴍘񛿿򻏬򯰈񟍦񣝿񴼬񚺯񗽿򾾧񮯡񷆿򸷉򹷘򆽟򗽰񛽭򨎈򻔍򱆺򟹉񖍻򿾭򴣬򇿛񿣠񏢼񜛿򟦪񯟒򿗹񗯩񾡵򱰉񛜰򽺕򊀆򆳭򞣐񟾼񊾽򗴘񺍻񙏬񣟁򽍧񽾴򻳦򯅒񁠟񫿟򰉄񧁪񹊔񇪷򮄈򞍼񞧼񘮃򭰂򇰖񓴀򂽸򾁶򯩃򽏦򠒈򗨦򄢍򜘁򿯺񸮇򰠈򝇈򼹍񱠠񟉁򿰌򗭸򵠉򑏜򲌅򊼆򿉌򏛠񍗔򽇍򹽑򿆍򠶛򐣠񼏷򼧫򿞊򞓌򒒹򽺛򰞡򾇪񼟪񘝁񯤿񪟵򹏒񴟥򸗬򿸇񍙸񰎛򼨊񛗁򾣽򼗍򿇵򿝮񿦄򮬻򿰌񏾍򿸋򣸷򿻬񿔵򼫶򿏮񖸱򈯸򾭍򟾝򬮸񁓂񻼁򘰅򜤇񞣉򲜹򐻨򿤍򰡦񏜵񚷁򞞍򀰖񺇢򰉤򟡁򨘊񝙰񚾑򼆋񿿛򱾡򽬡򭸃񏿱򠜲򝿩򧸒򝿭򟘇񷿭񙟖򟣘򟟱򩾥򀃇񿭲񆰥򸧗򞩉򯯻򟿋򻷗򉺕񆁾񟾹򈹕򔇔򟽥򣻣񁷗񛾝񁺼񟬀񯆯򞍙򶝿򶟺񴛓򖭵򒾕򎰶񳳳񷉴񞯩򭙪񃄟򭻃񇻜򆷸򟲛񅴱򛃻򖠇񄰝񭓝񺙔񆵫򏕥򞰃񿌪񅯭򗪁򽨙򪞱򦏵񞽐򻈌񍯈򙏃񯜀򠧒򹗣򾏈񓓷򼫿񵿼򻍑򰟝񕱰񯭜񟸬򳏕򭉁񟏸񯟂񟉞򻯷򺻃񽊉򠿭񹫎񬀨򹯜򱜔򶔈򺸇򾑰򌾸򧸞񶍙񅱎񷧉񍡭򾗳񝙫򍃫񝃕򸉵񀻯򳍧򰹵򏚁򝑹񬷐񽗇򐱉񍾎񗯢򿅚򼢴򠑭򨱑񺢹񴰷񦶄񐒢񇄌򑘾򇖬򓀕򲌲񢅈񊢢񕶛򖰰򋋽񉮉񒚓񶄆񀔡򓝞񊹸򡸜񠦉񅖈񓲈񬠈񖃓񴴊񁡭񳐾񆲐񢤆񃄀񖼆񄁇񀪬򘝳񺓳񓀊򓄟򠀍򁘡񴪪򤑬򻚡񑡤񨌎񆇗񲂒񁠞򬕂򠜥򑈪򄷂񡚄񨮭񦈴񅢞򔝣񸫀"
U"򡕼򧤔򉩯򥄶񃈖񔶿񘬐񝻪񍵪񇆈򑢑򽚺򧑇򧣄򛑯񛦇񗶿񪦣񮿱򨰿򗧄򫥙򰐋򘖑򵔽򼗥򽦧򤤘򂥚񐔧򽾕򘵊񈂮򖪪񶜩򼬝򺶷񗎰񏎔񄺡񗪄񠁫򂭡񰧈񈲪񠰓񷻌񫳛񏌭򰥣񠭢񘧌򁙍񑧤򜪙򡭷򌵦򢯷򩎷򈙙񙥇񪣿񐆟򥶝򷊅򧳸򤁿򋉦񜕒񩦌򜟺򖘇񢝝񻠿񚏚򃠎򞧅񂛁򼻎񲂚򨮄񴡟򽵯򃾾񾃎񦮜򛄙򎪞񀠠񠀙񃔅򺾲򭕡򠆧񨀙񁇒񵣚񷣨򰽩񴙳򷏨򣣦񀱵򆇒񚔈񅔈񒲊򖂦񚨼񚄴񡽟񁗘񰬾򱄚񁡙񢗴񡖈򢎲򃍴񘚸񿲬򭁶񞷌񊊬򰽛񣬸񨱤򀶠򆓎񎅋򨕏񌠁򗏋񅥯񣍪򫐬򊨝򘌄򣫬񄵡񮨄򨚰򡹄񆨷񿉥򈁖񛀆񸙈񖱗񺞮򝑋񉭏񈀇񇆬񅚨񳁗򦫀򶍫򜋌򑂓񧉐񰑞񃰇񍖋򬮫򗈶񪚹񸪈񽵳񥫵񪷯񙪬񽬣񫒬񋥀񄔁򔂑񒨐򚮾򲺐򑱏򨷇򼾾򎁘񃕩񆔔򁐉񒸊񵶞򐾪񥠥򈷓򇐮򍷉񲱊񄱀򠪖򭖏񆡃񝭌񂖈񒵕񙕎񛏏񐟏򈒜񸨶񤀡񛓔񝶴񕥒򊸠񗢼񹶬򖬦򽵦񨣈򭧥򅞈򢄪򴬫򫋡񠈶񸫵򎥯񅝝񝦚񶚈򭳞򕿘񢈥򓂫򡖃񳬗񉟘򕗷񇹠񏵛򹚼򘃶񔧝򾐀򔱠򟽧򨎥򃠀򨾟򖇃񓬜񀖒򺸷񨥖򖇍񴴈򕚔򺯼񕽪񊢡򅰯񪥚򕴴񍉀񻪧񂪘򝻣򘪔񌈧񂊭򟦨򂀡񆴂񖷟񜪶񋙵񠋤񡻄򥘘򲢚񿫇򌓦򟋚񳰴򫎾򺝥񨸬򆯲򈚮򋪸񆩖򡣦񂝗񸐫򩙰򲜠򞀏񓍟򎔬򦋷򞈱򓡝򙰜򡞽򚕴񤜝񬖲򖻩򁰥򊥰񺦸򲽞񧣖񻈰򑹢򡚋򄵱񰝥򊳱򹶋򻠊񼷐򯯁򃰖򰰃򼗋򿗵򔪥񋸲򣞣򕡥򥂚񻪆񼢨񒍸򮳾񙑁򬐧񶳃򏻵򾾱񻶹򱠇񟾭򱙅񕹁򍼗򉚇򗬉򳽩򤾵񱫣񚎝򇰴񹶽򜐕򇰈񸿲򿊆򢟡򹿮򟿖񽹨򼼹򖾼񧝂񫤤򾬊񓜉򚾡񥴣񴿶񝂋򁮔񾖁򷕮򚓖򷿥򗸁򬽛򭖖򲇫򬵔񟓨񁱟񚭯񱎅򺴩񍺌򟗉򓿭񷷌񋬫򼎡򗿢񕝿򗂻񼿠񀵖񍠾򨄡򻗣򼮳򬲅񗲀򕁟񧟗񪰹񿎽񖒼򁳒򈧙򱗁򐅙񹉧񇒍񵩌񙚫񑞖񬍟񰍲򝻥񚂤񑹧񲅼򵧕񡴴񬵞񱁠򀷬񙁷񋪴񲶜򬙻򘳄񼊻򝳰񚀒񉪛񥺸񚡈򁩷񡜥񩁄񘇉򩯞񂏠򐛬򁃱񀌝򩇆񰥢򥡃򗗵򬈲򝃛򽏽񵀕򃚓񩔩񰊌񭱎񱍤񭣔񨮦񔫋򏹌񥖵񗈼򁅢򄇻򨶩񖜳񜛦򵛰򈋕򢫗򄪐񋦨񳲑񼤚򓯒"
U"񬚐򫞍񒾧򆠜񗕑򴿄򑾣򱏧񵟴򙑹񚉲򹥓񰓎򀺪򛎝񞋒񯅨񁥽򝿷򊊞񺁆򰖰򎀓򖨷򒚪򉬙񌰴򒁌񒑤򖲻񌽥񀉽񖭶򦡏񋂋򝈍񁕉񆁜򬢕򨛅񲇚񐉥񶅌񬲲򮬤򹍺񵽭񚼮򪺅񂀥񚢚򴓀򎁽񤅅򭟂񵔴򕰞򓥟򖦼񐕇񂳚񩘞񪀏񘕌񰹙򋆡򢿄񡗞񊧺񬫘񱕝򚎷񜂥򄟿򈸱񈟎򦴡򰍡񈳗񥒣򖙧񥟾򹇴򌁕򏭤򔬴򒲲򩴶񚧌񈷒򥺥򦌠򎶥򍾽񱥼򩄆񏉊񄤲򝠛񉡱򔧎񖉿񝖣񖥐򨹓򷶷񁷓񺐋򄆋򨮬򵚪򁙒񹭁񯅞򛴚򤀡򉴲򎮸񌨴򖖚񯉢񬜽򀐴񰐐򙯵񛨶򎽪񞪩򑵱򾶦򙽷򜙩񩃎򽳣񫪾򜻙򖹞򳞓񬧙񖬌򦠪򱻓򀟈񪓜񰇫񤕲񤱺򸌮򭸓񙦷񭙔񊬍񜕄񁫩񉫱򑝌򨑉򙏁򡫕񊜵񻨳򙠢񴳆񮌉񊐝񜓖򁖣񖚰򑴄򜘚򩛺򐉊򨥡򥕥򑥛񈐸򠂐򨆘򳎹񛨂򡃚򂕪񄈁񇩻񖃔񭍏򴰐򄮽򍤵񦡎򶃻򄬬򈈸򁨘򬲀񄘶򅎃񪎦򙤦񈻼񠠌򢢺񻐨񧉐񐣨񂦭񗇇񽞔򐀟򡍱񳖗񊄁򘊵򩣎򗞧񗄝񻦺򑴷񻘬򦶯򦾅򦹲򄺦򫃽񒝔񗦶񋆽񖁱򫜑򗛩򹗧򚙉򤮁񢔲򥕘򉊍񀛨񦩷򱃏񂈖񶊔񖔙򾼼򇦢񉶞򺓢񏼋񖥻򼶆񦯔񜥁񻧶򊔩񻏝򻛁򀎭򳩫񄢥򣁽񼘗򛉸񛕼򓵛񁫭񖛇򎪁򖎙򹛚񐨵񣁃񃠭񭊖򧗧񈦐񢊤񧣳񖏌򁍣򘛁򟯾񶶻񛫠򢱰񯛱񤲜򡛢򟐑񆀁񽱿򠊻񮚉񳉇񻱸񧿠򩞹򒀢򮘢񶦁򓟟򰷜񏓳򹘵񰏲񝛌򏼹򎌷򺊨񈪏񾸑򬏜񎥈򄭃񊦿򩟓񇭝򶼌򻡪򧒟򻗑򡾼򫋾򏟂򵹵񹨢򮹣򪙪񗐝򻯯񻚩򷯭򻇺򰳽񼳙򼎗񾳏򬋜񭳮񿅭򸌌򻻇񯚰򝮋򾇦򁗊򡜤񷭦񦺞򸇿򓘄򴿛񯑪򮹹񳔺񻥮򀾢򵓶򞿚򨽒񺛗򣠓򹗧񁨿񓀚򏼃򈫓񿒲񋝀񧉧򻐮񤭬񙖿񬷠񩟑񺺺񅄶񷑁򖭣򩩺򚎬򥂇񹴿񰫷򭰔񸓆񅧫񽞿񚶣񒽔񭼰񯎟񭝡񬥬򍳓񨱧񤺯񕪦񄰗񧌉񠄮񔬞񩺄񢦝񧀅򴆉򄟤񖞋񛖶񎍭򅙞񪅘񜌈򘁎򛍞񫠱񦤥򑏣򄞎򪁑񐈔򼭬򰕋񡈯򑡻񀀵򉬨򛜪򋚈񧂆񨓏񔽎񼛒񞤘񽱼򩷸񎀉򩹏񀦆񯋅򴄺򱃏򊈥򦪺򍩑򓍎򚨌񂄺񥑵򳒩򩓦򁗏񰎲򹞛򪏚򼯚񪧄򉎃򓻯򨏙񴬒򊴇򓔯򒭥񘼹򴇿򜫧򓜒񃳻򤨘򓋆򳐜򫝎񤩘񓌉񈡎򥚬񅰘񴿈򔷰񵧝򟐞"
U"񴮿򖣧򐘌񨝪񫂗򥦢񎗑񍔃񟔚򒥲򼅒񐌽񺫛񜱎򃕏񨦖񓕓񑗈񴫋򕆞򘟏򖮾򍢋񧷉񦲗񷽌򋑶񹄫񄶉񛽥񤾰񓞞򼖔򻭖򌊵񙝸񹒜񶫝򲵝򤩮򅺴񙸫򭌽򯌕񀱍򚰡򊘴񤳿򑬗񄝼񁮢򌓠񵺮򹦼򪪿򍘤񆬉񘿽񱷇򀕭񭫍񰈏񴥷񟉭򙟋򫪬񢨓񊎄򍀡򌀙򦣠򖫪񵆚򆛚򝳻򞟼񯝮񺮝񥕨򅊟񪦊򺶐򑀞򁚀񓭅񌼆򭙎򤖳񆢴򁈣񜑦񃸰񉝁򋛰񊲖򪙔񰌠񲓰񴼨񄜌񙑟򱤴񅝗򽴣򂒋򴥔񼆜򘥌񮢽򹺜񩷙򗽻򰗲򿞫򮁳񊟤򁺠񡪉񚿀񫳛򱁥򾜑񤎡񱸏񩚑򭱨򸻦񙢥񐁟񮫑񆪽񡏢򛒤񷵇򉇾򬈳񩙣񖻈񱛂񃪼񁓜񇨶񢚬񍔌򀡘򕊢񅭪񝡶򆟃򯋱򥸐񑞊񀌣񥐄񫏭򪳂򄉹񋍡򋀠򉲾򕼕񔴚񥉨񩖨񽩟򑋲񐫊񧀺򀔒򠛯򐂤񐚥񶼣񘙈򖯁񏮽򐵰񟚲򒼾򖲯񜜡񢍘򨢳򄅀򾼾򌯲򼠤򐊼򋩠򕤗񢒀򤌤񳩄񇴸񗡿񈳌򛾥򑫕򌏴򦘒񺁢񲟙񃾒񇳏򞵹񥺋񉹜򜿱񢝴򻹕񉓿򏯄񍱁񱯵񥷩򛸭񿆃򔛧򰯬򴓦򜿂򡘲򫺊񯬵򟮩񅑬񔌸򡞨򃤦򊲂򧳢񓱊񙧔񳍅򓲘򤠃񉞡򨍋񚭠򺯪񺸁򖽿򾷲񢽟񯥃񒶠򱿄򷷙򕧉񗤅򺥐򎷺񫜳򂀁򰞒񏏾򏽣򣺱򾫕򞯴񭭯򥽟򑓯񆼣򕙺򿜺񾅭򰽫򪕻򲵜򽮝򘐀򾉯򼘃񿕻񥑣񫦢򽓈򰐀񶇙򽊾򨌀񺇥񮻿򥎅򿑁򫿭򹝝񑲏񹙄򰽀򅆅򕦊񊱠򕅚񑵫񐲜򐛹񜞒񐢮񂼢񼩝򉊫򭵲񓬺򬀗񡂒񈟎񀙢򇎔񸊊򙜒񸸈򚍘򂖑򹮣򭈺񂵗񱹏񡃩򊒿񌬅񕉨򕻷򊙗񳯰򝅬򖣠򒈙񏤥򅁌񖢉񠀮򜨏񭔌򘠾򄅦򰞎񈾨򉜕񞨥򈛨񴔠񵭮򠪰򦦖򝕧򑥛򨁢򿎨񒦮񮽏񐾡򉘖񂴠򴃣񻦐򴆢񊵀򋖵򨉤񭕉񁀎򞶶񅙉򍐐񸣒򝍯򝁣񒠽񆶚񎴤񄢪򬕱򖛬򄖲񋵪򳃔񫠨񊇇񶎖򤡹򚣜򑑿񀩀򶲎򃆙񊁣򂈤񂀮񌤀򑃻򐠊񰧌񭃙񲵘򇑥򱜏򛉒򕰠񨡆񙒛񴮾򱡧򛃃񆱑񚨔򶺦񆵗񎎅񲃇򩵞򆕉񄍢򅀓񸰐򤑹򢴲򍰡񲘎񆶰򌮠񶖶񀊭񃘔񠔎񔅋򜀛񱚿򱂘񲽅򾁞񧨵񣥆򯀪򯷪򜣗񚉞񌻰򤌇񜵆򺣹񄂵񮥜򭷳򿪿򾋹򑢦񣌪񁉎򛍶򴙮񲈒򮲡򕪲񋨬񊐲񙗮񜊪򖙨񈃯򭉬񊅮򏠭򍍽񨶆򊫍򯞧񎳢񵎪񁴚񷏝򫭓򷺑񩕅򯐜򏑰򔨔񡎞򄱩"
U"򙘾򘼁򗌒񆓩򭆜񅓣񭥳򊺰񢚖򬦞񷤖񡤨򇮩񨮺񎭖򬚦򮥦񺰧򄁁򭣑񀉈򼨩񱉮񊶑񪓐򅟆򫎷򐭃򋄺򘛉򫫾񌕒򗧧񸎜񌝻񳗠򧲓񢘤񑻏򩗵򨦡񯚗򕫧񖠱񡐹򈥉򁝫񗗏񄛖򈧓򋖠񷫹򄤝񫀤򩠱񇖈򪭷򜋊񐠂򱉨񽩮񞉉񫥹򻓦򝫋򁈤񰵫򥯁򋄪򎚊񈶦򱺎񗓞񒐊򨀰򀚚񁚝񶖨񦩗񣕎񳑢򏖍񑀐򍕚񬼦򄤚򁐉򍙸񣔶񠃦򁊡򉝐򕦸򁁚򈧗񁋱񤡤񐃇򁟜򁭦񼕖񙸢񶢚񍣍򄢴򐟏񖂕򵴱򁐩򭀗򂦨򚟧񴞢񈕤򅒞򴨞򥐡񋋉򦇌񏷕񩀷򲘎򁂾򬠒򆁌񬢌򕌚񝑛񱬓񛘺񷆉񢭒񖜞񑩨򗂌񄸅񧕏򉂒񮾠񶮌򠑺򔨻񛈙񹫽񺸎򀒐򚻉򍃧򚋾򷒦񈊸񠽭񢮿񚈂򋖃򽺼񙉟񊕍򐌲񠃐񐵴򬙄񻍇򇗌񇨎򉎉񝱆񣍔񋅖򨈍򺹴񳅺򂎲񻂡񪸍񠪸񪆵񲊻򢅎򴭳񜆰񺎣񂌂񍵡򕆌񒖈񚦋񨊰񄒭񲹀򪨷񚎘񍻹񋝾񪤹򔊊򑏗񔔸񑰓񂨀񶵰򳛾񆥤񜨜򒩦񑥚򮗡񆏝񈒀򍊜񪊐򉬌񪢸򡉟򔕛񋮞񖦼񷃜񾛚񴄝񛠵񥖂򍵞񗥧򴉹򁕡򴃤񛈇񸤸򓓏񻳉񍮈򝃺򺍄򔈐񒠏񪀎򐣘񸙓񓧘򗯣򰭩񮬠񻲳񖺙򎯷򪌑򐖖򜆣򈴐򝢇򰽭򢾎򇿯񒲬򚥉񯛙񗦧񴝖񮳅񮨂񱪚򐠛򝂵򕭄񀪉򷬭򁶎򬱄򦤌򷀺񙘶򼼢򚥐񬮜򴅘򣶿񴅝񎢭򝟄򢮝񐝙񺵏񷕦򞪪񕺹񅍔񢡐񒪄򒒑򙍶񥜫򚒔򅘦񰧖򬮆򚳯񺄭򒬀򲘘񺔶񤴲򟊀񏲯񖁐򮎿򸖎򕔁򺴦򺵁񙌛񼂑򼆋򙤌򺭉򮰒򒊚򙐟񛗔񮜪򆙔񌩕񈙍񶂶򵃩񣒔񏶡񹹙򩘷򛼤򒆈񣓙񦼍񔾇񼁱񩸰񛑻񦐞򆞦򠪵򧭂򩛩񳭘񷽨򼍊񱁯򆀠񢴴񍠴񈡓񴇶񺋈򁫖񅿬񃏀򪮟򤆺񇚱񥗨򈁀񍤄񤹺񑨄񆰪񓘩񍟵񙭊񚃅򄺣򔰛񰪃򓬿񩯂򨀴񚌾񋲖񄬶񤓆򏈡񏫵񂬢򔎕򁢺򖔈򈹵񆍀򢠷񓳃򣃞򹓃򨃜򓭐񏉽񁁚򋀍񂼝񁚲񅧳򥉔񅃦񷋁򚰍򰋑򃴫򋬩򨳙򁑔񚭓񻴯񛂼򰕯񎔦񍍀񦈐񚒇񉔩񏨍񌃟񧮐񈈃񲴾򌺰򌂮򰄨񮔅񧏋񊢰򔼪񢱰򟑏򌙍񊉋񀴢򠝀򨊦񰂌򈌈񀖘񘬏񡨏򅛡񆁣񆄙񂶰򕝬򔈪򒳴򎂪򕶚񴱢񁈪򦆌񡨋񈂍񴤉񘮄򌝺򥪲񉔚񡃡񨝥򭋃񊂌񤡞񃐒񵁞񪘆򘠸򐺫򴣷񕛕򝃌򭴹򸂉񯣼񳥨򍆰򕠞򩅁񡡲"
U"򥄹򆆦򠳟񏓅򋱏񠑶򄮺򍎉򁏠񅗎񄅵񅁡񉉑񂨢򈭍񜡎񉹪񚐊񃃺񊣹򃵺񺳕񪮌򤜦򐭪򑑝񐎪򡱅򚻧򧆖񲰈򘛏񟔞򝊖񠍙񁮎򬙶񳳙񍊃򁤛򎚢򊺶񲟉񲦳񭗸򀽊򗗏򙫰񗘽򛽠򭉮򦫺򷅞򡛸򄊵񴾧񤲸񣤨򌵮񢻕򮍏򰃐񨈼򱶮񈣏򗰧򋷢񢗆񀶴򃋐򄆺񅇂񠊴򱘁򳘬򙂪񠖋񎟘񠕨񢍊񾗂񚪬񬄚񬔮򔽚񪻸񄳪򒓍񅯃񀦂򑈳񆮝񊱲򑰔񲁼񀎍򩏥򘐳򻐷򚸨򍰽񥢾򬍤򲓉񞦳񭁈򐬄򖼾򄡔򘋤񠻆񃙄򅉮񸶢򢰰򝡗񜁜򚉹񳚷򬘕񪫾񄋠򆧕򃡨񙝒򽉺񔉮񛴠򜆞򧮢򤃢񃚄򋃓񷗀򱰗򵄔򀪣񷧗򳃪򥂟񓏦򜕔򩁬򗂠񆖘񝢢񐐊񺸡񑿵񢧡򹰒񸔖񃅒񸡳򐢝񑗄񍔲򌋭򙒣񨛢񭡽򠳳񁔵򕊥򭺾񠜢򉂬񡔜񸺯򱁿񢃋񛀦򁝖񈉆򖖻񱒐򢮿񽫐򪉡񼂬򅪬񦜪񽫣򲂉򢱭񚷓񿫪򎱿򕅡񍊥򅖈򕢞񬃩򜳋񑃂񰒆򝏐񴐦򒪢򶱋񸐵񔰈񂴐򕈈򘞳񻦡򑡣򡝵񫜷񴻞򓕩񲾄򶗒񄂠񩭖򒯒򖍊򵝤򔌪񽤾񖃦򺮐񒹅񙧣򻍚񔷟򕈛񬬴򈖢񗊊񀗎񆵐񩄣򫚉񲞊򩎠򎹒򙺅񰵛򡚷򇫰񘪯񆦶񙕃򌃝򩅬񃔖򕝉򕇐򖔌񝥹񞢍򩯐񦔈񆋀򕘽򰧻񜤻򹽚򫝭񟀃򂺱񊱽񊂦򩮫򍹔򵉅񘒫򶇩񂦗򹵜񄮢򙠚򁁐񥇵򜻘򙮿򂉍񩵉񀃭򡏁񊦠񒍉򑕚񺬢񞞃򈀠񊲜񌜀򐃊򑠪򀧲򂃞񂶤򴆿񱁞񮈪򥘌򋁘񧁉򡏌򡧹򘃟򕘩򾳑򖆏񣠦򘅌񂈠򴵄򡔬򈝝򙛕񧄺񠪱񕖆񀆦򼽑񊴎񑴎񈈘򑥺񔄋򀘛򛁭򣱬񠨗򮨶򩘤񝰔򶪚񌴤񋐁񧐌򢶶񵧇񄬋񕎅񪬏񣏬򟚅񠐺򪈙񔋗񴸔򭭬񠛄񵗌񀳦򠭚񀜛񀮻񸆤򐁣񳢮񐒂򠍸򕁋񄫌򇇢񖔺򰁻񩸾򲇔򍠕񁜛񶂼򥤤񈃘񐰩񁍬򚁐񂊈񍤀񈋠񠧄񫀐򄈤񆪆򥡼񋂲򡀬񬡑򁂖񰂈񁥠񤰝񻂹񅩃񵵭񅌣񛍓񸲐򤉥򪨒񄽮񭥤򫒥򵣰񫌰򋆎񰜚񀉪򌉸񒊒񪃉򭅛񠓏򇭜򌫓򲫖񗱿򔶏򏭌񩹅򜧑򰿨񕕎򬈘򰸌񿫥򃏘򈣝򿤦񂾨򠲑򉺙򡇭񦺀򼶶񄦊񐬓񾣯򎎛񮲙񨋕񨿪򆖱񥀒򴻃򚡍򭧴򳠣򝡢򦻫񁮩򥺄񝈴򃐸񇅀򓥬񈟀򋞔񅗚񜕎򂡌򑨤񵱫򕑬򏝅򀲟񴷬򓙻򕍯񊒬򚢸񄬩񍭂򨭠򎁃񑺪񥱜񈢽񬼹񻉓񈑉񎥪񜁗񧣑򖒤"
U"򷁳򲺝򗍙򯋢񑢴񼝼򰋨򙖟򫪌򝞻񷔺񏋁񻂼񞘆񫶖񯇟򝹁񯊨񠯞򻩎񎠌񡝮򞀤񑒙񇌎񔱐񿛜򒛠񎲠򶚒񡌙򃠈񔺖񃣩񱵬񉶥򙀇񢟢򅨹򦐼򋴭񫥾򙨲񖓴񠭩񁔓򋚐񇩣򪝠򰅘򝉾񡪤򉫲񱴪򴹕򭁺񂨦񇀙񹙉򑍣񖟠񂅓񜍛򜙡򖑋򕗜񴗱򻓟񂷳򠹀򻽷򆡟򗖡񔁟񮪋񸖋򇗢񈦳񐶳񴩓񜆘񖾩񀆀񂨳񵂫񪪯񥶫򔎠򗝅򮷗񵀧򵔰񍌋񕘚񰮑񚤱񴨳򚄨񧔛򩳹񈫡񓆢򩌖񚪰񄈋񰍑򕗊񆔄򲧂򙩾񙗕񴵅񴶜񝱮񂘨񧙏񺢶񵱌񡢬򙩬񵱴򟄚񄌨񡿻񉝕򺪣񧀚񨝧򗀶򡖌򥆍񂢷񡊗񡚜񍜦򠍷񜚇񺇋񎌒񘙦񥔄񂺪񽈒񰒒򁸰򲚧񁇐񡅷򔵻񅂳񥡉򐚐񒚰񲨢񉠠񢓟񹔙񮃡򪺖񺣘񒄲򊌴򃃉񲌰򭘘򨒦񑆢򃓢񎰖񘡧򍕬񘙳񐖹񂭍򜚐񐮊񡨑򤧶򩓖񗮾񀐊򘑒񀀜򸋆򠪬򆀸񂤋򇘐򕁖񘘺򡲻񈆵񪴪񠅰򐢆򈒸񇰳򱚷񢶤񊥂񃔃񎆐񝾜񴕯򸴾񚺪򒠪򌪋񦂲񆋜񸸠񀌙򐢷򄸙񢟌񆿭񡽲򡱻񎈒񪋚򪵙񝊦򄳸񂮙򰡎򳸭򢶧񭍚򲅉򚂶񏩡򉙍򎀌񆈰񐨈񧘲򈎴񤇁򚐸񹼪񒚼񀪏򑪶򒖾򄦍񋔨񂄐񇓇񣘺񽷳򎛹򂲫񐡆򵆎񩄳񃀭򨫐񆃦򙈓񂤯򔜢񡡰񡌆񕗭򝎻񍐴򊟦򔕏񂠂񄨁񈋭򐒕񿂋򂂋񑜀񅱢򵚱񹠏񠰐򨩔򙃒񃶧񂔪򌑵񅍁򺶼򜶉񕗱򴦡򚶍񾑛񼺣񐌹񩫮򻱤򜕓񗩄񝂲򂒺񜘄򚚧񩿝򡱦򨩎򣎲񦰬򇔈򓒩񍧇򫕐򕝔򢶂򙟾񈊠񠥬򊇱񃗈񂴒򭍽򑢺򦛘񈘐򴱠򇷄񒪽򙈷񨙊򒇟򏴫񎋒򃍶񓙈񺜪񛜳񄇅񞢵򏀸򪗸򵍗񚕑񃚫񩋹򍅏񩏮򞨻񉮈񠭖񉨈򲉌񟔨򺡤򬇕򕗵򕛖򓽸򇁺񮕝񊰌򚒧򌑬򚙅񒆨񠋱򘀏򀑛򨭚򉀵񁇊񇏒򫓿񣕋򗙮򮵌񛀂򀄚򁊥񂏊񂸸񸡢򀹓񶀼񫵕򬰯򲹨񜰒򰱾򠶱򮱭򁂈񋅚񎎴񉩩񡈎򬠱񀨼񸱡񇆷񅦲򴦾񡧏񄌗񐀂򨴠񛐒򰦵񀀬񙘆񶊽򊁤񊄗򎧶񛄄񞆰񱈒񀀊񓐖񤌥򅂓򑆏񐔄񨄉򃛨򅖚򍪕򛙝񈨶򝨪񈵀񠥌򀚸񵺊񁔁񹛳񻒏򓢅񵦜򮣞򶦴񒛩񉂦񘽻򘬉񖠁򎒌򰅦򜎀򱹢񇓕񮇐񶞰񬾢񕽙񣹆򭬤񿓉񀤈򪡟񂱓񊖀򰌞򸨙񰡶񊚀򔘲򩫞򰧓򏩺򙅏񡃄񡊔񔠒򠴳񚛢򀤭񄣢򝕀򃣲򖻒񰺱򉵣"
U"񿶛񆧙򦹯񠒧񊭠򆛢񀞀񙱵񧷙񽬈򉄴򘕞񝐮񉊪򞴣񴙈򧏚񊆫򓫞񔷄񌰈򉐾򉜌񋰲򟾂򊱕񿮐򬥋񫝸񍂎񟖆򅏰򯺢񳟠򱭿񧷱򤒨򪂭񊊤򁼌񀨮򜉅񃁈򝤙򏈊򬮖񧜊񎪆񘗓񟩰񓊝񽅇񨤖򡲊򒩌񈾙񎪈򽇲񎁨򒭞򬫠񡕽񠹴񻁦򈄈񺅛񘄲򨤄񊪹񦂽񃑓񑃛񑸋򛔖򡩿񈫽񣜾򛅋򓛎򾁻򱨯򿗞򗳣񞿐򤱂򨩧񙫫񑬎򼃄񡃇񷴁񡓁񲅲򤱦򟔟񺰠򊔾򙦃񵹕򫑑򪶍򪿤򮹨񢾸򷓄򛚛򫻐򆲥񇵥񉶫򎠻񲗁񂩀򸅰񬅱򌩀񒑶򦓮򒚺򘨁򀎢򼁎񭒔񺬴񧠞񷨠񒃈򆤠񥄰񈽦񫖣񵏏񽗻򊪜򵡉򁎽򔫷񼬲򜎇򕒡񄨘񼚀񢡀򲪱񇆵񥭅񨠠񕯔򍀯򄛴񧰩񮶩񩢰񩩫񂝬񽾳񉏔򉃞򂓣򗌼񓶩񲳌񤦩򁾺񖤪򄁫򸋛񳱸򃑳񛷖񮌌򀜊񮭮񤊮򃖕񭙕񈒏򊮿񜼸򵅲񿯚򵅺򖱇񎧴񊚿񮇯񹊿򽊖񉯐񇂎񽅰򀮉򍂘񔑎򎷄񗴾񗵺񺤇񮷓񷑬򓎲񘵃񁀢񗫘񅗉񉓄򞟴򪳬񯡻񌬂򴱗񭂅񦓃񰗐񴏀񨉑񝅬񤇸񽮖񹈨񠢘񉀲򶺛񉀦򵯪򵣡񍬁񹗒򎆲񅓍񂙖򐙨򊡙񛲜񂬫򥣖򉀠񄂢񚕖򢚮򹲶񊠊񉬲򕚅򖷎򈔹񝓞񔳢񏟐򀗼򩮮򠕤񘀀񪢙򟴈񐟑񿼩񹤦򄏄򂦛򃟣򏑊񠺡񂵍񝏓񴳘񄡉񖦃򟭆񫬷񕩰񷡌򒉴򕨞򃢉򞁞񉍍򇍧񗙼򐢮񭋊򆓠򧕖񀍤񖚲򾠤򆱄񹳾򛈢򗬾򈡰򗱔񫡄񋬌񐪥񒆃򈸕񖜚񃧔񺢼򪛋񮍇񼧙򪩯񩍭򎮘񋡅񧺁򩦄񻔊񢚄򄂿񖮭񞧘򾒶򓏻򋰋򔬯񤷋򶥮򰍣򀨚񶧹񁰈򊳣񝠩񓚘򓵟򥫛񈌉񟣯񩖶񷅏򆶑򺑒򔪥񚪨򁴾񑶖񕆩񮃚񶿑񉋙񛬈񔙭񪓔񅵑񴶬򀀼񎳡򃭪򃋰񛐜򞻼񆿫񊶰񕉜񆰅񬅄򃋌񧐄񾋓񄔎򭘽񈠎򀔩񆬃񲎠񈢂񨐨񱱋򓭑񁄂򦂒򔵲񣠶򐠔򪜼򰴊򴚎񭻃񃏗򕵇񰸪򀻰򩉗񨉬񵩈򲰘򀨌񥔦򦜝򑢹񐡚񦔧񁬦򬗠򙫕񲒮񧦖򟚱򸴊򓋞񾷦򚃀񌘂򢲖񸙧򢻞򐃐򈺩򴐕򙴃񘈏񬬪򧩗񊂁񀂔򶴺񅝠񃘀򼄡񽂡񰓀񯎭򒴑񚑝򪙵򐀐򐛚򠋔򥲼񚘣񐱧񈍥򪩖򯒱򂠹񂭦򥥑񗍩򇩰񴻎񣢅񋠕񋽘񳀑򝙜򚚦񀶪򰓢򋘏񰶌񭦄򸂼򬴰򽤪񄂃񕃔򂩳񯆊򅅭񳖷򳡣򴇒򋪱򤀬񍔋񔪠򐕻񽴺򾉿񒣸򦹌񢔕򛲃񳵝񁃢򏕣񈰶"
U"񕙋񐅒񳮢񬌕񒾪򕻄򂔈򑀤񉂜񆆈񐈋򀖐񗌚񷒇񎌎񼈖򁰱񦺤񲁆񂀊򜁣񲒒򰠛򀫋񗁷򍂜򭫘񚃆񬂲򙏞򕃴򩍀򀍪򙖤񮲆򑁲򛣗񝞾񖜪򭯚񦨎򁥕򁉑񧆹򬄸򫔲򤭀򢊬񪮄񑀕񑌫򧁰񓚉񄨲񋑑򭚹񊣡񦣾񰧢򫱠񃔆򕄟񯙾񵶋򈶊񺢂򰢏񐖓񁢄񕅎񮶘򭸞񐁪񆛭񲽨򢪒򌔝񰓎񁀢񢢨񁙂񊂸򑱟񎮷򂛜򮬋򍀕񰚦񡶧򚢒񪨼񶐌򭩱񆇁񪆰򲨯񄄊񩔴񰳊񕉪񊽔񦚶򲘒񥺰񍕢񸘧񝌧񋭱񑒘񵘣򌣘񅝋򞧑񪠎򁔠򣍺򫫸򟩶򟵝򥱃񡅞񧠜򢸗򼊚򌹫񮙅񬩓񷬿񈒦򫀦񘨵򏨚񱅶񝾍򖉀񎳅򈇖񹃗񂒢񡐩񒌃򪨦򺫄񽏞񪤝񌊘򦰤򖔞򨓄򗳶񈋽򭌹򃶮񈒯񸜚򼿚򒇥򇙡񼪑񐌈򆝲򘕒񬶌򸢤򐒬򃔑񦍓񸑃񸶠񆠺򏭀򒔑񏪃񶑗񵂯񴱝񔐓񩲭򠄴򔉻񣬍񖪔򫩐񶢹򡭢򨘜򕘌򔀌򌕄򥉤򘠎񖍴򒫅񢈯񱥹񵊐򻙗򌲀򁕒򍏤񕜙񧕰񌚣򈒸򒚾򶐡񰘩򬋂򑌳񨨡񩓅򥶳񅫪򨳿񮰛򤺥򪱕򻇒񪴶񬠌񳰠򔬷񾃬򋅐񎨄򝠧񱉡򃷘񓙛񆶅򤡐񗕎񨱙񤐞񍝜񓵓򒑜񡽙񛠄񪫡򅮓񫲉򘔋񫛚񇓩񖚈򙀤񭎶񳔊񑒤򗪑򗡟򹮎񮤝񨲾򥱃򩲦񨮌򰵠񯷷񣣤񲚌񜡨򂰞򷗽񶔩񚳣񞕁񉽋񿺚򄴇򣐇򘂉򅵧񊭵񾩻񞯽񾿮򿘭򯊛򸽰򘩌򫱺򓋂񊹫򜞵򹏇񻳓򇍨񻗓񺋿򿗊򿮩򭢉򏄷񘩩񲥧񽗉򯜱򕆹򟿓񏹞񪧜񥔼񯗺񿌁򗞆񗗗򴋴񻴴򦂄򪳭򳿛򫞅򘂫񵎥򉽿񒄿򮟒򬾛򧿂򩗭񺂲񿁔򮁖򊄪񯠟񎟰񐟐񷕁򻲕򳎕򼶓񸻥򡹯򗁕򈬎񟛻񵽁򐭵񠍡򰴨򕽔򱰯񽽬򼗑񙠁򢋗򨗡񋇨񫏅򌹆񅹦򏤢򼈕񍘁򐣙򄵮򯔪򜜧񪌭񮀛򮾸񩴡񗗈򬑻򈗡򟚹򯎎񃖶򉫎񅤘񬕉񢈼񧣝񖽀򘶨񦦰񠍦򋑻򤶰񨘖񄢥񅯶񀋡򄐐򕞳򳊆񄦠򥷩򚦟񱶒񧛄񈑛񞺍򪸭񐦢򮵣񦡁񙻓񅘘򑷃򁕲򒰡򷡁񌧊񄁧񴴯򵣢񦓙񰒮񪵾񞂂񵚖򗈍򒤓򧻼򼁨񭆵񆚑񰭽񇄐񯋀򖖪򺤚򮚽񢱖򁙰򅚌񺱛򯧼򖖯򢮟򩥽񮃎򲕥򅘗򼦔񆙯񿨕򳈪񪴼򋮂򠁶򍱬򸲃񩪷򆦯񇬫򒑨񂑂񇣪򯆍򈫴򆂊񊾚񮂻񫓆񘚰򐒮񝡦񾫚񑏝񇯀񭊧񟉉򛔧񄁇񴚼򌅴򒩊񅳴񣍌򊑙񠸄񌝙񦩑񈄮򲧧򕛖"
U"񢴆򔐗򤀑񘺂򕔰񮰫򧟨񎁟񝭳񠥥򙞍򘀝񋶅򴢄򣫝񄬈򧕝򧉂񸱢򹜺񻻔񾄤򝛥񛥶񇒺򊶠񱐰򋄢񬔁񵀾򵥹򷉿򸖜򻐃򄻍񀄖񽓛񘄐򥲤򙍊򓝬񰨊򉬒񷞀񧐟򬐱񨐼񊘺򖡺򔀏򧌻񃌢񛷱򥧽򲝮񎚂򴠸򑼜񦧇񄬈򍠙򹈟򽤟񠵍񡵰񮕦򉀶񒩮񂙟򚙙򏠍򴛊򳥫񝙧򒤚򮸐򴮀򄵣񤫕񓩵񝥸򋃘򓓕񵯀򤆦򉨓򭺨򰢴򞫼񚫰񄕐򣺔򤞂򞮓񂸀񬄐򭴞򨠦򞰾򰼨򌇡񂚍񀻈񃕗򰧀򬤖񉱖򀥉񖄚񈰪񁨝򬑵񡛖񆢲򢭹򨰭򠫱񕙚񮌺򤔬򋋫񢇄򅊪򀇝񎄳񀔱򞇊񃚑񆀗񦂆񄁰񛃺񋃀񠰪򎋩񛍊񄈾񠰎񅤎񊁓񮌈򎛌񀐹񁕀񸈾򰐟񢠟򰑦񆠠񴠊򢎑񖈜񨔈򄁘񐜿񒓒򐆌񤀌񆉜񚶝񬄐򱊏򐆚򊌨򸟞򫚯񎨯񼴗񔿽񲋛񍰩򧶅񬎓򩡓񱯧򝟅򪞡񪉗񣻭񨩲񵏒򒳷񜤾񶙺򾹅񦮬񟪗򕤐񕹿񩂬񎚂񢆠񚯭񄰪񰹛򡽆򄊀񏈳򼋚򲳇񅂢񣡝񒟽򊮜񚨎򭃎򕗥򗆗򶬘񰝰񊬞򄲅񌰆񖩩򨀏򒲶񺆶򊝰򕬥򹃉񾈕񒬾񖔯򐩝򠖡򇢢򵢡򚋠񠵋񾍞򨊳򗫙򚼍񖱂񢞁񋺄򊀤򰨻񈒲򖚊򥍥򗂘񺵤򹳚򕤍򛽭񽒢򅤇򬗶񈿴򸕤򵙩򤷚񿄮򻰖񜴆򘥩񝓬򶑰򆅮񂌯򉃚񏲡򗕒򵨉񯤡񭱯򽗴򲸋񮖸򡁶񥣙񤢑򙄢򾳢񻄛򙶵򴣜񈐃򌀽򌶿򾶿񔯊񄅞񓇢򵭐򆱙򝚇񮙎򢜧񟳓񶚇򉪥񬶵򦐷򋯿򒛨򛍿򔇥򢟽񀟈񭅳񦣏򄕩򓥧񤦉򓵇򆟌񾥘򍇼򅹮񱯲򖧟򉆢񟩘񄎵񄊠񫥐򎡥򄶁񄰉򪜯򹏁򔘅񺳘񟦬񝸑񿻰񾩀򢀦񶹹񍨻򴇪򂥩񉐒񿴛񋉔񔈤򣑃񩆮򈆺񂢧򏟃򍱹򦅀񉭇򍂛񢎨򩷀񃔜񂦝񢟉񜽕򺔭񛹨񭪴򨫐򃇻򳠼񻻑񕘇񆬍񀒊򤄠򣕭񩁄򮙱񆓣񲲦񎵇񢩱򜁼񤅾򬦦񌅉񚸋񋭥񙺸򷽿񭞣񱎊񌇙򏉥񕕖񲮔񉵙񐇽򽧧񕝕񔝚򱻞򕛼򛥥񩸕񺓾򐐟񺨰򾭑򑪋񖫣򀺔񈩦񧼏򤆁򪾂򾔑򯙅򓩩񶕪񃻁򴱷򱐑򥀐񍫀񪏍򊬔񂘹񆬹񙝬񴌖񰈰񣸱񉈙񠀇񌎅񒍃񒠠򘢮򵮽񀅸򆢏򆽔򁹘񼨒򩹶򉠓򡊼򴱂򋓹񬬲򅏳򖊸񜐛񧴘򖘿񝊣񡅟򐴲񻭾򝭁񎄒񁨕򺯹񫏧񇸥񭉠򛲢񞪳򘘼򂕘򢙚򈚯񠂞񌕅񴀪񋈳򔿗򔧹򂣖򀹩񿭣񍑸򸍩񧭕򳹭򎘻񈌕򽓘񪱼񊤡"
U"񍃬򋵩򉵀񲐤񛬮򙪌򘉰򠌼򀋂򀫜񮦘򏣽򂪒񇴴񅑘򝍧񢽕򅥢򏟗񧣤򪉆񇭖񦝷񻊟򝦕񳶡񝒞򏶞򖓣񪅖򲌚򀈌򃬑򰮄򯗒񚁨񾞷򍕲򗤝񣄎񇳪򾨎񟁫򮱡򐍡򔉢񎑖򗕌񣗋񮋬񣥷񄗋񨪎򚉋򑤿񋫲򈔊񬠴񥚦񡽕򋅟򔳘򛚦񱇬򼜇񝽾񵧵񷷔񣾑򳛽񜳛񱧵򄪍򾟜򝮹񅴧򸏐񂼀񻷕򠭛򎽜򫎍񣵲򓚩򅈽򣮭򢀲򹖇򲍩񐼴񱎻򘠃򯯘򳻕򦙥򾌋񼳠򰎟򄽳񳬕򃧀򺨨񞣲񳿦򰏄򼁹񜲎򗱇򏩇򤈁򻈭񸺤򦴊򘽀򗲾򴿿񵉄񨈇򩶠񧪬񯙒񪴢򬫿򯪆򧭇񗣳񻇹񬾩򼻀񚻋򠘫򳾽񶟖񸦉񲷵񤡵񝇚򖑉񵠵򩸆񋇨򹳅񸴷񆰯򦽯񽿳򟿪񵹎򾒁򴰄򧰻򞣍򄾟򞼴񇹺򋼹񿸔񛯙򱮞򇹘񞉺򿌲񥘹򯻢򏠇񦛷򼛆򷞗򀼟򨖪򛯘򉔖򷱽򛋷񶦛򡚤񧞰򜦚񾨂񎳶򾔀򇑖򂥚񯷒򻳥񭆚񂼾񬻘򁮖򧢋񋵞񧡃򄫡񼸒񄓇񽕛򣗨񈨶񓰧񻻆򁽗򹭅񎧱񟷀򞈮򲩢񙰟񶡺򽓷񵬴򞰄񍂸񥃷񖍶񟢽򆇟񫍃񮿳򰮲򹛊񿛤򤢥򉭗򋾏򳳣򞢁񏬾򁹶񓧎򴨇񶷑񏔢񯎨򃱉񿁲򺇷򾏤񧯆񾃱񾶃񕪱򈥍򌆗񜏃񋍪򳾹񐦦򚚏񹂑񸊾򸄙񭑛񴜵򌬈񃴝򑗥񪪇񆇥򅜍񻍯򆊗񴼕񪑖񆢷񧃰񝐬򬤌򭥁򑤋򱒆򸚘񜰰򐟝񊂦񜊝򣙳񩒨񷡹񑒳񉤭񈗆񄽓񚹕񤙗񴊼񅥜񰸖񖊦򺑑񗔆򥯧򞅹񩌮򶄓񒊫򷝟񼱚񋠓򒏥񪱖񂐖򎔻򤋗񀆕񋥰򬬎񋝗򸓻򑹧򏖱񎋬򬢜򎻛񠞇򇙓򘓗񢼲񩼯񦮔򾣞򷨧򉵹򗠍񩂡񱄮򸇦񹍘򣾉򮐷񪸲򍻆񒕐򥬾񳣇򢏶񺨚򣢽򌃣񚬭񂰒򓨋񁜡񜱧򉐪񕦒򭳡񁯠򍩖񀑓񈶹񟀞񸑮񔦸򉢾񅨹񺃄򊘊񀀌񨵉򥂠񰏰񕄞񡥪򛜴򦂶񏉛񥏑񴵔񐐆񝠓񻈜򸷒򂆌򁮭򊑟򱻬򕜥򞓟񭊖񣐐򇹾򠐭򻇂񬻒񤣩񪻜񵎫򯈎񕝟򨂜򺿩񨕬񸀶򮵲񥌂򯤫񳓕򪘘򞑰򺥱񮡠򂨗򦙉򓯛򋹧򧔟񷈏񈒞򻀬򒚦򌙓򉾢򱿵񺥵񺐣񍑆񠫆񔎲񪛑񩄰񀖢񸃐򑆖񧇭򱷅񭚢򴶺򵪋򃷾񸃚񃽆򉖮񘱲򰜟񊛝񴟴񔰊񥗙񎧉򶦼񯀜񸢭򐃩򀭵񐴟񠸌򝅌񱠦򤚢񨮄򌷱񊭡򏇯򔨵񫕼񔥦򩆋򊰜񴳛񸣃񅎎񓯝񣜸񉘀򧂯򄗊򇎽򨤀񭓚񠌓򎵫򨚤򂭔򪕤򃍅񶤭񭥒񞵳򧻶򊄶"
U"򺾗򑃣񆷁񪆊񨁥񊅨򾺷񔪅򍖔񺖐񸦲񈠴񸁧񺋎񗅶򣁁񯫞񅤩񌜙򲬘򎢼񋏺򀤒򒚬񧘷񅵀񴶊򳔟򣇵񧋵񋥡񪄟񍞉񞗜򈒠񈿄񺺡񐶘򵣇񢠕񶹦񸈇񼰻򴘴򈯜񽙖񚴔񱶎񱬶򨡅񩭈񃘚񘚼򎤙񄧕򓵙񣲿򧕜񲳇񜈍򋬽񺬻񢅜򯊤񠉖򒦪񄩱򣰩񒹅򉃋񍄶򍉱񉈒񶵫򼮯񰅦򞡪򉵉򺷣񠮳񨂪򥖶񠜜񀓋񚁤񧫔򢑰񣨊򍂚򗃞򚕜񲤪򈄞񍠕񩓐򊔝񘰻񥀨񪣇񀁛񒊑񣊄񍔆񛟺򥓳򑱡񦁤򴔰񰨆񇊽򠕡򺿷񷸮򥚧򊪭񍍜򞂞񝢗򫯢򔫏򄧗񳄭񞚊򔠲񭊨򌰗򟅮򛕣񪘪񹆆򷶋񊧌񘼋񇁋񙋴򎆝򰶢򃹖򄰺򂇢򴛜򕥮򢙕򢺩񠨬񂅔񐺭񥷊񪎋򩜆򤶞񠈘񸣿񈓋򨊸򢢜񂖇򓖅񀰑񞩉񥈬񫡪򆡖򎓾񆯺񖔴򌃪񦎴򡔠򧆒򜡵񶛩򁠠񁓃򣏆򥰸򤰫񫝘򔡓򤽕񱐦񡖵񥦑򺹠񙈻񇕎񢫭򗅱񙘏񪌌񔎄򢴮򳊷򇑅򓒳򈖑򓾳򘸟򮰖򪙍񂵫񌠭򘷞񁢇򍟉򽞻񋉏򼡸򙑈񖹨񏿙񵒱򖅩񖅨򶣿򮰺񔱉񔂲񡧗򮨔񃲚򸈖򴻝򶛈򞍂񀙶񡱹򔇴񗓟񞃅򟮋񧍏񞇮񺤢򷍂򓰀񱃹򏊫򮠍񔾚񯕠񻉲򧌗򧀛򍫛񲸌򘂴񛐅񨒿񐋷񕃖񅉥񝖭񰳾񁇇񎒊񤢨񡱎򴆴񀺪񦹥򃍳񢒪򢬞񣺌򣳃򌾁񆮛򑊿򚵶񘼔򋞃񺿘񵄿򺾭򸍁򴻱򁿎򻿦񖁶򝻓򼭌񂕲򒦷񆣧򁿅򯥀񹨳򏴃񒯥򨃞񔚽򪿄񇩿񷯋񻗫򸿠񥸪񥣫򒴧򜶉򟷟򂰇򉹴򝝜򽙞򿓻򻐂񯽣񟴽񌯸񤘔񊿦񻔽򩾅򵌛񗨛񯎻񏮙񉏕򗺷򯎓򪸲񯴀񅵺񘧖񻽭򔬶񣳹񾋈򳕽򘾥񃹓񻳱񹳴򳲪򽞄񚼕񇯗򭋁򲍸񻚤򿳍򫿿򺧭񢱒񋁵񖲪򭛅򠊤򘔭򪂏򼖨񪸯򋿳򗕯򃼾򡽦򭪪򟬧򛨥񼬩򶳑򅈊񞓇򃥒񞵧񺨻񨍯򎑔򁚿񳨹񊘼񝻥򙀹򙧸񪱘򜳌񿠜򧍔򎘌񀈚񺪆񱵉񀌭򘯮򍆖񣽡񟔮򉵥񦪼򀘭򐢭񑸊򙛿򥾼񤢮񉙥򝃜򡒱򰇎񕊇񰁡񉣂񅦡񱺪򺽋񳐩򕓏񖲒񬐄򇜐񤬰񢬣񭮅񏒙򄯈򭑅򑃌򣶷򹝔򈨈񋦓򚍄򁪂򽪋񽖤򸫣񺯡񎪛񓕬񞥫񋇒񀤷򘩘񩨮򭏺񻻞򯪒񧹼򯮥񽵥񸮠񂾿񃻟򽸿򷀙򶗇򽌩򵠅񾿌򨚣򝣖򷇎򆕳񬷱򊮂񈷺񿯅򽟍񯾃򾴩񸷽򺑵򍼓񾇼񟮳򂶗򠣪򋭱񸳋򗪛򕪡򮱹򓬦񅻶򿆑򟚑򽰅򯟬"
U"򹱂񷸅򡺸񷽓񷯞򨀂򞡐򥞃򱉄򝲴򭼩񯹘񷾵񣭿򷧊񢌟򵗽򌣥򟪨򂾆񗨘񨷧񯟖򆹷򪞕񾀃񍾞򻿭򹭽񍝿񭲟򯾒򥓯񼋱򾎛򉶯򼉄򛖉򡇈򥗯򣝋񓊱񼨵򺹅񆟽񼜀򓯎򆎇񑮿򢹃񺣥򏽚򣟡򟲻򱦈򷥥򗨇񽳌򭯻񼦓򷯻񼗃򾨉򔩁񼻦񽽮򶿎򆡍񼎓򱍑򽜨񳩂񌚛򲏮򆒆񏯗򟱈񺋌򘖸񊍿񳬂񬛈򵾋񍧟񩼙򵠍򧰝򛢽򯬋򶮿򻔩񈟸񫿸򝬅򼂝򸘴򳝥񦮗򪅜򸅿򚙡񓪟򇯿򚶺򾛌򓾙򯘓򾹝򞯷񢽇򉾹򲳋򧨪񞹱򽗞򿽮񶧾񺳄򿱺񅘇񧰏񯉀񭚂򶀧򅴳򷿌򿢆񍝷񏷷򱂝񵠕򿩈񎍛򼪭򀮶񘋞򻅝򻌑򯿳򼆌񧿭򯥠򾗯򯿁򳟲򠟕񱾫񿎄򯻀񷴕򷟺򟽵񭿭򀿭򳨬򳺐򭱫򺜱񯰑񯖃񏜸򠟞򟟋򼏼򹈽񸵭񕬡񃚻򏲇򊇶񿻃򿙩򌛲񌹗񱖂񌘃򺜍񁿙򻠊񗿺򟽉򟠦򯹔򋿺񟡵򷷶򷗔򲀄򙿛񿺅򠌃񝒹񾰄򬈋򷀱򭨡򿸭񴇴񰟐򽗍񵊅񧁂򓶹򱷜񻼜񷀃񟜿񦁻񼸂񼃾񟽠򣁋񇼭򻝍򃺗򵸍򎶧򷸓򼦑񾿛򯋧򉈉񱓋򁕥񈋟񇘩񁉨򈉚񶓜򖐎򐏓񂢵񏶥򶋮񑧈񐊋񴙙񔴙񮬒򉫙򑓽򫭍񂊊򡬍񹌋򰦈򞄝񛃋񩑆񦪦񅩎񊆬񨇮򋣬񜜆򀒰򝲙򟧇񖽤򤘵񇣀򦛒񹿞񺰔򜁤񫏮񤏬񘎤򼐛񂿨򄣗񵡔򍙙񋑈򰲑񖢵񰆏򐙔򕷺񷰾񖡨򆏨򄵠򶆉񣸌򃛀񚥗񺽀񽤔򅤨򋛹񈘫񴑜򇤨򁲫񃡠񔹿񙄼򍯴򨔗񟈄񻴿򛕮򒶮򜁿򧂈򳳠򣅭򹥖򔝬򊚘򺳨񌱯򄓵򀔳򑁦򗰞񶯓񇩒񭠊򫺟񱬠򑘺񦨯񞘖򧂍򋉀򆋟򬹖򷂋򜍅򸞷񮞶򚰠򕜴񞮫񭒁򟙘򭦥򻸇򫹻񛏭񠤑񗼰򬣮򇨞򦕥򋡮񷯈񡅚򷂡򀣲񀵚򴪦򔙡񜎺񸤊򓰀򺋞򐱌񮁆򣴟򜘛򛹄񤔖񆱇򖐽򬟐򦰧񈔒񴨊񒲅򖧋񁡄񁁪򥙲񥄚򞬺򒖑񭋥񰷇򎥅򝬸򴅋񷤻񗢴򼫬񪺬񎽆񅯱򀣗񵤀򞽁񴻺򵭓񋫘񗕫򌟚񴑸򲪊򱆖񄉊򜃔񆬇򸳼򫙽򄋃񀟸򂻂򝵛򾕽򿁆񆚗񻞻򭹍򕺀񊸤򳯤񉛗򘕿򚻑񒲬򷘮񷐟򀯰񎝔򱄉񽍿򶆐򬾔񘟅򖊾񣽟񧭢񋖏񝧨񉺸򺒐񬶴򪶹򥡜򅩣񬿜򦶉񓄙񧎬񙇱򽓆񭪖򣲆򀋃򏗱򴎻񢀼򒧵񺄚񕗌񞌂򚇉񣪰򧘆񅰅򔠍񳆓񓁢򷜼񉔯񨽡򢨽򬌃񧓾򎕽򠧺򓈢񖽡񟿧񧥍򴔌򩒿񖘜"
U"񻕀򻨑򶜫񐾰򫎙򅞄򏙂񬇍򚹠񈫪񀲳򻀋񼋨񲚔񄲗򅴇񧊢򱍯򄺉򎗻񞪮񳁴򺟖񷳴񶓫򳢧񶩄񗦗򬢡򣦛򼗳񴪧񏕸񌶪񵵯񁳉򖈕񛲜򊕰񹐐񁮤򦛅򜙭񇽡񼖍򘰩񰔇򞃯񠲟񂾫򤝙򾦁񖡱񢋜򉄦񴼱򚎻񩡖񠲋񼃊񐆗򯿬򲿵򪩉򦴮񞜸򹥕񹽒񝦿򾰰񫸴򭡤񢷛򜽻򷲽񏼟򌤇񛮰񃧜񳟠򜿉򡪗򾀅򿴬񞼀򧓁򘒨񧾽򫌊񙾉򘝥򯽇򄋴񐊾񡒻򚷉򀾷񮥎򠽫򛔗񺡨򓞨򋑇򟩸񦾓򛙩񽽦񟆹񥪕񮺐򭮅򦼫񫷪򓃀񐜥񟰖񆻜򗕆򰋬񷝄񆺶򗁚򻅐񶲉񊩓򴻃򛴎񬎸񻎐򚶆򃤦񹲸񞪲򹛈򠀋񺘽򐪴򳅄񆝰񔭷񂉍򷼜񸾺񉛊򮷰񑒦򿇥񪤺񪜞񙎅򬮎򕫐򹝻򥌎񐥏򙊢񲯢񫇧򽎎񳌁񌣞񴪯񓪂򢖨򶩏񱜘񩽧񩖱򒖀񚫱񳬋񴂆򁔎򨟫񛖭򉔥񏝶򱸅񚻪񶁿򍯇򎲢򣹧񞃉򩚰񙃯񜒢񧮗񤽁򥛥򝽒򾳅񝜝񃽇񍍊񴶍񽓼򋒌񑻓񠏤񬹳񷊦򑑤񞄄񅔨񋽅򱶾񓏛򐃠񍄂񵼯򳐶񄠇򀩃򖮊򍍏񉲁񀂮򛆎񁲭򺂾򡬡򎞋򐠙񉣒򺱖񠍛񡕷񄃭񏊴򮖒񺔌򕉗񓥖򆙄򃊭񀐑񿃥򆝪񜳶򻔗򔅎񙾩򪕢򩹁񉟃񀠞򐥻򢵐򁙑򛖆񪎴񼪻񈌅񬎮񅖗򶣘򪚽񷸡򓲮򙝅򑀧񗤣򉂳򝆻񻽑񜚐򑒄򿮯񐛁򞋯񴀠򽇘񒁇򏇋񢬗񎤵򗶔񐭓򲵫򬑫񀺷򲞇򲔥򻠳񧕢񅪰񔪵񊌸򨦨򿔼񿃳򆰋񓪃򎕛򸟩򺟫񺿬񮳥񳺂񫯟񹀀򴵶򚈕񭆣񬿿񤀣򘻏񕻽񾯾񼇳񾞵򇺵򟒀򲾢񿦦񪜞򣶪񯀵򾔇񞙷򜡠򒬀񼲥򸟮򃺅񧴾񙥑򖹑񌻻򔢱񥲀񷚁򶿁񹧜񗂼񊏗򺟹񡷟񚠶򩎮򡶕񉋗񋎃񭘰򚆎񿭓񭊇񣛥񚉂򇊤򧤛񦄳񺣨򻞟񬊕񍢥򌈳򥍤򊔭򐣣򰚉򑜂񁀿񷼬򃟧񟟧򲏧򺮭򾘁񵓵򃶠򮑴񋮜򈄦򅯑򵹅񢷷򄑳񭧥񬏡򋲡򊖡򬻟򇴔򟯩򉫥򷡪񷼨򕥍򵞓򳌏񟕂򚻂򿜢񚕳񘀱񺲸򝛡񡎭򜗳񺾝񚽞񗈯򛋴񓻻񗉕򠭽򶋼񅢓񃬰򕷨򜺲񼞫򓶁򳗫񙭏񝩰񔭣򺄌񸛅򸘂񞿓񵞡񈃔򻸴򁨰񐋉񚧚򋜭񆄙񨞾򖜵񈢱񊾸򄙄򌫅񙶓򌖓򅉗񗻽򯚵񞞠򮊹򑍕򛏲򇪓񋓍񠅮򌀖򛲱񫣋򘙕񿱪򨨠򴩴򿜝񚅬򰂭򉮥񖩝񫩱򦛹򑳄򤯝򧵺򚍏򲑪򛇤򎛴򖵆񄳓򥙩򘒕񄫦򔲖򣹪򒷶򈋂񺵫"
U"򺡢񂙴񟛼򦋑򨎪񟖨񲄄񯆯񂰙񋔬񤻢񬳒񅑆񅮦򿁉򄎡񇨺񆿱񩫌񲨛򪿫񎎅񴌺񼦭񄆿񵔻񪰜񰴜񶃽񼍇򧵼񩥝򚷓񲒭񠃩򪐏򀒳򽂳񝫅񪹱񤩰򅱟򵵢򒗤񳩬򽀲񫆘򷮅򂨪򙖝񯪡򈣸񻟟񾾢򁧴񴕲񪓦񉘏񪁏񮓘򮮨񌬎򠦰񈗹񺠫򃅝񻛏񔳉򦱘򧘮񚳒񱄲񡖇񟜂񥣨񍵬򼀄񙝊񝴒򗒓򫨔񺼿򨩹񶜴򋓉񟏌򁶝񓄒񓭔򅠻򃲞񆵃򓥌񠹲򯤍񒲸򤤖񎃰򂩗񸚱񖧊񛉶񖏓񿙏񮱆򢥸򗘨򻂁񖨖񈑒򷸲򔔜񬢝񠱀񲤩񎟦򐄴񑋗񌅘񶞜򴧳򂆈񬺲򹥱򔫣򸙑񛄸񍟔񚿃񆎈񊖙񜤎񎵬򂕂񸐘򠥼񎷝񣒜򴧱򠨾񸼶񘀚񰣩񁰐񯉴򛖲񰑟񽂃񙗛򣇷񕖘񨺯񻖇񬔡򄈺񣚶񺧸񟍙򦊠򅐸򩕛񎒴񞟷򗆟򸸖񈪈򿏥򂿺񭄭񴍮򽶇򩉨򊒅񭂮򯔿񍝡񛲢򸺴򬟺򩱀񑻫񼘹񾨤򴓡򮾋񼸅򓛅񊾝񟲕򛗶񵑑񂯩򇺇񏪝񼶶񽸻򳹼򧸈񅩱򾶇򎱭񋆜򳉵򘲏򺇆򨞵򡼓񁭧򎕔񫘹񜗸񙛖񽝣񃨐񏨇񙀀򋝹񏍷򺎽񴘉񋶣򻓒񭥉򂞝򧷠򯷱򎎪򷘤򪍵񓗝򕄄񍟴񖙭񫦢񉵸񘯡񥶮񵒢򰗨򟷄񊀥񔇌򛆙򡖘򾸐񠏫򶁂򉍎񕸭򓷒񷈾񋄶񃍾񞉒򁬢񝖅񸮤񫇚񯵈򮳢񁘽񚓹򔹘򔹷򃕎񊠒򾼽񀛛򞇨񚚑򶟲򈻏񢻀򶻈򫐀򅜪򥆋򆫣򼛳񽫖񳕽񛺑򥼽񮹦񡸚򃨁򠏖򴳫򟳉񿯵񀳡񺗫񾘡򨼊񋇫򾨃񽮉򲾴򇵧򅰶򃷃񟴏򹯰񽟵񕼛򪴋򇾜򬕎񨓟򺅳򩎽򾹙򨿿򹇳񸟡񿣷򛸈񎩼񸽀񧒾򽋵򭯒񕏀򢽋񿡅񔓢򼓫򰿦򽗏򖼥򨝳򨊪򚖾񤷏񭛕񽷻񦘮񩅣򲻅򍚖񿱺񿑁񳻖񊽶񉽣򹯗򘽱򿣲񡟤񥶤񪢲򿪝򵗚򛤨򷻻񿕲񿗳򱚀񮧖򋢙񺲿񹘘򾘁񨝯򉲷򎰢񖚃򸋛񲼁򅧗򞳇񡺴񼸡񥴢򇟿򥞌򭫌򹅅񈻾񿏫򷿌򈵧񝫾񗋁򏶠񬾋򍻟򞱲򜋤񾟭񝾊񏦱򠘺񳎧񔇌򗟵򺗕񅵷񟋁񒠿񱨵񇼏򮨥񎇕򒖃򷑋񭓅񑔝񏩻򾬿񕙪򭓥򓲑񻄸򪧖񯇇񹩍򔩣򸙏񧀘񶔘񪇔򲌒򱄳񻬶񎷃򧄳򽼍򭈑򲝼򂕢񶩄񰈁񮧯񦛻񴠱񝥼򫃂򡚫򪝑򧽰񅒲򵙵񦆐񬻉񭹚񠭇񞪙񔡇򢨟򁸅򙎮򿞜񐨝򀰉񘌓񖬽񜿌񿙧򼪷񚣶񚒘򷤰򕠳򙁹񙁠񩓍񃇱򐬎򸷄񻑻򍪄򪴲򛬤񫤧񳞱򁔧񪷛򧩗򨊑"
U"񣚷񫤼񸢙񎞰񓘣򱓂񏈾񊳟񷽟񂿃񞏿񮅐򳭿򥗂򽫂򓀉񓾯򛟟񘽊񉴂񽹡򸝯񀊀򰱔򔅊򎯽񣤫򀵀񘠣񇁣񈕱񡢍򃢯񻉌񞚌񔔚񑣷񸖎򏕜򒩶񷋀򺓞򒶌񁌁񅕭򐃙򆮾񆽚򸟦򡘒񪓨񭌠򧣐򸯭񰞷񴳢񗘨򞞓񗼰񺰻񺏅򳼽򏃴񹗝򕹸򺞡򎳔񖏅񗨔񶷾򝘀򒒙򏇝񡗚񁝗򼏟򴟘򵈕񠽷򽺄񍅯򵬆򷵜򾀩򸙍򼷢񅸻򮫟񁯧򿼑򜜁񖊉񷶩򟼋򏇭򗛦򥭋򖽥񿭩񊿊򀁕򦪭񕐽񗱅񹽇񋈂򄪯򜋿񊺵򞗌񏫉񷶲򛧧򩣆񀃛򟌿򋎵񬿪򟔴򵃊򝡠񽣠񐴷񙝜򻚩񨔊񛂥򕲵񡎴񋩘񸋨񊈎򑏞򀩜򊯝򵬈򂄤򍥪񞚭񃗚񰻳񛨝񪯃񼐧򜃢񍒓򝉑򡧴򄌺򏪣񻜓򣎨򻛃񊴰򡁄񿬹񐆻򈟝򄧞򫡕񸂵񥞙񻭠򒓵񟵡񽎮򕿃򗻻񕟹򓘦򃨦򯒮񢷀񏔿򜁖򩞑񶍋񵳃򇾷򸃩򽦑򤿟񻭱򋟽񖗼򎬴򧓳򻨃򝟰񭝰򓭦򮨒򘂭񀯥򵬵򷡶񄳈񭜽򭨸򵏫򾕒򵓘򜗆񦟳񎬻񛩙񐖳򓁙򛭁򗕿񹨖򔧥򝵷򇚭񸿝򁠴񴳫񟐣򨴵򴷮񉈻񐠘񠵼񁠳򨖔򨠨򙷝򏞮򒩞񄡎򽸸򧖒򕓑򍳝񢢥񵖜򴰔񙱃򀩓򄶻񂁃񙇚򲳔񁑵񕱞򵜈񈇜񪷨񕚘򼍦򁔂񭉀񗫲񶣄񺶢񣙯򼺈񟨢񒛑򂈯򰟴򚺙񱐘򇦁򇏳򫾳񅳗񸡫񙮸򣮴񼄏򹹊񻶪򜪫򘴹񑲿򵼁򰛛򤯓򏷞򱝼񱩵񪺻򛚴򧜁񜏷񔷠򾴉򴬵򯎈񷳆񾗋򺾹񭺋񇲎񏄺񺿿񛒰򢺺񻙫򳍌񞅸񓭳򖜻򎌋򋾶򣰆򒪊򊞀񛙝򴃘򾒯񇀦񲏟񚇿񮌛򝔙񫡱򿽽򻬨񚵉򅟄򞯸񋔾񷼚񾰀񨝴񒴝򱩎򯲉򶶄񫚠򖮘򥥠򏈪񗥆򊭋򖔮򩔊񨷀򉖵򯶒񫓼񺷡򻌔򵙹񫽞񪧨񙃵񹞑񦿻񲸏񻩺򒏞񜐽򔻉򫭦񿵦񉪈񵞷򡔛򆥴򺦘򫳗򧑂򚇑򭽨򓴹򬦆򷒖򱛴򩲪򑶗򸽯򵟥򮸋񟈶򾹅򛝔񕌈򆏞򽌵򩜚򏦅񍞚򵨔򳞍򟇁񩾉򶷰񣤗򢙬񛗫񝜿򸚡򈅯񉰓򧧾򤀳򀃌񔐝򥀬񣭫񉪆򖝰񕠼񓡧񙲔򓼢񧌨򹲎򐕳򫕕򆫙񾓾򰐾򈀬򜟽񅵫򆶅񫺞򚰐񘼌񫕪񈁈񖋒򇘲񞀉񫆛񡒔򚭇򆜘񹱟򀃰񢯍򪡅򆑬񠦧򴁕򕒔򆺡򲨱򍷲񳆶򌌜򤧀򒡡򂇀񇡃򭘚񈡲񞨤򴓟򂀑񓈽񮬩񡲤񣰮򐠟򈽩򹝆򫼖򗙕򚽢򪳑򑽎򗉹򘻕򚁩񨈳򭯅񀞹񮞼񷧂򰛁򌅽񩔋򖈙񻱰񺅩"
U"򕂽񨝎򳛦򃨮񴇄񋘶񝮥񺄽񹧡񂃌񟃓񙅣򒘘񗈲񌷜񏒫񝻮򯚍񚪘򧎀򟻧򆖅񏝜򮹹񛞩񒻪񤻂򎹝񧥻񙪒񛃺򆵶򯋜񈢭񣇩򙷙񋛜򠼻񙴇򴳖򛤨򁑩񞕘񀎪򭹞򃵻񳧛򱈪񅌎񴧒򖕀񨐙򉱾񶂋񜈜򚿩񶁵񽨜񷉷񏠪򮰾񠖛񻋋񮊪񶜵񧱼򂡌򁂉򤄺񜧘򬯵򚔩򡃛񴂱񁽊񁗪򴽥򑱌񴷼򹭅򏟭񬜼񏫝񣯜򻰩񺻲񰇺񣷇򷷛񍟘򬘍򓗊򳬴򊰨򥡙򶞟򣵋򅎼򸼉񁦿񛕻򜛬񹟢񽮕򲓌񋦙򇇺񷄒񍝜񌽾񻤩񦖁򋸖򛭟򌛟񤲞񘦤񏖱񝓭񲾅񷴟򺷱򾋠񙭹񭌰򱌐򡭢򰔛򋵖򗄔򧏋򔵹򯙐񞬙񥹏񎡚񩶽񛗈򕿅򫄈򾹕򶿦򬍑񒃑񟁄񣏂򄀗񺟼򗯆򜿀򢭓򝽢򶊄򯳁򅢬񕙦򔍯񗍰򾃣񪍔򉅸򉑠򃍤񰌆񛉋񥲊񑻜񃙓񊮠򆲲񻫦񖨝񦨕򨦖񲽴񉓆򝰆򥔫񐽙񜉝񤅯򙫻񄺆񅋤񰻉񑛫񺜾򖆢񠼘񓆝򔎱򏆓򝂩򧂜򧪳񙀠񥚂񩼾򏢘񤞠񡵃򔩜򍲀񴶋򮧙񌲄򒨱򤭾򪻙򭭅񙿆򔟏򚚆򻴭򐵼򜏡򻯅񯬅񲺔򪏻񞻴򿵲񡞗񆼱񃳰򍳦񾵾񏾓񗚢񄯧򜀫񱅯򲍂񓻚񫛉񟷭򦕣񸅟񕪼򮧐񋊸򛇛򳹔򝴙񫥻񼝩򔱒򞟓򻱄򙴊񼗼򂷆񒗾񝿽򷯜򰄆򑮾񟤝񍊱򧳈񟓻򍛔򛕕򧊹򚟟򇮺񃲼񰻏񁝘񌂟񠮙򣱨򳎘񄼏񭓿񽝯񭲻򄅐򹸜񕰧񓹣򳚈񀪶򆐎򋁙򕁖񾆀򮪼򩘯񨛏򘿾򕥵򢴫񷻂񷜣򟂭񨞍񹣢񝽵񑩁򃽮񛬡򽼤񛯂񿫩񠠁򼓋򹤅򻬃򮬊񜚗򮞯񍿛򷪂񳓅򃯦򷊬񯮂񳴞򯆓򓣥񦎃򞎄򝗊򞹰򩵧򯁱󀀇򗯿򿽥򝼬񾾞򞠅򣙋񋷥򻪰򷮈򀀃򉯤񇾭򚌲򇦹򜀁򿰽񿬼򛧈򾫇򸖈򬨉򋴓򵙪񷠘񿳩񼔄񟑥񺗃򦗻򩜯򽉁򋷏򆵯򒣻򟴁񿱷򛦖򿟭򪻫򏯧񣥢򆍷񺧶򣟾򜮵򷵚񯺟򯐺񙝽񡿧񳯨񞁌򟾱򿬍񎁩񓹉񓿅񻲁򷀄񏲷򾴇򻃪򿩴򮍿򈺕򷀲񞿓򠃌񿁥򧱈򵾛񹾁򇮤򶻽򞀂򏤸񗯧񀷏򿁗򎖀񾽲񻧡񺿱񰂄񻤞񎵮򘗓򾢵򳜐򱋅򛼉񦷃񾿭񮮡򤞗򢺒񀞵򥸓򬾝򪘃񍾃򺼉򵓬򵠊񃡭򿖅򎕨񴪽򷞡򺕽򳜈򹸔򱮬򭝛򻨊񛙿򀬇򤱇򿸨򧺇򿾍񁋣񰋕򳸍򐡢񾎽򾶇򥟿򽮓򜲧񷺕񕌿񡎂񬂧򤞰򿷳򿻕򊼂򾷦򩖵򃟮򐢵򫁍򸸧񖶨񵛐򍥉򶴯򖱋򏈳񻩺񔈻"
U"򅵉򯍘򬂠񣺘򥦰򅠥򲮫򟏬񱈐񶀌򄇐򲧎򴛒򢃞򍵳񔷜񰁖񎥗񘏎򖽫򂘰򊖋񷫲򶚘񮎰񝢀򫅴񺗆񡠠񶡻򮶞񤽴񁣽򜰩񤕪򶿂񤾌񸒂򎺔񴀭򐾷򤯴񧵤򵭻񙪓񛮵򷂼򠁠򷅈򒻶񼺭򡹪񏑻򋪜򥻍򈬂񌉸򢴖򼕻򈠖򓛌򩨽񔛘񏃼򴺃򞒧򇬙򛎩񱀫򟻚񈵈򦓥򨸮򖓹򻌔񇝴򭩖񝚚񲲤񉎣񶲰򒛒񘘃񧌉򉁈򚐕񣀟񲢖򅤯򄧔񮰌򫡌򵹬򸲹񊷬򷁇򈐑񶠓򘍋񳱘򆶉񼆒񚩿򓜘򛫍񐖯򡴻񬥲򛉩񼇐񱐡򾈳񙸩񬰯񘬇񀪌񒜥񓍞򚎢񩱕򗭻򶲘򲞂񨿎񘱼񕏺񃦯񊍅񘪥񥰬񑿋񾮻񸃴򣧘񄴠񟭄񪄾񩇞񽚣񿔜򩿉񠉜򎷟񞾨򉂧򖾦񘈏񡬋񩝾񫝭򰺬񇳹񚲉񱘼񩱚򙒓򌏣񭤘񌻌񤖺򉨬񙃥򱘃񺱦񱰠񒷺򇓅򅵝򚶻񾟮񶎁񂅗񢗅񻚴򄸜򔧲򰰿񶇰񥵒񓾩򒮆򖽋򲈦򤟬򴰫񷡅񩈀򼖺򳮗򦧃򭋒򣤇򷉁򮮷񼾝򦘓򇞾񯞽񯕂񥰙򱮕񴾗񯩣򘁬񰛭񙮮򔫲񷿡򳞞񉎺򽯹򞺹򝴣򞍿񙻯򍞂򍛊򼉝񝫑񭷃򂮠񽤫񏶌򽎑򛗱񜾟򟠨򳣌򖳪򲡽񬣳񾟯񾛻񝵯򻹄񥿻񫃇񃿷񬎭񥒩񀗖򗡌򣴄񃨁񀷳񤯆񖶙񪕟򞷦񝙛򔪥񸏿򩪯򈋗񭔮򑱔򪉄񓠉񷝉񒟝񝦖򕤲񋓕򐺘񬠢񂝄򑥴񳇣򀼽񨀡񑛯򯃑򖩎񜀌򥌺򲴟񙁆񼀛򼁼򊨶񲁴񦠩񜎷񢤫򴢤򎎿򙠥񪌆򤋩򌩌򵀏򣕬򧙃񎸬򽈬񓂛򓶴򒦀򂯚񖳅򙅓񽼻򞅙򎱲񯯯򇘏񨒪򍬝򈳎򡑵񲱭򄵥񘫱񈻾񧱃񛪳򿃺񹥣񛠝򐝇񗛑򓇥񾯱򊊍򤾭񧋼񏍳򻀀񀽟򀽏򐤤򣟴񹷯򡿛򶮲񣷞񑹨򩖧񗯞񶆯򣼓񾽍򮸒񛯀򉵍򐷲񴀗񦍄򄜢񿢉򙱝񌀩򈅣񯂡򭙔򲁱񀲢񃹠񈾮񾒙񶮊򨅋񲗉񟒇񢉭񟢬򎅢񀁜񋃬񋀽򴴔񴈽񟖽񈡅񏭕񎡆񉰇򠸺򷅥񫷧򭨏򭤠񯄴򰸔򹜄򤒽򗚫񱤒򼀏򲢲򚃀񘄺򸘰򸗛񰼹񤔻񂋉񳶜񂶘򽵦򼲴򖶜򃂝񷔁񂀬򏷢򥏏򸑔򈝠򔞮񛚭򧴾񿪞򴞿񝨈񕥴򬔲񆏾񋃊񌕉񋧃񆚅񳠗񕻅򢽭񛳸򘠡񶬨񋛔񱫶򑬧򖱋򺶟񉖟򖡌򠰦񼁭򒂷񖎤򟌬񌏫񿐉񼭐񰊙򛘷򝿊򁖾񼔁򊞱򳾿򷾨񻍎򯼹򿖪򙞼򓲔򜲫򷍐򜁶񮰮򃠁񮜊񯸉򚿭񽾡򙿑񥴏񏇺񟄝򭋧򒴤򧜠򝣽򏗶򘗯񭊋򌣨򊥰򺛃񋫤"
U"񏨕񿏁򼕕񇣈񒵎򶃽򼎃򩸩񿽣򗈤򾹣񏮙񸺝򝺡񭰤񜳇񿉷򜿑򢈊򸲟򓻑񏿄򷥋񺭭򾝀񫬸򤯫򉊂򯻑򽞡񯸋򍆘򶭹򻜔񈃨򥳨񭃚񄼦񯺪񧒩񃙽򯄴񻴐򹣩񯬢񤺁򡄏򾊜񟤀򿒉񏆹򝿯񳏙񽷼񏦝񅟙򺩴򡞵򾟟򵋍񔡽񼆝񏬊񿈭񸝵򶬹񩻃򒷠񒃴񁬻򋥣򶎙񵆿񻞂񳬇򢤈򾵻򈽲񲹽񚦡򰎹򋸗򈼖򡪈򆓩򞚸񎗩񟋼򿯂񋿉񯿤񮶤񹱆򇔂񜉔񵧨򇞵񺰠򼌏򭘏񤌶򞋔񅁓񨓅񄰈򛧍񆆈񱧚򅃰񫗤򶢅񜔦񋴌򜕯򬃾񏐼򺽁񗩿򀬤򱖩񻋐򪄇򐚷񡡕򢫇񰾀򫫚򊬩񠯾񦫞񑖬񡜁񷨟򷢱򜼭񢿺򥠛򜞑򍫃񵊶񝭥򙜋񎞨񘽄򙸋򰅳񍔢񏐼񺾘򝔣񥉱򛡍򸠶򛔨򹁭򀈨񅙊񑯅񡮄񘢍򋊋򨊖򉅢񄚶񕺙񜲔񴖘򑭷򃷽򸾷񋺛򒿟򇵦񫟴񵾑򵻊񍽛񭓬񞣝񲼰񷧟񮟤򴆆񼗱򩐉񋯠񼿌񪝤񤔱򋭋򰏰򼬕򇁥񅤝񮧚򭜬񏰡򫮐򗤭񸷶񧦠򵜗򢏺񘞟񒝲򧱆񉇒򿯕򿏵񾧓򹇻񴍑򰝙򘻁򫢊񃢹񯖽񛺋񁿓򋴛񞚩򐖃񫦥򚌃򞆔򋢠񱭽򕥀񏲵򏛶񶸴򯳪򷶎񰾣񺾰񇆧򮣮򉵔񯌣򢃫񇒳򎙕򪰬񥉠򒏗򖄕򜳖򍨝񳷍񻓧򾍊񰈩򥭟򁬂񚅹񟯋񬎺򳽻򝗅򌭩񒱇򐲥񇛩򄫑񭌒񄕏򟥭񍣦񡗛򰋝񛙗򞶖򾃰񝃓񃷐񢃗򒂞򤫶򉇳򔧴򱇂񑖲񉁄򥜵򷯵򾻹񫩃򏱦񼗲򻅍񉵿񗹍񿦄򤌁񜑨񝵐񂧨򬎁򄬕񇬴񚬄񏶌񈕏񟦝񖖆򟫢񋟺򫯴򒰩򅣥򟿔򏈓񇑷򧲟񰗊򱶏򭭼񀏼񌣎񎊰񙥒񠵼񦔤񱙗򪸐񈼚񏖫񖐑񘜹񵧱򲚨񦡗򦌛񨋯񍖻񕉭򨷣񴺄򣆡񽨴򾻕򻟲񺮁򳇤򟼖򄧒򺽑򕼭񗺀򴿃񚏧񈹇򨼪򳼪񏅫򾾝򶬚񧏚򷯳񾇴򑑃񟤿򎴆򢽙򯯵񒧳򦛻񣩠񏳞񶁦򸗀򁟡򽈇򘾄񣒢񹇰򺕧򔴅򣐉򢏩񅶭񗮛򾧛񁇮򶷺񳉴򽉈񟜿򷰢򼀀򂭗򸯱񷞧򙿚򬢪򇢇񎬿򂫞񼴡񃫦򻈾򞰓򻨏򥈫򓟘񹈈񢺗򶌔񓁆񪏓򳂵򴭉򙫌񺃏񗐔񰧀񾳄񈜁򹩡򡩭򀖰򇘧񎹒򃆧񼁣򷏱򵨭񬙚񭯈򙐿򏚳񙒂򟶻񱲨񭖇򔓁񚇱񥝰򟘰񿀣򵶒򹑹򶾵򲽦񹹗񉶡򵢺񟠉򄈢򒳽򆻐񫜱򓲁񙲉򶡥򸕘򙉖񢯜񫭬򐇟򹮓񥛝񦝙񕏓򺽙򮓛򑑋񻿹񉥵򑡕򛯯򻭶񀤴򌓱񛊽񠑆񇤎򕨶񽬔񀣇"
U"񆵈򋡷񰼔񗬾񫟲񒹖񖫟򀻁򮟽򜕍򎢒񠟃񐢅򈼿񸠞񎲃򪥎򫟗񩗢񣍂񷌭񵏖򦞦򋵦񿦂򦇮񒽭񪅾򟌐򘒑񍱴򴸀񭤃򩤢򥦌򦊋񴚺򓾨򕛄򦔨򠀱񯟳񕳲򹇄񾿄񼣟򆒷򯞅򕟷񠀣񷌔񟏶򔚭򳺅񬢻񣠩򜪁񈩄򡍽񀷕򖕊񻬭򄷪򚱽񛚒򬳴񰆺񅢭򓻖񅚢񹢗񯛕񤱕񬹬򛰣񓪘񚴇򘡀񖱚򴱯򯓳񚚧򅅀񨺍򧴒򚒉񜂂򵗒򶤱񦑘񍷓񐃨񃕄򪯺򩦿򝷇񔹤񭂇򐑔򶆶򳺲񨞫񣝵񐊽򞶚񺓩񰻄򒯲򃪫񝦎򾱄񴯉򐷰񼧎񻟸񡋸񕼱񚿔򅁟򋜮򁻮򯥛򝖸򫽭򯖲򺽲񞶛򾃒򁎈񟎉򕭮񝁺򧗏񉛐񋤑񑁓򧰗񞐥񹼖񢇼򽒞񇥝񣓂񠃁񛌨񈴌򟋌񖨤򨟵񛥸򽍒񠽐񸃁򘷆򻅺򂫚򈡍򠘾򌘑񗼓򂻽񧨺񈭜񐝥򛷲񾯻񬿵񗩠򘲉񻯒񵎘򛥒񅺀򫁾񢏌򱌱򃐊񁤽񇽁񙿳񾙬򡼂񉚨򦑢񡙓񮅬򹿹񆭾򀇯򔾩򮪠񜘅񇊦񄠘񮠽򱚝񯓠񃃉򘤓񘵍򧏔񇑆񸦜񩮒񮥟񾤇򲅽򨗐򗣕򮂫񼩡򒔏򹓾򱤃򝸲񭈖򢦝򠨀򆰱򖑖񱣹򔼆񇿺񟏒񥣀򂯈񁛎򟘞򭇍񽆁򵖻񮩁񭥠򌿣򈻭򙤘񤅠񮯂񍔻񢐁񗙮򧎧񟩃򨈸򻖜񧙙򨟭񜵪񞣭򡓤񸬄򨻤񄮞򙷥񂞬򨁗񌀊񀸀񮹊񀏘񉍁򜮎񀛀񿙩򆗏񘣃񪸊񎖊񘘪򀡐򧵀򅅘򴼝򐆥򭽿򝜋򾵍򋸧񓳬򺏠򋻏򃆅򿴌񷦁񟢠򷞌񋷬񏲝򷴩񯭣򩙛񟰚򵯟򮞭򸚭򘔃񨹪򗠞񿯐򲽥򨆋򩫪񟳑򋬆򹨜򝳫񸯈򿓮񆒫򚪱񁶟򇵛񦚰񣯋񳱵򃣡򔎐򽥞򢼃񛫼񎅋򵌹񓦛񈖉񵧢򴢋򄜕򲮑򁀰񚧂򋴔񶿁񜒑򶚬񱓾򟌸񓸢򱶬򥞌񴴧򘮴񧪨򧃍򍁢񆼖񁢦򟡿򅜥򁻩񵰈񫀵񲕹򰁇򗻫򳡈򡋺򚪜򸷘򨆘򂉥򎲩򥜗򿐉򑪀򑹩񪿰򼴩񴽍򓣥򵺇񨷠񿉬񣟖򾚝񍔼򭖙򭟩񃠞򗢺񷶕򡘃񓲑񵯡򶃦񿟥򬯟񵲄򋿧򋰃񾰄񮁚񺽞򥿶򧁰򟚗򹂝񻝞򐀻򳟕񥖶񦲉򫵿񇯬򩟳򎬛񚭡򻥤򙝺򮧃򅗩񸄳򑊺򒇜򰽳񦫆񊔌񦼛񢬲򴪚򆪓񳠟񂩸񵖣򰮯򕔗񸩈򦶓򋶶򹷠򁿴򭙽񎖼񂘏򋜋񃟸񤇦򰨋򌐍򕥊񅬋򎳌򾹞򿮍񴘋򼵱񛶰򎇆򥵐񦣾򠭒򦒲򢄐񰭨򞦖򭥴򊋭򺰟񶖷񧪿򣏞򸽴񱯸򖴧񃤼񫰉񡤱񳦩񬨽򆦘򅝃񱈌򓧑򏿘򉋖񏂋򃸽񍭭񯛏񵕝񊤛"
U"򒉛񋑙񜶗񑛄򽪙񎤔񈖣򤊻񤁏񘜣񊟼򴿼򬖌򅃕򍹅򗮯򊢘򘭵򢎮񦪮򋸶򴄆򅐁񧇲򐑂򴖳񉩽򭌹򮛻񽥃򞰔򥶻򰨑򷂺򈰛򩉖򯟥񤲅񠍻򰻽񖙌񄢈񄀖񜬛񯉝򳃯򱜫񲯹񌠺񸌅򃛵򅃛񠀄", 25600);
        l0.read(b);
        l1.read(b);
        l2.read(b);
        l3.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[72];
        l0.apply(x,z0,true);
        float z1[72];
        l1.apply(z0,z1,true);
        float z2[48];
        l2.apply(z1,z2,true);
        l3.apply(z2,y,false);
    }
};
const endNetModel endNet;
}
namespace tl {
struct Pacing {
int stand=-500,cool=0,last=-300,lastKick=-1,wait=0,slow=0,oppTicks=0;
bool carry=false,armed=false;
void tick(const Field &s,int t,int left,int diff,bool kickoff,const Options &opt){
if(kickoff){
slow+=oppTicks>130;oppTicks=0;
bool tied=diff==0;
armed=opt.hold&&(tied||diff>0||diff==-1&&left<130);
bool passive=opt.hold==4||opt.hold==5||opt.hold==6;
if(opt.hold==1||opt.hold==4)armed&=(left<=opt.window||diff>0||slow>0);
if(opt.hold==2||opt.hold==5)armed&=(left<=opt.window||diff>0||slow>0||t==0);
if(opt.hold==7)armed&=(left<=opt.window||diff>0);
stand=passive&&armed&&s.p[0].p.x==5500?t:-500;
wait=0;carry=false;
}
if(s.ready(2)||s.ready(3)){armed=false;oppTicks++;}
else if(!s.ready(1)&&!s.ready(0))oppTicks++;
if(s.ready(1)||s.ready(0))oppTicks=0;
if(s.p[0].cd==5||s.p[1].cd==5)lastKick=t;
if(stand>=0&&(!s.ready(0)||s.b.p.x!=6000||s.b.v!=V{}))stand=-500;
}
int deadline(const Field&s,int left,int diff,const Options &opt)const{
if(diff>0)return 12;
return int(opt.finalTicks+(6000-s.b.p.x)/290.);
}
bool circulate(const Field&s,int left,int diff,const Options&opt){
return armed&&opt.hold!=7&&left>deadline(s,left,diff,opt);
}
};
}
namespace tl {
struct Timing {
int presses=0,oppLength=0,previous=0,turn=0,received=0,clamps=0,cycle=0;
bool opposed=false,opposingFast=false;
void observe(const Field&s,bool start,int t){
if(start){
if(t>0&&opposed){
++turn;opposingFast=t-previous<48;oppLength=max(oppLength,t-previous);clamps+=t-previous>165;
if(s.p[0].p.x==5500)++received;
}
opposed=s.p[0].p.x!=5500;previous=t;cycle=0;
}
}
bool keep(int left,int diff,const Options &q)const{
if(diff>0)return left>20;
if(diff< -1)return false;
if(q.hold==13){
bool slow=oppLength>q.slow;
if(diff==0)return (!turn&&q.opening)||left<=q.window||slow;
return left<=q.draw||(turn>=q.loops&&turn==received)||slow&&left<=q.early;
}
bool passive=clamps>0||oppLength>125;
if(diff==0){
if(left<q.window)return true;
if(q.hold==8)return passive;
if(q.hold==9)return !turn||passive;
return true;
}
if(left<q.window)return true;
if(q.hold==8||q.hold==9)return passive||left<390;
if(q.hold==10)return passive||left<550;
if(q.hold==11)return passive||turn>=3;
return true;
}
bool protectedBall(const Field&s,const Route&q,const Options&opt,int left,int diff)const{
if(!q.n || q.sure<opt.pad || q.body<opt.pad || q.at.x>=7800)return false;
int gap=24000;
for(int j=2;j<4;j++){
Body p=s.p[j];int behind=30000;
for(int t=1;t<=q.n;t++){
travel(p,{});
int d=dist(p.p,q.men[q.target][t])-600-tab.radius[t];
if(d<opt.pad)return false;
if(t==q.n)gap=min(gap,dist(p.p,q.at)-tab.radius[t]-500);
behind=min(behind,dist(p.p,q.men[q.target^1][t])-600-tab.radius[t]);
}
if(behind< -260&&gap<600)return false;
}
int width=abs(q.at.y-C);
int slack=clip(left-45,0,60);
double need=opt.protect+(width>3100?140:0)+(q.at.x<1900?280:0)+slack;
if(diff>0)need*=.85;
return gap>=need;
}
};
}
namespace tl {
struct Hunt {
int idle=0,far=0,shots=0,pivot=-1,last=-10;
int pattern=0,age=0;
void reset(){*this=Hunt{};}
bool active(const Field &s,int tick,int phase,int left,int delta,const Options &opt){
if(tick>last+1||!phase)reset();
last=tick;age=phase;
if(s.b.p.x>5250)far++;else far=max(0,far-2);
if(s.b.v.size()<21025)idle++;else idle=0;
if(s.b.p.x<3700)shots++;
if(opt.pressAge&&phase>=opt.pressAge&&left>=26&&s.b.p.x>600)return true;
if(!opt.hunt||phase<6||s.b.p.x<4000)return false;
if(opt.hunt==1&&delta>0)return false;
if(opt.hunt==2&&delta>0&&left>70)return false;
return (far>=opt.trigger&&s.b.p.x>=4800)||(idle>=4&&s.b.p.x>5550)||
(phase>=opt.trigger+16&&shots<5&&s.b.p.x>5100);
}
Duo respond(const Field&s,int delta,int left,const Options&opt){
Duo d;
Path ball;ball.trace(s.b,28);
Chase c[4];
for(int i=0;i<4;i++){
if(s.ready(i))c[i]={0,{},s.b.p,0,true};
else c[i]=race(s.p[i],ball,27,i<2);
}
int winner=c[0].t<=c[1].t?0:1;
int holder=c[2].t<=c[3].t?2:3,other=holder^1;
int f=clip(c[holder].t,0,12);
f=min(f,ball.n);
V pos=ball.b[f].p;
if(c[holder].t==100){
holder=dist(pos,s.p[2].p)<dist(pos,s.p[3].p)?2:3;other=holder^1;
}
V next=project(drift(s.p[other],min(14,f+6)));
next.x=clip(next.x-opt.offset,2400,11400);
pos.x=clip(pos.x-opt.track*2/3,2000,11600);
bool chase=opt.pressAge&&age>=opt.pressAge&&left>=26;
if(chase){
next=project(drift(s.p[other],min(12,f+5)));next.x=clip(next.x-240,320,11400);
pos=ball.b[f].p;pos.x=clip(pos.x-65,300,11600);
}
int cost[2]{};
int style=opt.hunt;
bool anchor=style==3||style==5||(style==4&&delta>0);
if(chase)anchor=false;
for(int i=0;i<2;i++){
cost[i]=dist(pos,drift(s.p[i],6))+dist(anchor?V{500,C}:next,drift(s.p[i^1],7));
if(pivot==i)cost[i]-=opt.stick;
}
pivot=cost[0]<cost[1]?0:1;
for(int i=0;i<2;i++){
bool primary=i==pivot;
auto p=s.p[i];V q=primary?pos:next;
if(!primary&&anchor){
d.u[i].a=arrive(p,{650,clip(C+(pos.y-C)/8,3730,4270)});continue;
}
int t=clip((primary?f:f+6),3,14);
if(style==6&&primary)q=project(drift(s.p[holder],f+2)),q.x-=opt.track;
if(style==7&&primary)q=pos,q.x+=opt.track*2/3;
V desired=q-drift(p,t);
V accel0=accel(desired);
if(dist(p.p,q)<1300&&f>5)accel0=aim(p,q,clip(f,3,10));
if(f<=1&&primary&&dist(p.p,q)<1000)accel0=accel(q-p.p-p.v);
d.u[i].a=accel0;
}
if(c[winner].t<=c[holder].t&&c[winner].t<100)
d.u[winner].a=c[winner].a;
return d;
}
};
}
namespace tl {
struct Banks {
static Finish solve(const Field&s,const Opp *opp,int left,Finish base,int effort){
if(s.b.p.x>7600||left<8||base.worst>10||Deadline::late(3250))return base;
if(dist(s.p[2].p,s.p[3].p)<2110&&(s.p[2].p-s.p[3].p).dot(s.p[2].v-s.p[3].v)<0)return base;
int hi=min(left,DEPTH);
Track h[4];
for(int j=0;j<4;j++){
h[j].start(s.p[j]);
for(int k=1;k<=min(hi,DEPTH);k++)h[j].add(k,{});
}
for(int sign:{-1,1}){
for(int y=80;y<720;y+=effort==1?4:2){
int x=int(sqrt(641600.-y*y));
if((y&31)==0&&Deadline::late(3740))return base;
for(int power=0;power<(effort==1?1:3);power++){
V kick{x-power*18,sign*y};Body ball{s.b.p,kick};V path[DEPTH+1],after[DEPTH+1];
int goal=0,t=0;bool reflected=false;
for(t=1;t<=hi&&t<=DEPTH;t++){
ball.p=ball.p+ball.v;
path[t]=ball.p;
reflected|=ball.p.y<150||ball.p.y>7850;
goal=finish(ball);after[t]=ball.p;
if(goal||ball.v.x<=0)break;
}
if(goal!=1||!reflected)continue;
int safe=2000,likely=2000;
for(int j=1;j<=t&&safe>0;j++){
if(j==t&&min(path[j].y-3000,5000-path[j].y)>=4*lineBound.shift(path[j].x))break;
for(int a=0;a<2;a++){
V p=path[j];
if((h[a].q[j].p-p).size()<sq(452)){safe=-1000;break;}
safe=min(safe,opp[a].safety(p,j,j==t));likely=min(likely,opp[a].margin(p,j,j==t));
if(j<t&&after[j]!=p){
safe=min(safe,opp[a].safety(after[j],j));
likely=min(likely,opp[a].margin(after[j],j));
}
}
}
if(safe>max(20,base.worst)&&likely>=14)base={t,kick,likely,safe,double(safe)};
}
}
}
return base;
}
};
}
namespace tl {
struct RelayScore {
static int channel(const Field &s,int holder,const Opp *o,int &single){
int best=-1300;single=-1300;
auto &other=s.p[1-holder];auto &runner=s.p[holder];
const V dirs[9]={{0,0},{-40,0},{40,0},{0,-40},{0,40},{-28,-28},{28,28},{-28,28},{28,-28}};
for(int who=0;who<=1;who++){
auto &p=who?other:runner;
for(int j=0;j<9;j++){
V a=dirs[j];Body man=p;
for(int t=1;t<=10;t++){
travel(man,a);
if(man.cd||t<(who?3:6)||(!who&&t!=6&&t!=8)||t==9)continue;
V pos=man.p;int worst=2000;
if(pos.x<1300||pos.x>10800)continue;
if((s.b.p-pos).size()>sq(tab.advance[t][800]+360))continue;
for(int k=0;k<2;k++){
int clearance=o[k].safety(pos,t)-90;
worst=min(worst,clearance);
}
auto &top=who?best:single;
if(worst<=top)continue;
V kick=tab.pass(t,pos-s.b.p);
if(kick.size()>641600)continue;
V b=s.b.p,v=kick;
for(int h=1;h<t;h++){
b=b+v;v=v.scale(97,100);
if(h==1&&dist(b,drift(runner,h))<468){worst=-1500;break;}
worst=min({worst,o[0].safety(b,h),o[1].safety(b,h)});
if(worst<=top)break;
}
worst-=max(0,1350-min(pos.y,H-pos.y))/3;
top=max(top,worst);
if(top>780)break;
}
if((who?best:single)>780)break;
}
}
return best;
}
static int score(const Field &s,int holder,int choice){
Opp o[2];int distance=7000,room=7000,head=7000;
auto &p=s.p[holder];auto &q=s.p[holder^1];
for(int i=0;i<2;i++){
o[i].build(s.p[i+2],{});
distance=min(distance,dist(s.b.p,s.p[i+2].p));
room=min(room,dist(drift(q,4),o[i].free[4]));
head=min(head,dist(s.b.p+p.v*3,o[i].free[3]));
}
int solo=0,pass=channel(s,holder,o,solo);
int open=max(pass,solo);
int risk=max(0,105-open);
int v=clip(head-1200,-650,800)+clip(distance-1600,-600,700)/2;
v+=clip(room-1550,-600,800)/2+clip(pass,-600,640)+clip(solo,-580,670)/2;
v+=clip(open,-650,550)*2-min(930,risk)*6;
if(choice==2)v+=clip(pass,-630,650)*2;
if(choice==3)v+=clip(solo,-380,430)*2+clip(head-1350,-990,800);
return v;
}
};
}
namespace tl {
struct Future {
mutable Finish possible;
Field h;V prev[4];
bool build(const Field &s,const Opp *opp,const Route &p,int owner,int kind,int renew=0){
h=s;
V target[2];
for(int j=1;j<=p.n;j++){
Cmd c[4];
for(int i=0;i<2;i++){
c[i].a=p.a[i][j];
if(j==1&&i==owner)c[i].k=p.kick;
auto &r=h.p[i+2];
if(j==1)c[i+2].a=(opp[i].next[1]-r.p-r.v).cap(40);
else if(kind==4){
int j0=dist(s.p[2].p,p.at)<=dist(s.p[3].p,p.at)?0:1;
if(i==j0)c[i+2].a=accel(p.at-r.p-r.v.scale(2.45));
else c[i+2].a=arrive(r,project(p.men[p.target^1][p.n]));
}else if(kind==1){
if(i==0){
V q=p.at;q.x-=1100;
c[2].a=arrive(r,q);
}else c[3].a=arrive(r,{11000,C+clip((p.at.y-C)/3,-1050,1050)});
}else if(kind==2){
V q=h.b.p+h.b.v.scale(2);
c[i+2].a=accel(q-r.p-r.v.scale(3));
}else if(kind==3){
V q={11670,C+(r.p.y>C?550:-550)};
c[i+2].a=arrive(r,q);
}else if(renew&&j>1){
int n=renew==1?3:2;
c[i+2].a=aim(r,forecast[i].guess[min(DEPTH,j-2+n)],n);
}else c[i+2].a=aim(r,opp[i].guess[min(DEPTH,j+3)],4);
}
for(int i=0;i<4;i++)prev[i]=c[i].a;
if(step(h,c))return false;
if(h.ready(2)||h.ready(3))return false;
if(j==1&&kind==0)tracker(h,prev,forecast);
if(j<p.n&&h.b.p!=p.ball[j])return false;
}
return h.ready(p.target);
}
Opp forecast[2];
int exitRate(int receiver,const Opp *def)const{
int best=-900;
for(int i=0;i<2;i++){
int r=i^receiver;
Body man=h.p[r];
for(int t=max(2,man.cd);t<=10;t++){
V mid=drift(man,t);
int radius=tab.radius[t];
V away=accel(mid-def[0].next[t])+accel(mid-def[1].next[t]);
V opt[6]={{0,0},{-40,0},{0,40},{0,-40},{40,0},accel(away)};
for(auto a:opt){
V dest=project(mid+a.scale(radius*.023));
V k=tab.pass(t,dest-h.b.p);
if(k.size()>641600)continue;
V b=h.b.p,w=k;
int safety=1000;
for(int j=1;j<=t;j++){
b=b+w;w=w.scale(97,100);
for(int u=0;u<2;u++)safety=min(safety,def[u].safety(b,j));
if(j==1&&dist(b,h.p[receiver].p+h.p[receiver].v)<415)safety=-999;
if(safety<=best)break;
}
best=max(best,safety);
if(best>250)return best;
}
}
}
return best;
}
int quality(const Route &p,int left,int kind,const Options&opt)const{
int pad=5000;
for(int i=2;i<4;i++){
auto &r=h.p[i];
pad=min(pad,dist(r.p+r.v.scale(1.5),h.b.p));
}
int clean=clip(pad-800,-400,1400);
int rim=min({h.b.p.y,H-h.b.p.y,W-h.b.p.x});
double control=.55*clean+min(0,clean)*2.0-.5*max(0,460-rim);
if(left>32&&opt.cushion){
int gap=1800;
auto &a=h.p[p.target];
for(int j=2;j<4;j++)for(int m:{2,4,6})
gap=min(gap,dist(project(drift(a,m)),project(drift(h.p[j],m))));
control-=max(0,1260-gap)*opt.cushion*.35;
control-=max(0,a.v.x-160)*opt.runout*.7;
}
if(h.b.p.x<6100)return (int)control;
Opp pred[2];for(int i=0;i<2;i++)pred[i].build(h.p[i+2],prev[i+2].scale(.5));
GoalSearch gs{h,pred,left-p.n};
auto sh=gs.run(false,0,0,opt.lineStyle>=3);possible=sh;
if(sh.t>=99)sh.worst=sh.clear=-600;
double g=.76*sh.worst+.24*sh.clear;
int escape=0;
if(opt.escape>0 && g<90 && pad<2900)escape=exitRate(p.target,pred);
double stuck=min(0,escape-25)*min(1.,max(0.,(80.-g)*.012));
return int(control*1.1+opt.finish*(clamp(g+130.,0.,360.)*5.5+(g>10?1060:0))
+opt.escape*(.9*clip(escape,-300,300)+clamp(9.*stuck,-4800.,0.)));
}
};
constexpr int ED=208;
struct Terminal {
float fields[24]{};
void describe(const Future &f,const Route &p,bool valid,int remaining){
fields[0]=valid;
if(!valid)return;
int i=1;float sy=p.at.y>C?1.f:-1.f;
auto put=[&](double z){fields[i++]=float(clamp(z,-3.,3.));};
auto &m=f.possible;
put(m.worst/270.);put(m.clear/270.);put(m.t>=99?2.0:(m.t-5)/4.);
put(m.worst>=0);put((remaining-m.t)*.15);
auto &g=f.h;
put((g.b.p.x-9700)/2100.);put((g.b.p.y-C)*sy/2100.);
int left=dist(g.p[2].p,p.at)<dist(g.p[3].p,p.at)?2:3;
for(int j:{left,left^1}){
auto &a=g.p[j];
put((a.p.x-10250)/1300.);put((a.p.y-C)*sy/1450.);
put(a.v.x/200.);put(a.v.y*sy/200.);
put((dist(a.p,g.b.p)-1000)/2000.);
V goal=project(drift(a,3));put((goal.x-10800)/910.);put((goal.y-C)*sy/1500.);
}
put((g.p[2].p-g.p[3].p).len()/2100.);
put((abs(g.p[2].p.y-g.p[3].p.y)-1120)/1060.);
assert(i==24);
}
};
void makeTerminalInput(const PlanSearch &sl,const Route &p,int score,const int *q,Terminal *forecast,float *x){
clutchInput(sl,p,score,q,x);
for(int i=0;i<3;i++)copy_n(forecast[i].fields,24,x+CF+24*i);
}
static void shieldRoutes(PlanSearch&search){
auto &s=search.s;auto &opt=search.opt;
if(!opt.checkFirst||search.left<=10||Deadline::late(3070))return;
if(min(dist(s.p[2].p,s.b.p),dist(s.p[3].p,s.b.p))>2390&&
dist(s.p[2].p,s.p[3].p)>850)return;
for(auto &p:search.pool){
if(!p.n||p.n<2)continue;
int risk=0,margin=1000;
bool near=false;
for(int i=2;i<4;i++)if(dist(s.p[i].p+s.p[i].v,p.ball[1])<975)near=true;
if(!near)continue;
auto d=p.cmd(0,search.owner);
for(int k=-2;k<12;k++){
Cmd f[4]={d.u[0],d.u[1]};
for(int j=0;j<2;j++){
auto &r=s.p[j+2];V x=p.ball[1]-r.p-r.v;
if(k==-2)f[j+2].a=(search.opp[j].next[1]-r.p-r.v).cap(40);
else if(k==-1)f[j+2].a=accel(x);
else f[j+2].a=tab.dirs[k*4];
}
Field u=s;
if(step(u,f)<0||u.ready(2)||u.ready(3))risk++;
margin=min({margin,dist(u.b.p,u.p[2].p),dist(u.b.p,u.p[3].p)});
if(opt.checkFirst>=2&&u.b.p!=p.ball[1])risk++;
}
if(risk)p.merit-=8500+500*min(risk,12);
if(opt.checkFirst>=2)p.merit-=24*max(0,opt.firstReach-margin);
}
}
static void shootingLane(const PlanSearch &sl,const Route&p,float*x){
V b=p.at,body=p.men[p.target][p.n];
V before=p.n>1?p.men[p.target][p.n-1]:sl.s.p[p.target].p;
V motion=(body-before).scale(.9);
int steps=1;
int closest=dist(b,{W,clip(b.y,3000,5000)});
while(steps<18&&tab.advance[steps][800]<=closest)steps++;
int room=-2000,free=-2000;
for(int y:{3020,4000,4980}){
V ray=V{W,y}-b;
V q=b+ray.cap(800);
free=max(free,dist(q,body+motion)-450);
int gap=2000;
for(int i=0;i<2;i++){
V candidate=sl.opp[i].guess[p.n];
double along=clamp((candidate-b).dot(ray)/max(1.,double(ray.size())),0.,1.);
gap=min(gap,dist(candidate,b+ray.scale(along))-490);
}
room=max(room,gap);
}
x[46]=clip(free,-500,700)/380.f;
x[74]=clip(room,-540,900)/345.f;
x[103]=clip(sl.left-p.n-steps,-9,9)/4.f;
}
static bool pairTrap(const PlanSearch&s,const Route&p){
const auto &o=s.opt;
if(!o.trapCost||s.mode||s.left<26||p.n<3||p.sure>800||Deadline::late(3200))return false;
auto &a=s.s.p[2],&b=s.s.p[3];
int length=dist(a.p,b.p);
if(length>o.trapWidth||dist(a.p+a.v,b.p+b.v)>length-o.trapSpeed)return false;
int hits=0;
for(int turn=0;turn<o.trapViews;turn++){
Body base[2]={a,b};
for(int k=0;k<2;k++){
V v=turn==1?(s.opp[k].next[1]-base[k].p-base[k].v).cap(40):
turn==2?accel(p.ball[2]-base[k].p-base[k].v):V{};
travel(base[k],v);
}
if(dist(base[0].p,base[1].p)<600)continue;
bool possible=false;
for(int i=0;i<8&&!possible;i++)for(int j=0;j<8&&!possible;j++){
Body l=base[0],r=base[1];
for(int n=2;n<=min(p.n-1,3);n++){
l.v=l.v+tab.dirs[i*6];l.p=l.p+l.v;
r.v=r.v+tab.dirs[j*6];r.p=r.p+r.v;
Body x=l,y=r;
bool impact=bump(x,y,l,r,true);
for(Body *f:{&l,&r}){
bounds<false>(*f);f->v=f->v.scale(9,10);
if(!impact)continue;
Body u=*f;
for(int h=n;h<min(7,p.n);h++){
if(dist(u.p,p.ball[h])<=500+tab.radius[h-n]-o.trapRoom){possible=true;break;}
travel(u,{});
}
}
if(impact)break;
}
}
hits+=possible;
if(hits>=o.trapHits)return true;
}
return false;
}
void PlanSearch::select(){
shieldRoutes(*this);
if(!mode&&opt.trapCost&&left>=26){
int checks=0;
for(auto &p:pool)if(p.n>=3&&p.sure>=0){
if(pairTrap(*this,p))p.merit-=opt.trapCost;
if(++checks>=28)break;
}
}
Route *ids[SLOTS];int cnt=0;
for(auto &p:pool)if(p.n)ids[cnt++]=&p;
if(!cnt)return;
int depth=min(cnt,finishMode()?(opt.budget==0?4:20):1);
if(!mode&&opt.clutch&&left<=opt.clutchUntil)depth=min(cnt,opt.clutchMax);
partial_sort(ids,ids+depth,ids+cnt,[](auto a,auto b){return a->merit>b->merit;});
if(mode==2&&opt.cycle>0&&left>opt.releaseAt){
int kmax=min(cnt,opt.look);
partial_sort(ids,ids+kmax,ids+cnt,[](auto a,auto b){return a->merit>b->merit;});
for(int i=0;i<kmax;i++){
if(i&&Deadline::late(2640))break;
auto &p=*ids[i];
if(p.merit+3850<ids[0]->merit)break;
double gain=0,worst=10000;int amount=opt.cycle>=4?3:2;
for(int j=0;j<amount;j++){
Future f;int kind=j==1?4:j;
int value=f.build(s,opp,p,owner,kind)?RelayScore::score(f.h,p.target,opt.cycle):-8400;
gain+=value;worst=min(worst,double(value));
}
double value=p.merit+.01*opt.cost*(.38*worst+.62*gain/amount);
if(value>best.merit){best=p;best.merit=value;}
}
if(best.merit< -6900&&opt.cycle>=5)best=Route{};
return;
}
if(depth==1||Deadline::late(3720)){best=*ids[0];return;}
bool block=min(s.p[2].p.x,s.p[3].p.x)>10900;
for(int i=0;i<depth;i++){
if(i>0&&Deadline::late(4490))break;
auto &p=*ids[i];
if(p.merit<best.merit-4000&&(left>opt.clutchUntil||i>=opt.minEval))continue;
Terminal scenario[3];
int anchor=0,freeShots=0;int points[3]{};double sum=0,low=1e6;int samples=(opt.budget?3:1);
for(int j=0;j<samples;j++){
if(j>0&&Deadline::late(4440)){if(!best.n)best=*ids[0];return;}
Future f;
int kind=j==1&&block?3:j;
bool valid=f.build(s,opp,p,owner,kind,left<=48?opt.renew:0);
int v=valid?f.quality(p,left,kind,opt):-3600;
if(!mode&&left<=opt.clutchUntil)scenario[j].describe(f,p,valid,left-p.n);
if(j==0&&v==-3600)v=-6000;
if(j==2&&!block&&v>=0)v/=2;
points[j]=v;low=min(low,(double)v);
sum+=v;
}
double score=p.merit+.74*sum/samples+.26*low*opt.volatileRisk;
if(opt.quality!=0 && !mode){
float features[FV],z[4];
proposal(*this,p,ir(score),points,features);
valuation.run(features,z);
score+=adjustValue(z,opt,p,left);
}
if(opt.clutch&&!mode&&left<=opt.clutchUntil){
float x[ED],z[8];
makeTerminalInput(*this,p,ir(score),points,scenario,x);
x[106]=opt.goalDeficit;
shootingLane(*this,p,x);endNet.run(x,z);
auto prob=[&](int n){return 1./(1.+exp(-double(z[n])));};
double goal=prob(0),turn=prob(1);
double fast=prob(5),last=prob(6),against=prob(7);
double risk=.01*opt.judgeCost*(2600*turn+4500*against);
double merit=12700*goal+6250*fast+3250*last-risk;
score+=opt.clutchPower*.01*(merit-10400.);
}
if(score>best.merit){best=p;best.merit=score;}
}
}
}
namespace tl {
struct Unlock {
int hand=1,index=0,age=0,last=-100;
bool active(const Field&s,int t){
V b=s.b.p;
bool close=min({b.x,W-b.x,b.y,H-b.y})>575&&
dist(s.p[2].p,b)<490&&dist(s.p[3].p,b)<490&&dist(s.p[2].p,s.p[3].p)<760;
if(!close||last+1!=t)age=0;
last=t;if(!close)return false;
++age;
if(age==1){
index=dist(s.p[0].p,b)<dist(s.p[1].p,b)?0:1;
V a=s.p[2].p-s.p[3].p;
hand=V{-a.y,a.x}.dot(s.p[index].p-b)>0?1:-1;
}
return age>=3;
}
V approach(const Field&s,int i,int dir,int style)const{
V b=s.b.p;
Body p=s.p[i];
V a=s.p[2].p-s.p[3].p;
V n=V{-a.y,a.x}*dir;
V flow=(s.p[2].v+s.p[3].v)/2;
V v=p.p-b;
int d=dist(p.p,b);
int reach=clip(1+d/330,2,12);
int side=int(v.dot(n)/max(1.,n.len()));
int line=int(v.dot(a)/max(1.,a.len()));
int offset=abs(line)>440?1080:abs(line)>215?800:0;
if(style==2)offset=abs(line)>300?880:0;
if(style==3)offset=abs(line)>370?1150:0;
if(side<300&&abs(line)>500)offset=1430;
if(side<0)offset=max(offset,1500);
V target=b+flow*reach+n.unit(offset);
if(offset&&d<1300&&abs(line)>600)target=target+a.unit(sign(line)*550.);
if(!offset&&d<900)target=b+flow*2;
V preferred=accel(target-p.p-p.v.scale(offset?3.1:1.1));
if(style<4||d>1800)return preferred;
double best=-1e20;V move=preferred;
for(int k=0;k<25;k++){
V first=k==24?preferred:tab.dirs[2*k];
double worst=1e12;
for(int h=0;h<3;h++){
Field f=s;double utility=-1e5;
for(int j=1;j<=7;j++){
Cmd cmd[4];
cmd[i].a=j<4?first:accel(f.b.p+flow-f.p[i].p-f.p[i].v);
for(int r=2;r<4;r++){
auto &p=f.p[r];
V u=f.p[r^1].p-p.p;
cmd[r].a=h==0?V{}:h==1?accel(u):accel(f.b.p-p.p+p.v);
}
int goal=step(f,cmd);if(goal){utility=goal*9000;break;}
int gap=dist(f.p[i].p,f.b.p);
int clear=min(dist(f.p[2].p,f.b.p),dist(f.p[3].p,f.b.p));
utility=max(utility,-double(gap)+.42*clear);
if(f.ready(i)){utility=(f.ready(2)||f.ready(3)?1500.:3700.)-115*j+.5*clear;break;}
if(clear>620)utility=max(utility,900.-75*j);
}
worst=min(worst,utility);
}
double score=worst+first.dot(preferred)*.12;
if(score>best)best=score,move=first;
}
return move;
}
Duo plan(const Field&s,int style)const{
Duo d;
int i=index;
d.u[i].a=approach(s,i,hand,style);
d.u[i^1].a=arrive(s.p[i^1],{780,clip(C+(s.b.p.y-C)/6,3500,4500)});
if(style==5&&age>=29)d.u[i^1].a=approach(s,i^1,-hand,4);
return d;
}
};
}
namespace tl {
struct Recovery {
static bool cross(const Field &s,int t,int style){
if(!style||t<=3||t>=99)return false;
int limit=min(t-1,style==1?6:9);
for(int i=0;i<2;i++)for(int j=2;j<4;j++){
auto &a=s.p[i];auto &b=s.p[j];
if((a.v-b.v).x<(style==1?92:32))continue;
for(int h=1;h<=limit;h++){
V pa=drift(a,h),pb=drift(b,h);
if(dist(pa,pb)<=600+tab.radius[h]*(style==1?1:2)&&
max(pa.x,pb.x)<W-360)return true;
}
}
return false;
}
struct Node {
Field f;
V a[2];
int v=0;
};
static constexpr int WIDTH=12;
static int potential(const Field &f,const Path &z,int i,int start){
auto &p=f.p[i];int best=-BIG;
for(int h=start+1;h<=z.n;h++){
int near=h-start;
V target=z.b[h].p;
V loc=project(drift(p,near));
int d=dist(loc,target);
int margin=(h==z.n||p.cd>near?449:500)+tab.radius[near]-d;
int s=margin*3-20*near;
if(h==z.n&&target.x<0)s-=170;
if(s>best)best=s;
}
return best;
}
static bool solve(const Field &s,const V *prev,Duo &out,int style){
if(!style||s.b.v.x>=-92||s.ready(2)||s.ready(3))return false;
Path z;z.trace(s.b,20);if(z.goal!=-1||z.n<2)return false;
Chase their[2]={race(s.p[2],z,20),race(s.p[3],z,20)};
int blocking=min(their[0].t,their[1].t);
if(blocking+1<z.n)return false;
Chase keep[2]={race(s.p[0],z,20,true),race(s.p[1],z,20,true)};
bool easy=min(keep[0].t,keep[1].t)+1<z.n;
int free=0;
for(int j=0;j<2;j++){
Body p=s.p[j];
int t=1;
for(;t<min(10,z.n);t++){
V q=drift(p,t);
bool contact=false;
for(int i=0;i<4;i++)if(i!=j&&dist(q,drift(s.p[i],t))<615+2*tab.radius[t])contact=true;
if(contact)break;
}
if(t==min(z.n,10))free++;
}
if(easy&&style<=1)return false;
if(free==2&&(easy||max(potential(s,z,0,0),potential(s,z,1,0))< -115))return false;
Node beam[WIDTH],children[WIDTH*30];
beam[0].f=s;int count=1;
int best=-BIG;Duo saved{};
for(int k=1;k<=z.n;k++){
if(Deadline::late(3110))break;
int m=0;
for(int l=0;l<count;l++){
auto &node=beam[l];auto &f=node.f;
V aimers[2][6];
for(int i=0;i<2;i++){
auto &p=f.p[i];auto &q=f.p[i^1];
int jt=clip(z.n-k,1,15);
V dst=z.b[min(z.n,k+jt-1)].p;
V direct=accel(dst-drift(p,jt));
aimers[i][0]=direct;
aimers[i][1]=aim(p,dst,jt);
aimers[i][2]=accel(drift(q,2)-drift(p,2));
aimers[i][3]=accel(V{direct.x+direct.y/2,direct.y-direct.x/2});
aimers[i][4]=accel(V{direct.x-direct.y/2,direct.y+direct.x/2});
aimers[i][5]=k==1?out.u[i].a:accel(z.b[min(z.n,k+1)].p-drift(p,2));
}
for(int pick=0;pick<23;pick++){
int x=pick<15?pick%5:pick==15?5:pick==16?0:pick==17?1:pick==18?2:pick==19?0:pick==20?1:pick-18;
int y=pick<15?pick/5:pick==15?5:pick<19?3:pick<21?4:pick-18;
Cmd c[4]{};
c[0].a=aimers[0][x];c[1].a=aimers[1][y];
if(k<3)for(int i=2;i<4;i++)c[i].a=prev[i].scale(k==1?.77:.4).cap(40);
Node v=node;
if(k==1){v.a[0]=c[0].a;v.a[1]=c[1].a;}
int goal=step(v.f,c);
if(goal==-1)continue;
bool take=v.f.ready(0)||v.f.ready(1);
bool duel=v.f.ready(2)||v.f.ready(3);
bool change=v.f.b.p!=z.b[k].p||v.f.b.v!=z.b[k].v;
if(take||change||goal==1){
if(duel&&!take)continue;
int score=(take?5000:1700)+(take&&!duel?2500:0)+clip(v.f.b.v.x,-900,900)-k*33;
if(!take){
Path r;r.trace(v.f.b,17);if(r.goal<0)continue;
}
if(score>best){best=score;for(int i=0;i<2;i++)saved.u[i].a=v.a[i];}
continue;
}
if(k>=z.n||duel)continue;
int a=potential(v.f,z,0,k),b=potential(v.f,z,1,k);
v.v=max(a,b)+min(a,b)/12;
children[m++]=v;
}
}
if(!m||best>5350)break;
sort(children,children+m,[](const Node&x,const Node&y){return x.v>y.v;});
count=0;
for(int h=0;h<m&&count<(style==1?6:WIDTH);h++){
auto &a=children[h];bool duplicate=false;
for(int j=0;j<count;j++){
auto &b=beam[j];
if((a.f.p[0].p-b.f.p[0].p).size()+(a.f.p[1].p-b.f.p[1].p).size()<400)duplicate=true;
}
if(!duplicate)beam[count++]=a;
}
if(!count)break;
}
if(best<=0)return false;
out=saved;return true;
}
};
}
namespace tl {
struct FastStart {
static Route run(const Field &s,int left,int id){
Route result;
if(id<1||id>60)return result;
int sign=s.b.p.y>=s.p[2].p.y?1:-1;
int second=s.b.p.y>=C?1:-1;
int type=(id-1)%10,group=(id-1)/10;
int timing=group<3?6+group:group==3?9:group==4?10:12;
int dir=type%2==0?sign:-sign;
int axis=type/2;
if(axis==3)dir=type%2==0?second:-second;
int angles[5]={4,8,11,8,14};
int angle=angles[axis];
int wing=s.p[1].p.y>C?1:-1;
if(abs(s.p[1].p.y-C)<200)wing=-dir;
V a[2][15];Body p[2]={s.p[0],s.p[1]};
V center[2][15];
for(int t=1;t<=timing;t++){
int aim=angle;
if(axis==4&&t>=5)aim=1;
if(axis==3&&t>=4)aim=3;
if(axis==2&&t>=6)aim=6;
a[0][t]=tab.dirs[(48+dir*aim)%48];
a[1][t]=t<=7?V{37,wing*17}:V{40,0};
for(int j=0;j<2;j++){travel(p[j],a[j][t]);center[j][t]=p[j].p;}
}
V point=center[0][timing];
double best=-1e20;
for(int j=0;j<48;j++){
V off=tab.dirs[j].scale(11.86);
V toward=point+off;
V kick=tab.pass(timing,toward-s.b.p);
if(!kick.size()||kick.size()>641600)continue;
Body b=s.b;b.v=kick;
int risk=2200,clear=3000;
V series[15];bool ok=true;
for(int t=1;t<=timing;t++){
b.p=b.p+b.v;
if((b.p-center[0][t]).size()<202500||(b.p-center[1][t]).size()<202500){ok=false;break;}
if(finish(b)){ok=false;break;}
series[t]=b.p;
int gap=dist(b.p,s.p[2].p)-tab.radius[t]-500;
risk=min(risk,gap);clear=min(clear,dist(b.p,s.p[2].p));
}
if(!ok||dist(point,b.p)>499)continue;
V z=b.p;int lo=1;
while(lo<15&&tab.advance[lo][800]<=W-z.x)lo++;
bool fits=lo+timing<=left;
double value=.44*z.x+1.05*min(risk,160)+min(risk,0)*.45+.28*min(1300,clear);
value+=dir*(z.y-C)*.12-.09*abs(z.y-C);
if(!fits)value-=2200;
if(axis==0)value+=off.x*.94;
if(axis==1)value+=dir*off.y*.47;
if(axis==2)value+=.86*min(740,risk)+dir*off.y*.21;
if(axis==3)value+=.16*off.x;
if(axis==4)value+=.48*off.x;
if(value<=best)continue;
best=value;result.merit=value;result.target=0;result.n=timing;result.kick=kick;
result.sure=risk;result.safe=clear;result.at=z;
for(int t=1;t<=timing;t++){
result.ball[t]=series[t];
for(int k=0;k<2;k++){result.a[k][t]=a[k][t];result.men[k][t]=center[k][t];}
}
}
return result;
}
};
}
namespace tl {
struct kickValueModel {
    Linear<28,32> l0;
    Linear<32,24> l1;
    Linear<24,16> l2;
    kickValueModel(){
        Unpack b(
U"񘱥񌘱򇎤򳧜񹴎񜹵򐝄񈎡񄈐򂄐񡂈񐡌񉐥񔋒򊄳񡁧񎡂񩒱񥪖򒥓񥒙񔭌񪔱񔪖򚥔񥊨򒭜򊖵񔫔򒥴񩚨򖥤򩖵񥧚񲕰񭒩񒩔񩖩񕩖򒕓񥊙񒥔񪔱񕉔򊔲񥊘򐥔񩒭񔊒򊔏񝊖򒥜񊐥񤩔򂄐񡁸񐡌񈐡񄈐򁳯񡁷򎝉򨎨򴇜񱳭񘹵񎜱򦝦񧇌񥝘򂟎񯨖񞫵񽄩򪐧񙅛򾟻򈨄򧏔򐻭񺈾񋞞񓵱򇿐򁎁򫄤򯟄򢊤򅨙򸎧򔤨񟒚񒆰򕱌񈪓򲤝񛳀񑬻񧁌񹮑񡅍񞼚򇮾񭨕򡻪򤑲򖳣񊮛򱂘񧸿򉅍򵬊򇷩򦂩򫞓񈞷򦙓򋥶򘣾񺋡񈪭򺜧򵌅򊙻򝖃򚿊񭫊񽅰򑶐򥢒򉶇񁰶񭑲򛎹򭺡򵥠򫚪򞲴񺹦񣷡񡠾򁾲򩙩񞷚񹿀򭆫򉭔񓋚򧿛񳬳򏬔񜖾򌝰򝃍񓺾򓶔򿒈񢆟񗇻񶜄񖼚񵵑򟬷񂹽񃋟򵿇񓽇񏝄򴟢򮛝򓅾򖟉򷪔򟱝򔫙񘎢񠓪񆁃񃒸񸓚򽄘򄱘񟯠򽫉񠬽񰠇򠩔򳡑񴿧񕌻򴦝񀎡񌟦񜃊򊅱񵹺񘣷򋐐򆄇񻙫񩙻򭪎򼥫򍪐򠸙򷫼򱐒񁔀񰐞򐯉򭃼񪃣񙇚򎱐񶲏񖔽򣈮񄥋񐄂򀄈񨲚򀗼򏵮񸈸򢄡򶖱񮅀򢅏򀋘񆒃򋾛򨾹񙩺򟱚򶓁򸐠򁺬񯒣򨫯񢢏񑒲񚘇򬫘񖅐񩠽񰈇񼊁񼑿򥫠񲑗񔱷񁐁񅖞򇊳򔛆񿹈򞈐򙝛񉄱򦦴򦩍񀀠񁊭򀎱񓘪񒸼񈈚񤍀񼞔񭊣񎅀񙆉򦸗򒚸񫚤򵸧񧆰򄻚򯊳񌷴񶊜򊿶򽴏򬪐񹈋򉌩򡳈򟂟򣺁񌭂򀘬񽁩񁢀򪾭򝪞񑭚񝴢񠗛񠌝򰪎񶕍򎆻񈨼񘍀񪧗񤯓񄶉񆪐񫔡񎒂񏰋񔚸򇡽񡀝񟚴񈮹񦗟񮕍񮪎񪑢񪾺򜬿񕶽򉰐򙏝񄀖򄍐򉳟򂨫򵘪򑗃񟐤񓱶񀌡򳍑򦨅񧁗򮢙򭁘򠚜򽲡񻣐򽽪񭿆񾤌򏎊񒵱򰓜񡣏򽏿񨙴񡜵񃥋񡰨񨪉򶊗񐄘񨸄򣡠򆻙񺊒򚇲񟪅򊨬񼖑񰙂񬙂񑿈񟈄񤂧򣦮򂐮񍆎񺕓򘊵񔊞񨁓򿡾򴨪򐛗򇼓򍐣򆗥򚒭񗢐񮒾񼦝񎢃񹧖򭲭񷛛񄦶򑼌򫻶񽗸񞤭򏝘򤏧񂢅񝑆񙗈񆶄򒩳񿚿򗿓򩤴񈑹񰐆񧠇񜨙򰏏򏥓򚩩򋒢򚟙򤝤񪔅񝅭򊤌񜍥򂖅򥵷򻢒򜩷򋸄񞭠񾲌񝬭񶖬񂁣򁧀򞢘񛭟񂜨񥭠񪔢򟔨򍸈񒐆񁂃񉀀򑘀񅌋򩛁򢅐򦋛񏨟򒘻򣰅񔰚򩵾񰈌񾕎񡦩񖤜򧉣񝷴񑻁򻈾񑓳񧈬򩁴񤙖񠀘񋦎򲆤򑝕򝄿񧍊񚟄񁈄񄌀򬹯򡒺񢎼񔣫򳗔򇩠򗢨񯆖"
U"򩵗򻻗񯤳񖈤񑬂񴘰񣎪񲬧񉷬򈊺񲹦񪏃򈝍񀆰񸀒򀅨񇏃򱩂񢕈񅓦񔹄򓕡񆌇񈀱򩨑򳋠򒸠򷖁񱰡񦳖򭺶񿍀񁏐񋊤򸈸񹏔򕖓񌓾񍌓񵿗򻲜򗠀򢊯򗷯񺎣򪄪񹽸򵷵񦯀񣚼򵩕򌷑򂃶񽤖򦷸񤜳񶞪񴞙񽈹򾫶򄭧񿴠򶶻򖙍򗛷񕳅񩮖񟑚򅉵񟭳񵷃񱾋򋞂񯤨򃴃򫌆򄿔򥞟򄹔򱥘񫹃򕎵򛉺򞳥򻏵򙐙򞬣񷵩񿘓򞳶񕾩񩀯򥕑򅥣񨉥򊍗򻋘񊫶񖟋񷜒񞑤򹛙򵾉򚘝񍿡񙜡񄧫򻃵򭽓򺚝򄈗񀖄򗅰򠗺񋐭򊞘򸢮򢷅򌃑򩥏򱹟򈲣񚽂񡰯񚛰򞩜򋈵񢩘򌋩򜽷񰱛򉯾򩓖񹓹򔜀򲟋񹠉򴊚񫞚񶛚򔭻񍂹񎓌񞶵򡖴񨗼򫠗񙶅񶽱񭮝򜻉񍝫񙚝򷑎񵣣򱲣򈞉񨪎񶽀񭜍񓕤򹩺񜾞񫎘񝱦򒴳򫷶񇔲񐧸񥞠򞸙򡲀򓹼񚀅񀁉򉥠񩒔򣹫򳱮򁏑򾂺򩌡򝐔򇭿򎤓򎳢򃿙򜹚񚠗򪏔񬽊򼕈򘘰򓆈򒵹񨺱񀞱򘟎򂦱򮰻򄤁򆏊򫯬򖑘򽑢򺿐򗪣񽿕򚚕򅧬񏤚񣋏򎡶򖰥򞞧򀗏򖰂򤩣򓚥񪖢񰯱򣕳򎻘񂩹񢋺񥻺񣥼򌳗򔒮򞼶񟮼򚔡򗲹򃼏򁵇򛱨򻻜񦿱񓚯񩮏򄩹񁢐񗾊񆪨񝘗񒒳񥨲򔹸񕉎򸞱񮳖򍀩򻣁񈇂򜋨򟣞򭍸񠭏򣱏򿅣񜰪񨚑񻯶򉌶񵠇򢉐񓠪򼃊񫫨񲡯򜑪񟊇񈿍򄥞򐬠񠫷񹑬񏀿񑳷򮶅񤶟񅿻񝗑񘝃񠓛񤾅񉎧򅏼񜠋򯑶񘞘򌯵񲎸񊾎򳖁򚃇򊌚򮗅򴼄򨘔񒿬򙈓򗲲򼽓񤹺񜷃񕙍񶘰񿁘򅦰񚡀򼡐򋏖򂒫򅷶񿆵񮄉򁚃򌐃񱧢񃅟񂴆򙛪񲃭򎑖񲣾񢊀񩒢񹼡񜧷򟴆񘼔񦩔򵳯򬺶򍇾򙓢񬚦򉳛񙞯򿮷򫞋񳹷񯖷򮼅񿣓򟼔򇲄񛻇򸛭񋕣񔷍򈦇򄅺򲂹򆁼񠰯򭫗򔋃񗅟򰑽򩒪򂗭򠯗񭞣񢱔񿌺򍺨񟘈񢕅񳳴񸁺򉎌򚢄򎎴򹁥񳉦񄖲񊗠񡴨񊮔򲦙򫟆񧥦򷘻񂄺򌲢򥃱񀪴񿰙񳌂񙒈򮏌񎁌򨗻񧈉񩖴񖼧񄐯񂘊򒟫񕜕񊁟񴋎򂏶񺇥񽐗񤊖򈎦򏲽򮷜񐢡򑷧򢎉򢎃񶭸񟗎򾔱򩖸񡆵򬠀򉁥򶡕򻭘񱎭򎖙񏢠񕄼򝅤񈷯򘚎񿕯񟠓񻸠񡈏򧎔񝯬򁌦򛔮򹨌񽹧񞩣򬏿򼾾񰺤񩱞񛜙򲽳򛢘򤾖񓱸񭁯񋻑򔜁򌭿򑟒򥹠򘉫򆺇򧊉򥢅񦖫񗷄񮮳񄓣򾚴񲯸񎖲򠺥񙄩򇙩񘪫񾬳񈵪򀀞񝢵򳊨񲙿򕃫񡻈"
U"񏻼򵑤򫗪񑆅򢳃򙨑񝍕񝸎񶎳򳗫񹢼򕺴򤹁񴤇񒕌񘹽򔻄򟈮򂟏򗺲񐼸񁀹񵂵򮶗򝮵񣌮񃎼򴜜񠾞򆩝񳷷򄋟񝗌񾋼񺖿򯬢򲜌񨵍򠎶񎤊񁬻򚒂򘱭񛾋񝈱򊑚򰰿񎥄񍡁񍦥򒦲򍣓򮧶񸟙򂰴򘊮񡓼񡭨񮰵򩠑񍖟򈚑򉅺񤄈񘴦򒜹񩜫򋀝񆓾񂋉򵺔񪫑񶞑񉨿񌌵񱚱񇎅򴜱񹮥񹑫񀲀񾴪񶡺񭧫񚂀򞅬򣰫񒽾񙪝򖃯򭨢񊗲񈑿򪲶򩖜򗹎򙴲򦜶򵺵񱯿򎜨񱤰񡑡񂀷񝪣񟚚򁒗򼼅򞥯򆥳򱳏򙏒򁁳򻰷򲕬򤗢򀭢񥚎񵅑򦩲򲹾񖕺񹕌񩆍񜃢򠢣򠔸򘞒񴁲񟒬򍋳񓋧񧔾񳾏񖆂", 2624);
        l0.read(b);
        l1.read(b);
        l2.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[32];
        l0.apply(x,z0,true);
        float z1[24];
        l1.apply(z0,z1,true);
        l2.apply(z1,y,false);
    }
};
const kickValueModel kickValue;
}
namespace tl {
struct KickMemory {
static constexpr int F=28,N=16;
static constexpr int library[N]={0,1,3,7,11,13,17,23,27,37,8,5,2,6,19,29};
float older[12]{},fresh[12]{};
V origin[2]{};int samples=0,hand=1;
void tick(const Field&s,int age){
if(!age){
for(int i=0;i<2;i++)origin[i]=s.p[i+2].p;
hand=s.b.p.y>=C?1:-1;
}else if(age==4||age==9||age==12){
auto k=age==4?0:age==9?4:8;
for(int j=0;j<2;j++){
V v=s.p[j+2].p-origin[j];float unit=age==4?440:age==9?1500:2100;
fresh[k+j*2]=v.x/unit;fresh[k+j*2+1]=v.y*hand/unit;
}
if(age==12){
for(int i=0;i<12;i++)older[i]=fresh[i];
++samples;
}
}
}
void features(const Field&s,int left,int diff,float *x)const{
int k=0;int b=s.b.p.y-C,a=s.p[2].p.y-C,c=s.p[1].p.y-C;
auto add=[&](float z){x[k++]=clamp(z,-3.f,3.f);};
add(b/600.f);add(a/600.f);add(c/600.f);add((b-a)/650.f);add((b-c)/650.f);
add(abs(b-a)/600.f);add(abs(b-c)/600.f);add(abs(b)/520.f);add(b>=a);add(diff);
add((left-20)/6.f);add(left<=15);add(left<=18);add(left<=21);add(left<=25);add(samples!=0);
for(float z:older)add(z);
}
int choice(const Field&s,int left,int diff,int mode,int bias)const{
float x[F],z[N];features(s,left,diff,x);kickValue.run(x,z);
z[0]+=bias/1000.f;
int count=mode==2?10:mode==3?7:N;
return library[max_element(z,z+count)-z];
}
};
}
namespace tl {
struct Curtain {
int last=-40,guard=1,reach=0,near=0,hand=0,tie=0;
bool attached=false;
static int gap(const Field &s){
return max(dist(s.p[2].p,s.b.p),dist(s.p[3].p,s.b.p));
}
static V screen(const Body &p,V b,int style,int offset){
int len=clip(b.x,1500,10400);
int x=clip((6000-len)/4+760,410,1720);
if(style==1)x=nearbyint(len*.22);
if(style==2)x=400;
if(style==3)x=clip((7700-len)/3+500,520,1850);
if(style==4)x=clip(len*37/100,520,3060);
x=clip(x+offset,300,min(3400,len-380));
int y=C+(b.y-C)*x/len;
int bias=clip((6000-len)/4,0,790)*sign(b.y-C);
if(style==1||style==3)y+=bias/2;
if(style==4)y-=bias/3;
V aim{x,clip(y,840,H-840)};
return arrive(p,aim);
}
static V lunge(const Field&s,int lead,int,int){
auto &r=s.p[lead];
int along=clip((s.p[2].v.x+s.p[3].v.x+s.b.v.x)/3,-255,265);
return accel(s.b.p+V{along*5,0}-r.p-r.v.scale(2.1));
}
static V arc(const Field &s,int who,V b,const Options&o){
const auto &p=s.p[who];
int signy=b.y<C?1:-1;
int x=o.bendX,y=o.bendY;
int ahead=clip(b.x-2100,-1200,3900);
if(o.bendStyle==2)y=clip(o.bendY+ahead/3,1250,3650);
if(o.bendStyle==3)y=clip(o.bendY+ahead/5,1200,3690);
if(o.bendStyle==4){x=clip(o.bendX+ahead/4,300,1500);y=clip(o.bendY+ahead/5,1120,3840);}
if(o.bendStyle==5)y=clip(o.bendY+max(0,ahead)/2,1320,3770);
V target{x,signy>0?y:H-y};
if(o.bendStyle==6)return accel(target-drift(p,5));
if(o.bendStyle==7)return aim(p,target,clip((b.x-1730)/144,2,10));
return arrive(p,target);
}
int settled=0,lastSlow=-2000,brake=0;
V anchor(const Field&s,int k,const Options&o,int left)const{
V b=s.b.p;const auto&p=s.p[k];
if(o.cornerGuard&&b.x>=o.cornerStart&&b.x<=o.cornerStop){
int x=o.cornerX;
int y=C+clip((b.y-C)*x/b.x,-1500,1500)*o.cornerAngle/100;
return arrive(p,{x,clip(y,1760,H-1760)});
}
int x=o.securePost;
if(o.sleeping==2)x=clip(b.x/6,330,1120);
if(o.sleeping==3)x=clip(b.x*2/9+90,525,1630);
int slope=clip((b.y-C)*x/max(1300,b.x),-1500,1500);
int y=C+slope*o.secureGain/100;
if(o.sleeping==4)y=C+sign(b.y-C)*max(463,abs(slope)-210);
if(o.sleeping==5)y=C;
V dst={x,clip(y,1800,H-1800)};
return arrive(p,dst);
}
int pressAt=-1,pressLast=-500,pressRound=0,pressActive=0,pressBegin=0;
bool runIn(const Field&s,int time,int left,int lead,const Options&o,Duo&d){
if(time-pressLast>6){pressAt=-1;pressRound=0;pressActive=0;pressBegin=time;}
pressLast=time;
if(left<o.gapReturn||time-pressBegin<o.gapWait)return false;
int dir=s.b.p.y<C?1:-1;
int center=(s.p[2].p.x+s.p[3].p.x+2*s.b.p.x)/4;
int driftV=(s.p[2].v.x+s.p[3].v.x)/2;
int speed=clip((s.b.v.x+2*driftV)/3,-110,110);
auto height=[&](const Body&p){return dir>0?p.p.y:H-p.p.y;};
if(!pressActive){
if(abs(speed)>o.gapSlow||center<o.gapFront||center>o.gapBack)return false;
pressActive=1;pressAt=-1;
}
if(o.cornerGuard&&center>=o.cornerStart&&center<=o.cornerStop&&reach>=o.cornerAge&&
(!o.cornerWait||time-lastSlow<=o.cornerWait)){
if(o.cornerGuard==1)return false;
if(o.cornerGuard==2&&pressRound)return false;
if(o.cornerGuard==3&&abs(speed)<32)return false;
}
int scheme=o.gapPlay;
if(scheme==3)scheme=pressRound%2?2:1;
if(scheme==4)scheme=pressRound?2:1;
int i=scheme==2?1-lead:lead;
auto &p=s.p[i];int y=height(p),vy=dir*p.v.y;
auto &ahead=s.p[lead];
int extra=o.gapX;
if(o.gapShift)extra+=((pressRound%3)-1)*o.gapShift;
int pos=scheme==2?height(ahead)+o.gapPair:o.gapAim;
pos=clip(pos,755,1660);
int aimX=scheme==2?ahead.p.x+ahead.v.x:center;
if(scheme==2){
int x=clip(center+2*speed+o.gapLean-ahead.p.x-ahead.v.x,-31,31);
d.u[lead].a={x,-dir*int(sqrt(1680.-x*x))};
}
if((pressAt>0&&time>=pressAt+2)||(pressAt>time+7&&y<1115&&vy> -88)){
++pressRound;pressAt=-1;pressActive=0;return false;
}
if(pressAt<0){
int target=o.gapDepth;
int px=clip(center+speed*18,1250,10950);
if(y<target-73||abs(vy)>120||abs(p.p.x-px)>710){
V want{clip(speed+(px-p.p.x)/3,-316,316),dir*clip((target-y)/2,-290,315)};
d.u[i].a=(want.cap(328)-p.v).cap(40);
return true;
}
int h=0;int yy=y,w=vy;
while(h<30&&yy>pos){
w-=39;yy+=w;w=w*9/10;++h;
}
pressAt=time+max(1,h);
}
int n=pressAt-time;
int aimX0=aimX+speed*max(1,n+1)+extra;
double dx=aimX0-drift(p,max(1,n+1)).x;
int limit=n>5?o.gapWide:o.gapNear;
int ax=clip(ir(dx/tab.thrust[max(1,n+1)]),-limit,limit);
int high=int(sqrt(1680.-ax*ax)),ay=-high;
if(n>0){
int best=BIG;
for(int a=-high;a<=high;a++){
int velocity=vy+a;
int at=y+velocity;
velocity=velocity*9/10;
for(int j=1;j<n;j++){
velocity-=39;at+=velocity;velocity=velocity*9/10;
}
int loss=abs(at-pos)+(at<pos?pos-at:0);
if(loss<best){ay=a;best=loss;}
}
}
d.u[i].a={ax,ay*dir};return true;
}
bool plan(const Field &s,int tick,int age,int left,const Options &o,Duo &d){
if(!age||tick-last>2){attached=false;near=reach=tie=0;hand=0;settled=0;lastSlow=-2000;brake=0;}
last=tick;
V b=s.b.p,v=s.b.v;int edge=min(b.y,H-b.y),size=gap(s);
bool trapped=edge<380&&size<=730;
bool gathering=false;
if(o.wallEarly&&age>=1&&age<23&&b.x>5920&&v.x>=0&&v.x<400&&abs(v.y)<430){
int vy=b.y<C?-v.y:v.y;
if(vy>70&&edge-150<vy*19){
int t=clip((edge-120)/vy,1,18);
V point={b.x+v.x*t,b.y<C?180:H-180};
int width=0;
for(int j=2;j<4;j++)width=max(width,dist(point,drift(s.p[j],t))-tab.radius[t]);
gathering=width<1430&&s.p[2].p.x>5600&&s.p[3].p.x>6000;
}
}
if(trapped||gathering){
if(!attached){
guard=dist(s.p[0].p,{450,C})<dist(s.p[1].p,{450,C})?0:1;
reach=near=0;
}
hand=b.y<C?1:-1;attached=true;
}else if(edge>=870||size>1320||b.x<1400||abs(v.y)>385){
attached=false;return false;
}
bool close=o.bendStyle&&b.x<o.bendAt&&(o.bendSlow||abs(v.x)>=50||tie<4);
if(!attached||b.x<(close?o.bendOff:o.wallExit)||left<=o.wallStop)return false;
int runner=guard^1;
if(o.patrol){
bool slow=trapped&&abs(v.x)<o.patrolSpeed&&abs(s.p[2].v.x+s.p[3].v.x)<2*o.patrolSpeed;
tie=slow?tie+1:0;
if(tie>=o.patrol&&reach>=o.patrolAge&&(!o.launchKind||o.launchKind==2))return false;
}
++reach;
if(gathering&&!trapped){
if(o.wallEarly==1){
d=press::policy(s,history,age,o.style);
}else{
int vy=max(75,abs(v.y)),t=clip((edge-120)/vy+2,2,18);
int x=clip(b.x+v.x*t*83/100-100,1650,10850);
d.u[runner].a=accel(V{x,hand>0?360:7640}-drift(s.p[runner],t));
}
}else{
if(o.wallRunner==0)d=presswall::recover(s,left,o.wall-1);
else d.u[runner].a=lunge(s,runner,o.wallRunner,o.wallOffset);
if(dist(s.p[runner].p,b)<1050)++near;
}
d.u[guard].a=close?arc(s,guard,b,o):screen(s.p[guard],b,o.wallScreen,o.wallDepth);
if(trapped&&abs(v.x)<42&&abs(s.p[2].v.x+s.p[3].v.x)<109)settled++;
else settled=max(0,settled-2);
if(settled>=o.secureSlow)lastSlow=tick;
if(o.sleeping&&tick-lastSlow<=o.keepWide&&b.x>=o.secureMin&&(!o.secureTime||left<=o.secureTime))
d.u[guard].a=anchor(s,guard,o,left);
if(o.gapPlay&&trapped&&age>22){
if(runIn(s,tick,left,runner,o,d))return true;

}
return true;
}
V history[4]{};
};
}
namespace tl {
struct Tempo {
static constexpr int size=88,count=8;
static void encode(const Field &s,const V *prev,int age,int left,int diff,int owner,float *x){
int n=0;
int sy=s.b.p.y>=C?1:-1;
auto add=[&](double a){x[n++]=clamp(a,-3.,3.);};
auto vec=[&](V a,double b){add(a.x/b);add(a.y*sy/b);};
auto pos=[&](V a){vec(a-V{6500,C},3900);};
add(diff);add(owner);add((age-10)/4.);add((left-175)/200.);
for(int h:{28,44,60,80,100,145,220,310,380})add((left-h)/19.);
pos(s.b.p);vec(s.b.v,630);
add((dist(s.b.p,{W,C})-5700)/2600.);
int close=dist(s.p[2].p,s.b.p)<dist(s.p[3].p,s.b.p)?2:3;
for(int i:{owner,owner^1,close,close^1}){
const auto &p=s.p[i];
pos(p.p);vec(p.v,270);vec(prev[i],40);
pos(project(drift(p,5)));
add(p.cd/5.);add((dist(p.p,s.b.p)-2400)/2200.);
auto u=project(drift(p,5)+prev[i].scale(8.));
pos(u);
}
for(int i:{owner,owner^1})for(int j:{close,close^1}){
auto &p=s.p[i];auto &q=s.p[j];
add((dist(p.p,q.p)-1650)/2300.);
add((dist(drift(p,4),drift(q,4))-1150)/1700.);
add((dist(drift(p,9),drift(q,9))-1800)/2400.);
add((p.v-q.v).dot(p.p-q.p)/(360.*max(1,dist(p.p,q.p))));
}
for(int j:{close,close^1}){
add((s.p[j].p.x-9000)/1700.);
add((dist(s.p[j].p,{W,C})-2500)/2000.);
}
add((dist(s.p[2].p,s.p[3].p)-2100)/2600.);
add((dist(s.p[0].p,s.p[1].p)-3200)/2700.);
assert(n==size);
}
static void adopt(Options &o,Pacing &pace,int id){
if(id<=0)return;
if(id==1){o.range=o.hold=0;pace.armed=false;return;}
o.range=4;o.hold=10;pace.armed=true;
if(id==2){o.volley=16;o.zone=7680;o.minimum=37;o.buffer=285;o.launch=37;}
if(id==3){o.volley=34;o.zone=7320;o.wallSide=2450;o.minimum=58;o.buffer=172;o.tapIn=3;}
if(id==4){o.range=0;o.hold=12;o.lane=3980;o.wide=1860;o.protect=120;o.finalTicks=33;}
if(id==5){o.volley=22;o.zone=6150;o.circle=3;o.minimum=32;o.buffer=184;o.wallSide=2080;o.goal=63;o.releaseAt=48;o.launch=61;}
if(id==6){o.volley=18;o.zone=8250;o.minimum=32;o.buffer=160;o.tapIn=4;o.wallSide=2360;o.circle=6;}
if(id==7){o.volley=25;o.minimum=70;o.buffer=260;o.tapIn=2;}
}
};
}
namespace tl {
struct tempoNetModel {
    Linear<88,48> l0;
    Linear<48,48> l1;
    Linear<48,8> l2;
    tempoNetModel(){
        Unpack b(
U"񘱵񌘹򧌨򳦚񹳭񜹵򎝉򨐭񄈐򂄐񡂈񒡄񈒡񔈔򂄑񠹨񎡂񩒩񔩔򒔓񥊨񔥌򊒱񕉔򒥴񩒩򖭜򫖱񥋘򒵴񩒩򔭜򫖽񥈜񺥯񩒩񔩌򊔱񕊘򊥑񥒨򒥜񩒱񕉔򊤳񥊩񒥌񪒩񔩔򊄐񥂘򒩔񩐥񄩐򊄑񡂘񐡄񈒡񄈒򂃰񝁵򎝁򧎨򳧜񹣭񜹥򌘹򆸵񫿽򋱧򞀈򥸋񑲔񟳁򡗣򬈑򸣤񵧱񈾫򻯢񲾰򷵠񝯾񟭛񾗄򿀱򂽮򤑊򿜍񖗾򟴸򤛖񊶈򪴫򝙤񽧸򤍤񬬦񵽥򅬇񉤻򑈈򲎚񣫢򊕳򿀊򏠐򩏞򿑳񗻠򪲶򖶳񑄿򗪶򒟬򿥲򺲍򭤶򥞺򥆉򿌖򞿏򧄌񡶭񉇻񞶴񹳥񨑰񟍾񲋩񢈌򻟂񞑶򝿾񬫳򨖯񕍴򪫋򌫌򪾳򔨤򾉍򵢝򚕤򈴻񇸤񼓚򽙳򱭝򸦥򈬩񵿮񌄙򡚡򎸇򳽽񞳶򍣹񶽙򘽼򫠿񀫁򫼳񛞵򳭝񶾝򴟗񶽴򠤥򏴸򋃥񚷟񾉿񮴷񃨱񤞖񗬷򷏳򹍻񩇁񽯬򻾡񶽂񇴬򴩄򘳾񿿚񾪄򕦂򦮉񗑭򽯬񬛣񔓏񫿪򖻏򎮹񿄹򂾗񳭹񎫬򇖷򮋦򡶘򹧜򿄇򖀈񟟣򭼬񞼭򿷗򮖫񋼫񣏹񤞽񷿜񓜸򾕨񼮽򴪐򋛺򺌆񬿡񍮻񿑂񮅟񴮻򞷀񃔚򵭶񽏚򙣉򗙀򿯌򧯂򲦚򒚷򸋰񰐁򻇸򕐧򿊳񿕤򨎞򑤥򷙣񿃓򩯮򥀃򕳘򹂊򇬻򞐩񛣖򄧼񬗻񩑉񚛜򒰂񩧰򭧩򫈅񋷻򝪲򅷏򆾆񁢦񀲭򟗧񺤻񜍀񚢦򛜍񙕇񸖋򼇓򲺇򿓄򊐮򿸈񵾉򞙯񆾳򓏡򊙺񷴥򎖩򶖭񡰳򴆨񺎻򼿬򱃬񧚹򩙹򭞇񜳟򶷺򥌻򔸇򆬀񞼏񢲝򕌵񭗗񏫤򻟆񭹉񿔅򂺽򟤱񖡭򼕬񺐔򅄎򆀦򒐳񄣪񐔓񌤑񔔏񅀠񜅂򉑩򌑹񉃸򪗍񄙞򂇉񅇋񔿂񲲡񔠴񠜆񴮍򄁑񡃦񥀙񴐈񩬅񅆔򇇚񐱲򠅅򌧕򄑺񢠄򢀶򨡃񀀥񃔙򴀢򉔖񿣑򆺍򞟘򢎘򸙧򳚇򆩮񓤛񞟧򄼖񨯇򚅀򩈕񫵂񅀖񀖂򌡪񰹀񒄡򧨔򸍀򳥻񎣣򣩭񰨂񉢒񠍺򯇭񕐗񈺖񡙌񔜳񼑹򊔢򰉟򑣘񬕪񿍝񽭿񎞯񶍘򨌉񣗶򹆓񻑠򰒛񛓊񋊪񘕚񒞨񔆨򧈤񲞲򙀝򡆫񿽇򫄮򠋤򚁊񅀿񋊄򻹿򑅖񺔉񔌱񹟏򹢱񚤫򘷟񤝱򽅜񫏱񀗭򷭗򆼧񈪢񿜻򗸹򏟧򦧩򲏫򤭪򎼈񚺎򂏷񝨌򑏈񳯛񧔸򻲪񦺣򹿆򆬇򝃴򽔀򢍤򙟅򕂭񗗐򑉾񎰷򨽱򸋿򮫎򿭑񧗘񞈲򾾩򲵑񽋎򜖩򅊀򭍩񒴵򵡲򩌉񹈓򭹻񭶄񿛻񳶗򶧁򚲸򜭓򍻫񯛃񷜓"
U"񊔙񠰗񈃑򍘨򂕩򈪔򹪞񸲌񔼦񂊒񭈪񥉦񇓆򒣑񧕡򦏋񫑬񥉩򹊲񲹒򀔫񜔞񌬜񐃟񕍋򇎙񘲆񲤡򜥓񊽟򀯬򧼽񉼇򣻪򙠉񗗷񭕇򟩄򇮣񶯴򷿌򬭅񭄃򓏼򚑳򿝻񡯐񭅵򢳡񻥺񜪵򈢢񿕆򰊱򉜗򉭋򒚼򫯻򃩦򆔼񜲩򅾠򜰳񩺓򗝣򖷗򵽤򷼍񵐼򅣞񢕡򜲏񯺓񦠴򏛺񍀜񘍊񱎪񪞽򤜑񥛑򉳟񨳁򺋝񠌫򏀿򻄕񞊕񨙞񢞶򾞸򘨟񬱦򅖑񔈜񙼭񝂨򵕋񬐖񆒆񅳰񀁿񻚎򕪰򑋝񵼴򲽓򊦷򃷸򣖙򄆩򆞱񑖳񦈠򘙣񣣈򎔲񮕠񂚹򫡕򞜽񵤎񔻈򷊫񆃜򖝀񜔱򁇰򎾬򆨪򛪛񥵈񆖥򢏙񘷜񓹑񩋕򔯘񻮥񙾡񭺐򺟶񻧙򴑣񹻢񼃗񞮷񞘧񧷠򳕩򏧗򻁛񟭸򹋿񒹭񜸌񂲯򝯌񱂽񥵅񤁼򴉎򎙡򾎾򱥅򖿔򃵢򯄺򕞩򧤠񆍢񯫧񕰽񘲕񆷟񺯃򵯀񩽌򁝑򩨖򄌢񈶄񖆥񌘵񤛽񾵊񯣜򌍈򛷢񱩼򩋝򳷰򖒐򝔷񻾭񉥳񯼕񟀝򎌁񠧫񷀐񯜒񐼹򎯛򉔐򐴈򒡸򺽣򋂮񲲧񕐦񂠣񄥔򨺇񴮱񆪑񓓜򄦄򊣕񙒉򲽃򹄭񚝄񢐐񽬧򝎑񳛡񑜳񫵹򓲃񲫷򰨧򝖁򠉉񈖉񍎈񱗍򴏲򌮾򕒟񠒵򍥰򾸀񵗢򲹭񋒙򳧁򾌘򩲢򕩘񍚋񣴫򎶕񏁐򪎭򙶵򱖲򶙅򮰏򑀧򂃮򳽉򖞄񭸢񍽆򙿙򚝝񟮿򟛾򡻐򶳦򜯗򊼢򁎹򽷊򺬿򸺝񘏹񚍉򭦝񀊵򧯩񀤀񦟬򅇒򒙋񗹔񂂌񶄎񩃎񠙂񘊍񆽠񝕨򆉦񨏃񪘉򑳶񨎰񜠜򚂞򸜋񅖎򐆱񀥔򤊝񴯓񎤞򿻘񁖮򎸪򰂊񨲤򸺡򠟒򃑌򲵚񊍁񃄢񀐲񆈠񆒉򤁶򂿓񊖶񼂒񫪌񩪿񂈈򁊪񔕐񷓄񜌕񩄔񑚤񜏐񫐵񤯜򡡥񺥒񌬼򺪌򆴑񀻒񏋑񒉷򰳱񑀚񱐉򠑕񂙌񹑦񂒓񣎫񓒚񘺃񮌚򲞄򲯭򑘜񙹸񑎢򚘟񃬈򇾤񈸯򧈞򸓲򜒜򯆘񅀎񀞁񎣂񢖽򿴙򖢊񘚷񩙏򑆬򑁾򤉴򅴸񙊅񏉀񔠙񀉡򐅋򃢹񊃑򐬶򾎸򀟡򅃈񫙥񹢌񍫩񜅌򊋯񂢦򢠽򧰺򫈽򥃞򕽓񄫋񺌹򖢛񔒖񚫏񢲥򠑄򒱢񠘴񱳖񢑦򆩩򢢝񢏋񠤈񲐲񢀚񕚻񥣯񁂂򆟭򒃒򈃌񓰄򊉚񕀥񥒯򌓘񊸻򐴮򽌰񿃡񖮧񴖡񐣚򅂍񘀢񟅆񚣕񠓧򴗗񝣋򠄊񀌦򽲵񰥴񟃃񻲜򿲁񾅛򩞛򥑟񙧊񢳟񥭚򇦄򏼜񜷊򾶃򌛕񮧁򿁨򡩩񆐮򧪰򨏨򗗟򧚮񧅦򉸐򹡮񨤚񠹔򆏃񆪔񔎙"
U"񴌪򰈔򄔚񋬂򪳣򨉌񊨷򝟗񓬬񩅬򩐡񊞓򑛽򦊉񱆓񇬊򚢃񁆡񊚬񡋍񼌝򟡕򈃌򸽬򲏂򵾋񵏰򠗳񧫺񌆉򮴳񀾺񚿢򯭓񊽟򬹱򾥴򝣾񌃻񏼬񻮕򳙩򁤦񣔹񿧳򜵧򟘛񖛝񧿗򙻧񸾻񭴼򺦺񷯢򟯠򗷋񓁹򮹕򌞋򘴹񷜠񿲸򍏯򹕛򢼍򢡕񽬫񮚤򭁆򍺺񺔽򶮋򻛷򍩴򰌞򃯜񹿪񡵹򝜽񸶠񦲢񠖓򸴜񹊃񀯐񽱮򎍴򓷑򜞕񲴈񼨅򏞱򮯍򽍈򥪹񉼢򹷾򪍍񪧏񡖲񵫋򪆢򓉆񇙟򡑵񓙫񞒨򏓪񔖣񇟩񪨙򺘟񏞆񀔔򢝂򂺤򵖏򿓗򼤧񙣩񾝘򗿹򊓥򑊃񻲪񝶮񓘗񓎓򔎗򱜬򅝆񌻵򾟳򬺧񼱣񾞄򯞇򙷗򩴾򦙮񰯾򫜻򑷨񉽖񧶐񷥲񈝛򲓘򶸈򨰇򺣟񝄁񳌮򣶅򏤤񼱇򻩭򖾋񂋷񱦸򣗲񤼿򄰓򔣥񵛙򢺀򯻵񝸞򰭦򺡨򼱡򫵫򫥹񃺖򍗇񯉯򲆅񥍙񮄃񵽷񓎭򭺹򉭯򐈷񁤫򗼗񟫟򝜩񗓌񺶸򚵘򇸻񼨩򎹿񃹏򣱕񰵠򄲟򼆉񥦢򥍇򽱥򑽩򠨖񅅰򧍊򆧁򜠹򳓅񱮘񓀱񤵲񉟗񓅅򦾺򧞊򢲄񚩈򸬊񕷼򪿷򸿀򗟽򮭧񸨬񯩀򜙱򀪡񋫮򿻢񻳵򋿓񁵟򩔭񮸋񏱎򗠾򾸃򖶔򳨣򧂉񛥷񇆃򜖬򤑋񞿉񱶾򎘳򚷲򜞲򤷂򗗈򫣣񺟨򘳪񸋑񽿴򻯥񫯦򾾻򢷓񫈵򟲺񔇺򔵘񛷿񓡉񪋪򙸖񭾈򩖳񃞜򞞃񓙟򪯻񹄽򽜰򸷇򴮻򴄣򢒚񬵈񫺾񾳑񤰚򿁾񼶿򞦚񧰧򧁍򅀔񢇎򁅪򌣐񱩗񹶰񠠭񨈏񼦝񙈼񜝽񕯷񁥶񉡺򍻠򴨀񥿕񦑦񶨖򪙠񴉇򈇠񨴘򰘝򶅔񦓑񁩚񗴅񌪝񌦉򄒳񒇼񉙘񈸪񘩚񖰓򂲙򨉱򘺺񙂇񞈈񝰉񭶈򊹉񜠫򠩯򘾡򆘿򐮹񈤆򟆋񣥩񍋳񤣓񵂓񙖻򥳔񹰋򝨱񎈩񪕭򣃯򏠨񖩄򁂙񉣄򩌙񤐑򶎴񢂆񞷎򃎟񂊂񪉚񁁑򗡊򐴃򡣬񰠸񠈤򒑊򊄜񊴽񴄓񩔫񨀄񆡎򉜸򆶬򳩜򩊫򍸃񆍍򼏬򘟘򛂐򖙤򯋁򟰡񯫛򜫗򶺱򭟃򿷰񖴱񔙗򵽂񆲾񕁫񟓿򊻢򲯇򠷓񿔇򬪦򓹉񑶔򿟊򜘟򣨦򏣅񚻞򴙔񦽹񗎹񹖃񗤼񑣜񂐀񬬸񱸯񒹓򶌗񈌮񋏧񔳌񈚭񞕥񴣅򍇴򥈸򻔞񼁸񵚺򙻾񢓉򼺜񰘽򗒈񔝆񆗖񌱼򆎓񛅣򹟇򲍺񝢍񑷑򪥤򮛛򢲵򕉇񡒵񒣵񀒄򆼈򨂀񺐞򐺬񥠥񵤯񅒳򞔂񡾆񤒃񽔙򹸷񔨏񪙔񬉬񻶤򣝎򫋱򅢮򰥣񮚪򪥪񩮧򏲰򼊌"
U"񅮔򔦄򿗽񭍎񓽮򙘲񕑖񟋚񞔢񓄔򊕒񞨗񂠵򕌽񋖱񳋵񔡦򦬓񀙈񷤾񍻒񳌌򡂼򑗘񃉙򴋚򣔅񶄴񂖖񕷺񫹕򏴲򒏏񼝲񨵠򫚽񐏏򜞮񕚧񠑖񡥵򐷮򉢒񊐬񆕂򃄚򅀋򅌘򣂗񂉡񮢽򺌷񪪒񓣟񇙧򣮘񒌈񏯩񱪬򩨫񣋗񳵑񃍓񌜽񄀎򐷕򉝮񠅶򢔶򳹗񢛡񕐀񞛶񗝮򊎁񭫎񼛗򻗇򊓓񣼀񞟳򶠆񽈰񛨵񏿔򭥶򿶾򿬝񼝔񜁴񸤃񸧖򠔻򓦢򹇺񰹗񫲸񕽋򣚘񘦞򷾚񨮃򳍑򰼩򨁻񻂮򿟖񪵣򟵱򄡟򶕺򕠸񑩇񅑟񃃌񗵞򾻀򳿆򓀧񅿧򉼎򄧇񇙘񫊏򜟾򟻈򍷦򐉹񜻽򉖫򕛫񮪻񌚴򵙥񻮴񜦜򚿟򛘨񾟠򔾏򝱺򽮅򞝑򥾟񐳪򩸞򠛎񢀗񇇡񋐂񐨪򐰝񀢄򀄑񉅣񅏢񱓌򄜼񓟃񁲞񭇪񱅥񘁲򮯀񐆇򪒊򮝵񓄎򞁓񔅠񤊞񌷅򊐘򸘂񷨀񟆴񺚖񑸳򅯋񦧴񹬔񕺕񀓀򅋍񠎗򀊕񊘦񞠂򆠰񧊭򞆿򦡝񂒉񗵐񏼲񯢵򱑣򰉂򍕦񵌵񴠒򀄺񚜛񁋢񍞏򹵙񙨮񓲃򩽈񂆹򺧈򛯜񳒻񹔩񌪌񡡅񐈕򧰰񁤌񹤓񮐌񑖘򁇺򢣴򥄽񲑎򘇩򖋹񈧌򆎪򑅰򾑲򱩪򊌀򁧑񭈐񸳆򰢜񬞣񎨑񐪏񩋇񫜷񄳑񉒀񍘤񀖋񊎢񼒌񤥴񉡁򉁏򂴜񌠸񃴶񊘣񉀐񆛯򈤭񀘉򡎢򌡛񍒑򘁺񉕃񁄓򣦌񏔨񅩐򏸼񈚭񘵚򪽒񣉤򠖯񀂕񴔎񬞂򆘤񪒧񆠤񣫌񥐝򱁐򲔞񒰕򃨌񢓸򄱴򈌤񰑑򔤯񄵐񩄨񖜘򀨪񅂢񄣱򲀲򒩊򠄮򘸋񸑠򉜲񲋢򎩨񃫪򒴑򍖲򍔻񂰀򚩘񖃏򢫰񁣩񪱏񁇞񲠗񧄦򘮞򙽳򍑝񖪚񬽁򌆅񆱵򓪖񩰜񅒱񀹱񼣹񸠌񲁪򷴯񤃶񪇦򎒴񾲏򅝚񹒙񽺈񧠃񿃒򓸡򳽯򄴙򧒺񪏼񷝍񴬤񗰀񛬠򳸗񡥷񳪓񧲠򒉻򛔹񏟓񮭴񟪦򩭆񳙚񎟇򏝏򅪧򉩾򩔋񝌥򆵜򿪪񗊞򢄀񍐅򥾏򶟠򨁶񸖤򗈧򦾉񡱼򭝇򬙫򴓌񚗝򸌿񭾽򞰰񩉀򫿺򡔪񷔯򔝢򦙏񍺜򞻱򵤱񟸘򌸹򷣭򍻔򠳲򞇃򜘅񛱮򗊡򳙟򧝂򸧓򑒦񼻺񼾞򊼌򚐫񕄤񦃅񁉤򁐒񑲦񒱂񀆧񌆄񦑄򠊴񘝘񳄖򍡸򒌼򹚧򊣦񖙛񵰥񬩤񃦊򆖢򂡙񋌂򋕟򈃧򍣘񭞸򜫍񬩔񇣱񂯼򥣽񤃣񃶢񟬾򍮙򞾞񸣝񶇔񑝔򽮟򆷟񔑟򾘉򬫈򎴐򨟡򭢙򏟆򀢺򲐀񲽹񪾭򋖇񲨎򯀃򔤩񃿗򩈣򽋨񈬗򟠒񶵽򎈭򖏐񲾃"
U"񊜫򾹺񼐩򪮫򐳆񥽯򤟁򂷻񒯦񫲈򮇟򈸦񽯨񑏠򬲔񍕯򤟸򰎂򤋛򿚞򝹶򰣡񀵡񌞫򱖟򺼎򂔻񹉅򏷂򹈍򚿛򈽩򍠙򢺸񙂨򚚛򓿹򮦣򭶢򮑸񞉱񄍺񟼴񛱟񐐨򽷏񑰏򻻌򊈡񞚁񪡲񬻏񯿯񰈀򺂾񦾃򊬃򶪨񭠻񏪙򘜑񠮂񿡺񋟘򸗁񳱱񾺳򼥝򗍈򬼄򍀂񭍭񷱓񮸱򷔝򄚆򩵺񬺇򽟴񳬴򋥞򿒆񭜷򾺴񮬐񿥢򅯰񜛵񌿻񻁁񟐿򬗂򴍵򵦧񺒷򘝴񗨼񕝯򘫖򿯍񙧭񁿨򦋿񀖆򯟬򬏭򵿡񐡚񽹭򺇼򯛂򞝝򬍴򍼕򟥄񒾲򾋅񧬒񾶱񬾕񢿵񷈄򏗵򑖗񎰗򒺴򮡸򲫛񇱻񣎑񎦫񄫁񒇸񑢮񴞑񮤩񙔳򯷬񩃊񖁄񗠎򫣘򢧐񾑵򳯘񌃗񦰈񙤏򷍫򅩲񒺗򔉮򶧲򄰑񽗮򑎽񅐉򩰤񀓲򓙅򢖾򓂸񢽗򿰎񘌧񨀪񒔄񈋉񒂔򹍵񚇂򢴯񄎠򻵝񊬦񀣑򲯥򐪾򖳞򎆤򋋥򲆱񨤏򑍆򾅅񴟒򠦔򮙨񅬾񿳜񍜢񪷍򃐐񄌝񦃺񺁄񟣔򴖠򾁔򺜸񉢃񈙔񡰘񥇟򪕬񧲬񺕯򡦣񀙖򁦠񌭎񁞣񚀗񅕰񃞿򴳺񘼙򫿰򍏝򘑞񽠶񾼝񙞐񐜛񆚳򀬹򊺍񞄾򻐈񒳦񉘹񨘺򏍥򊠖񩌹񴲩򘭔񕭪򩉢񚾇񞕝򒲶򒜕򄜘򽩪򲅍򏴳򔣗򂢸񫶮񳙩򰩃񩕞򙹬񌅩򵅀򌥎򡀻򽸉񟁣򹻨򥯸򥙑򬽍򫹓񈩹򌂬򁌣񴵼񣒿񎟰񃋌򍇿񘣺򞁜򥾳񜟷񕽖򨎼򂓽񺅥񦜷񵬃򺴎򇜡򩝸򓨣򲵞񍟓򠀓򒌄񟮗򤙼񭾃񵒻򞥐񅲴񈛱򐗪򠴴򞘦񈙆򇔔򐬀򝲶񐐵򄍝񌗹񇖞񱧆򟣘򔂅򘨞񥗙򆒥񾓅򖘓򛷒񌌤񷳳񩑧񶛋򃍾򛓚񲬴񐂆򔤵򉻽񥗻򉔌򕞂񩘗򵊤򟅓򘞫򐯱򜟑򥓫񳮰񛪳񮊄򴻲񔻅򥈳򵿳򶆓򅲷񃶓񞱌񚐙򇞍򿢉񎦵򠯭򲟕򤝟񸘼򨝶򽪦򟪅򆔲򅔤񗗬񐊴򧼈򯳉񣵎򗲩񳘔򲯔򷫍񛌽򎿢񸾪򯻮񋀧򽌤򴭿򚶓򮵪񼪣򞹮򾤸񝟹򃓮񆬘򻨐񮚺񪮳򗅭񓷯򺵂񹑳򊓕򱪾򊋸񫽇񷆈򍴧񼫛񩚓񃢜񃑆򫗆񭅻򚂴񻤞񞔭񢭣򠙭򧚾򓙆񟕻򎩟򐽏񙮰򄠎򇭺򈸤񔢶򁲝񩩳򟴨񍖄򃄙򀢥򁊩񇫵񒢺񸦣񉠮񾇤򠑣򨼓򪀤򀨧򭝆򼷅񯬜򹝾񳁳񐟻񝫘񙪁񋸙򶧼񢊁򏴑򲅦򪵲񝏿򮽘񟰶򸚭򳌢򔪏񲏖򢗸򭜚񉙓񼎋񇇆񰜧񅖮񒤸򁅲񊪒񐽫񤦨򔡄񒨔񈇔򩷥񜻃򊉲򐿫򩠟񘒲񎬰򚚁"
U"򃠡򒕂񢉺񁘛񴘘򀉉򌮏񻿵򯙝򓟻񶸧񆧋򫟮򈵰򢢋򎏷񦜁򻹦񊋩񻦬򡙞򉔸򁲴񟘼񹴍򢗳񨮹񉻼򿥉򕁰򁑛񖬷񆤀񺖬񳻖񢝿򣃴񶝠񨆪񤁎񝄔򎄸񯟦򤇔񺣣򿊆񙏊񣥹񵍆򎾝񓲕򱃆򦦟򍤩񊇨򏢑񑵂񇘃񾔯񰤐򊀹񉹋񩣢񾥙򟠎򟩬񜱯񗑟񆯵򨗫򝈇񣃜񰐇񗘁򀽫򲙀򈴻򅝠񚓋򛼡򍹃񻃺񿛗񴁹񦩂򬴮񜸅񠦿򴓡񏐱򺆁򁘁񘕖񓗊򭩎񬿋񙺃򌮭񉙵񋌞򆴴񫴗񿗊򇲘񾇛񾨂򚞏򛾛򃬴򇖁񍒔񯢣򆺭򛦕򠍘񛟬򠼹񺡇򾄡򶃠򋗵򦽟򒩑񎃝򦠒򯛹񇮷򲔢򻓁񉅟񟒋򸻥򾜙񞊠򨙘񥉑񘬀򮁴򾍣򪕑񋄯򡽫򩳗򍍧򣏟򽋅򎯶򕑋򆩣򼯈񟓜񳚺򴺃񁱔򲅇񚪡񁁀򢻈򽍛񤷂򋗳򉃰򊬹򾓄򔵭򴗢񑫸򰭨񥐓񅥥򭻜񈀺񜆁񏊴򛬧񢬒򤦗򬋇򞎜򱚚񼧒񞔐򩾺񹛩򋩑򠀙񶏐񂇻񽪵򌏁񊥗񙨈񚴑򖓕񤄌񸨛򤬞򱐆񱴈񌍗򍴸򩂍񾌱򋑻򙲖򛶪򉻓񡼕񀙎򀡈񔬪򍔭򝽁񖍬񄰡򑜺񼞞򗰉񽸽򅪅񗪙򵼡񭚠񩷐񟟼񅒶򿰡򜻶򚃛񪾌򅥠򞳌񵷌򩙘񕎹򽧠񼏸򼊤񓨙񸈨񆑦򼌮񋓔񃐒򩝂򓡵򬓑񦊭򺅯򃩏񇽘򬋳񒝵񆯤򔶍򫺦񾘙񦮗򏳭򽭫񧚋񃡺񆳋񩞂򕨎򖶿񶭥򊱑򶣿񤼇񥒭񢲳񑚬򁞧򐠴򃭡񋇨񢨙򢑵񺌮򌪓񛆈񛭈񶈏񳉟򮗩񬚙򩉗򭊳񤣬򗯐򃺴򮑃򦲋򛁂򝱽򹶅񺴓򏠅񎦓򪭒񗯒򵒆񻋎򖽙񣮡򓝃񮣞񷾓򥦶񘂞򃷥񷝘򑽸򭉀񼿎򒖠񚏒򩊰񕼃񱷰񲯖򻆈񺗻񺊠򸚍񴴊񙒅񼿦򓦃񚾶򑬳򣁆򟓒򀐩򝂲񶝭򡓤򡯉򚫮򻩼򢒆򄾢򏤒򎉒򎟔򆓂񇼔򝅂񔴸񻀻򶙁򁼹񶖻񯾖򒴌򥌯񖁾񚥿񲧟񵁠񝏬񈂖񮱩򉋾򈰫񞔟򢀦񟧀򬇝򘴴񣤜񼬿򁩄򜡌򱬕򷙡񢝱񊚹򎦻񶊖򪡤򘷡񤹣񹢽򲙬񕽶򈼫򺉼񥳇򓲿񕖧򌴳򛋒򚋋򻰂񨲱񖟪򼗾񑇢򪌈򹢧񟎮񧩵򳂈򩲽򮯼򧈲񍐺򃳞򾄴򏘲򮧟򩯍񙩶򉻁򧪹򓜜򺷣񻾯񯩉񪇀򩝒񖸿񷣾򾿱򮜚򤾻򠌀򂥊򵱟򭤔򘈖򨃒򪳕򠇢򉦀񉉔񠲎񔬍񘺗򑳯񀁎񸓥򚇻񇋃񅷍񶣜򕁷񎝝򖛄򻹢򱘋񝱦򻨈񾖦򤶫񝚿񗺳򽳑򮿻򫬖񵲤򗭒򝟧񺷠򽿰񶈜񞇁񲚟񟁋򵘘񴵇񙏴򚼖񞊁򕄶򃒮񂘉򠡵"
U"򗣈񹖈񥅞񮕐򆺿򎧍񑨎򕡆򲊟񰅲򺘳񌹘򟳎񚒏񘼹򡇫򀍏򋊭񠕐񪓕񍇐񏚙񤣱񖦥򡸲񙹄򤳸񀊭񺚄򓱁򢈭򝣴򭨓񟱇񌏉񹥚򅏰򻮣񁿊򩗂񳇽񩫣򿎉񶁐񠍌񴜫򊊵񀄥񮖌򔋴񅶖񤞕򈻰񱙇񱡺񂤺򡫿򇛹򂰡򓒚򘜒񑎨񉅴񿲬񸪻򡁟򄟁򊽎򙉆񄅥򙊚򰰰񪰛򪦟񂧘򼵧񫦄򭈮򚍟񛓱񶷕򨀈򈹿񏬒񜸽򥤧񽔺񑽉񏮲񍏸񶱌򻪽򄑓񹈅򲋗򮩥򰞓򨷋򃟗򽏔򰀁򛷋򏴳򬦅񺿀򴫤򭤇񖻯򩖼񳒳񭿉򇳂񔼭򈋾񿶗򄐾򄋞񭃮񰿇񝲙񄪒񲒬񚒇񂽔񡞮򝡇򲮎񜂹򌾧򰑔񉘪񺖌򿿱򫐷񐷱񑲄񂺅񦾱񎇬񌍧񛑳򹛘񨖿򉃣񾏥򳱬񉖾񨵴񂘟񰪤񠭠򇦣񓾳򆚚񹲞񆭑򮺷񜼗񖴻񐄢񥉢񩂛򶚃񿬑񦙀񹰝򉉤򊜚򅫏񝎽񞴒򨹽򑔌򏊻񕞜򦺫񥚁򂚊񝀅񿌫񰍬񃯙񄺭򰧜񛭉񐷨񭄮񉁡򙞞񚭈񴂣񌉐򓘧񝪐񲛬񨸔񩒽񜘢񝧦򠬉񥒨򧒌򚗖񪼉򻏔򣯥񮰺񈺭򧹰򒵌񶟜񳙧򾈱򎓬򦀦򘅐񾖵򖤦񦇎򔦓񙠠򓆰񒛿򁒵򦯹񒳣򵻃򑶜򒚚񗄘򝏚򓼽񟢄񑲣񧸧򖡝񀰔򕈳򹁵򇛻򧾣񛣫򎁗񍹮񦠗񚉞򱺴򐩧񥟇񖊘񘳪򀄲򌍁񮟃򔋎򡳌񀀀", 7744);
        l0.read(b);
        l1.read(b);
        l2.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[48];
        l0.apply(x,z0,true);
        float z1[48];
        l1.apply(z0,z1,true);
        l2.apply(z1,y,false);
    }
};
const tempoNetModel tempoNet;
}
namespace tl {
struct sprintNetModel {
    Linear<48,48> l0;
    Linear<48,48> l1;
    Linear<48,40> l2;
    sprintNetModel(){
        Unpack b(
U"񔩕񌘱򆎤򳧚񹳭񜺆񐠼񈐡񄈐򂄐񡂈񒥄񩒥񔩔򒔳񩁷򎡚򊔭񕋖򊤲񩒹񒭔򊖵񵌞򚵴񭓙񔵬򫖽򅬞򛕕񱒻򘭤򪖵򅇞񺥑񩊩򔩤򋒵񥊘򚥔񩒨򔩜񪔭񤩘򒥔񩒩񒥔񪒩񥉚򊔏񡊘򔥔񩒩񔩔򊔰񡂘򒡌񨐥񄈐򂄐񡂈񎡁򧎨򳧜񹳬񜱥񌔱񥹓򹞺򽟍񜫼򽼽򴷕򔹑򀮕򃮧񲾺򏆦򟾅񇠏򍌺񽽳򿸋񓺲򒗭򱥟񻟟򎋊񿻰򭰓򧀈񻪂򹱭򱟫񧬺񧿠񹎷񿯠񯫳򞯨񻢅򇿣򢏻򳼛񋿼񅿽򯺺񋮷򺧶񏟼򴘌򗷉򽽗򿶽򅯿򾇫򿑌򹠝񜿁򘇪񟄁򏼓򾲊񟸙򻐆񶄂񎛲񏫦򎶧򍿥񌾽񇷛񋿞򘶵򷄃񻲃򤳀񏿶򵷩񟻕񦫛򴮿򥯴񌅍򻭝񇥏򀚶򏹟򞧹򖏴񷄁򸰅򿟍򲟵򘰕򅴁򸟂򑽛򽓲򹎃򣙋򯐛򠲹򎼀򫘋򲹴򳏖򀳢񷁥򿭙򗰒򽘀򐽷򮞳񁶵񿴞񌋲򎷿򡽯񵢅򎔭򯘊񗁡򽏺򚗅򖽈򕰸򫮋򬢆񟁫񗟣򁑿񟾀򶀍򀾒򭲔񏨜򿧍򑷩򈠧򸩐򠜒񳣶򴗉򵘒򷯌򦇦񪪲񎝳򾻑򮟲򭛵򷸬񆇾񵕴򏾙򃫓򗀉񞻢񸝺񤏔򺬯򿠠򞕧򫍬򧶑򻵠򮮝򶜼񃰝򷾲񇢒񷭹򙮉򥮩񞽃񆉏񜢿򕘷򚉚񫤟򧜮򶨣򐃀򛺖򙭃񭞯򣸚񢑪򤓰񃞞񞅫򭊳񁑈򌘘񕝚񞤃񉮡򍱒򐉾򝁲񛭆񖗘񡌛񺩏񉜶񢍔񐛕򗐪񺒫򶒎񏃯򒻜񏩵񗯪򶎞򏳳򗫉񪝤񓽍򺟥򧶁򏣶򳞱񅸦򑧜򝉳򫽊򩈊򻩪񭕗򴱩񊧏񯵫񍎼򝎙򙹩񃯈򿗊򟌪񽫽򖨀񾯽򽥄񫽻򵿩򔔠򛂩񾧲񝩵򄱪򸏊򜗄񼀡񪂶񓄪񬤼򢋤񁽶򤱟񎁒򇓒򳵘񆆄񨳵񶝵򙟯񿺜򕑉񌛤򣍫򖺦񒟢񖥺񿩒񞲵񴪉򋙬񰱈񽔘򑇭񈫉򕂦򦞶򑽰򲘽񎫧񻩋򄷟񡘢򚭆򕾱񚎡򍴉򋑩񸚌򄲭򤴙񋎘򑁊񉪘򌤩񼿷򽡦򜍗񩫒񘚃񰹚򣙿򣯣񳅈񅳓򵲹񺞓񲭪򋹓򂊄򬬽򘝂񄭩񅒼񌦐򄙠򹃧򫂰򙶫񞦺򲽖񾈧򫺒򀄑񎥰񘜠񢭒񕶭񔞿򧺕򶍍򴰌򊔺򆧋񬠆񹟸򩼵򜲝񋡙򤀍񈚡򉻃򡄏򩩁񼺘򚋲񲱮򻽀񊺬񾜻򈐍򆺖񥕊񜼁򔦚򡤼񳤹򥫋򦳨򹄑򧣭񨱷񅔒򶕦򵗽񝷞򪭝񑨧񵚍򆀑񠉈񲋇񊜵񳈈񴪧񙰛򆽞񂔸񙢬򙠻񆉠򥑻򮉆򹑐񂼕񕫑񩡀񳱑񎓛񜏎񺹭񻴔򥑡񹜎򯄥򇩅񯎶򹔰񢗍򩙫񁠹񙖀򰐼򍵆򱛆񏑲򼊱񮹭򵱚񒮒񻓘򚭍񎴥"
U"񉆜񣨘򪥍񛜠񚕞񠿜򧸃򒱩򖄴񌩦򙫞򻞎񻨳񷸀򶶇񯰙񚏘򟃔򩷑񐎗񠴞򪚞񷊡񞲱񯔜򹄙򘿧񸲏񵀹񂐺򉞌񡃧񖛎򓶍񆓀򗈢򦝑񳐒򑏝񈫉񦉱񞶻񝂼򢠘񌙊񱬚򻠢򲼻񢙇񁍆򤍨򪢄򂂉񪪆񀀘񬚹񺸲񎄼񂢢񢨵񺒳򆥜񪤡񒄻򑕦񺎉񦇾򉏅񱵹򍌉򢪨򙂊򹣠򋴠򏚘񊯉񹎩򔐐񨒊񀐚񶉼񍢚򖚔񪨡񪺷񳲽򉤍񅁜򃂯򀙗񘍵񘘰򘑛񊬀򤜦򠋵񹒩񦡰򱛴򚠟򒅜񻏮񯌛񰂲򔛍񝆬򔽘񯆯񃙧򆧓񬛑򎀿񻥃񢬍񃯾񁫵򽕈򷢙򢀑򅋌񀰹򠭑򏎕񎞣򃏹񺰚򒃚񳓛񫌺򇠢񆉢񖡢񅖊򝡞򲩢񄙄򐦴򈚺񌴩񲜬񇆫񎇩񈃂񴨨񄰔򳁰񴗈򖏭񴤺񒥀񽖊򟔑񄘈򖁏񀨠񊌪򰢚񀫂򳵢񅆘򄐕񯭊򆽋򤑤񦗸񪽖򳛹񻒟񝏈񾠦񼀋񭍄񕄨򊀨񊂝񡍓򼶍򌗝򲌨򔼙񩖖򬼢򼪲򯓹򽁷򛰷򗧩񓀦򣣀񜷻򼏥򺟺򰔴񅌂򝜯񁑦񂵹򁌨򮭶򹂽񾇹񝆻򿋅򵭓񁰶򂧴򊄠񞄥񊁡񦢜񔀔򂐈񇀌򰃞򊲴򋴋񔳛񠛅񬈕򁀐񨐅񀠀򊀨򁌈񁰶򧂞򉴶򡕞񱟇򪥙񪼧񽆪򃬝򚄑񟑛򺿂򉩲񕽲򗽌񗫜򭙑񪚼񜜃򤋺񺛚򯗧񦶶񽗝򝓗򋢎񽾱򫅸򤖎񞦵򭌃򎲴򄳙񌩦򛘅񮑉񣟆񨍾񕯉򥝮񧯺񾄫񼨵񋢔񦖇򷘼򱋷򴕳񑔦񤵑񤛀򄗘򉽙򫁬򯞼򈸳򑱍񇬄򥶂򸔰򥅆񩰩񦁄򦮔򺡰򥐘񄄉򳂹񅉡񳊔񟊭񄘀񙅂񆡧򑘢񖗉򡩸񣂄򘒦򺓟񃘁񦍗򬵁򣊓񽠹򖂻򬸌򌓸򈌙񲺆񙄖򫂾񺞝򌛳򆑆񫐑򖦺򟓿񺁱񚉻򑉞򟦚򟣭򈴌򨶞񐭧򂊪򃪺񿮪򩍧򄍨򎩢񏩚񵃼򽡳񧄐򖙀򃂮񦿫򿃵񾓴񖦐򪄽򙦺񼜼򃼂򲄍򢢷񳴐񺬠񿥲򪧢񹥞򁚶򈙯񏁠򑄇򯝊񺅬򧪳񎁎񸂗񡻍򔌎񶽦򘵔򙔅񐆴򣶗򰞴򸴩񚠜񨉪񥳶򔑘񵑡򂁤񑆄񖠚񱠧򳴔򒱓򶭗񩠽򽕕򒍙򥲍񌈐񠄆񑚃򐦔񍍘񔁴񐵚򼛬򡔆񞃻񘯛򪓷񛦿򊸙򡩂򨦽򛎔򲮟񟥟񝻥񋔹򬤉񼋮񷍫񘕰򘃷򋭒򭢀񳜵񗂬򔊛񳓛򦯄򔷝񇞍񉎧񓀈񷋺񦉣񣣟񓳛򭽠򲔒񫋐򌑮񚌊򜈿򭙉򨰉񟄻򍁹񨀻򁕨񍀞񝁮򀱕񢫣񂼗񶥚񥵴񌂨񂹐򅍍񝇴򪆠񐭎񞓰񲘼򟥜򊺒򅱉񔀢񈜈񰋬񊕜񠄐񍄮򋡻򕸴򕅅񞜊񢥎򜴺򩠾򊴖񨮴񑔈񒺹򹏣"
U"񼡠򅾼񤔞񵗱򔦫򔲙񩍾򲩸񇣄򷉵񗦳򎧰񲅚񧧑񪠙񢔇񶕇򊼑񨪠򕻔򄻢򙚎񻍃񀿩򾲑񥢹񤸽񽉫񴗘򎢏񎌐񣔘򚩺򈗬򻯕򗝙񛍏񑢕򒺈񭨼򕵷񂰷򋢺񂬵򃽱񢣯򒢢񨬹򘍇򒥤񛩏򫑹񟊢򹿨򉘱񎙁񜅛񷥺򜮻񉊨򓍍񦂈񰫇񢍄񨲑򌡴񊀐񡓺񞴣򽫽񰫊򄀳򁅔񻺵񋳉򺦲򸧰񸚓񠓃񆒿񕈟򑓵򣝺񔫭񥒠񱬜񞃱򛝘򗵘񎨂򕉺򴲨񣓘񒼾񺢒򂍱񽈆򺦓񪶁򹕛񆒵򇘮򚭆򻊝񎩩񼅩񕆙򪢒򯾩򗗏񥻞򟾥򪛽򻚈򭑋򸮵򬈉񿸅񸾽񍭎񾦽񏏟񺖰򭛮򫓇񣿙񶘝򾁒򿣆򼿪򯘃򜻽򶯼򧱛򳠋򫦁񨇺򻹶򿷭򻾠򽫼򬥋񭹣򁠄񆽲򯯈񸵹򿿑񟥹񏪑򭈇򟷄񫽊񷔵򿕚򋟟򗗏񾸍񾽴򱦩񜹿򙻹򭷓򺗝񴮑񛣷񏮋򝭱򰇣򨀆񾊸񿾧򒺩򾥖񧼣򱿯򀚦񃯋򇾿񻶡򿦆򫪉򱊹񸟣򀆺򜟺򹯉񾝂򧿧򽺅򵘅񩷸񣻖񪺒񎦷򬊍򲐁򿣫򶥣򳈭򷽳񮮸򻺟񆵹񺣦򠞯񓰮񎂲򝷠򷧞񝯟򿩎򑻴򡁀򯦛򜹓򧖁򳿹񸮥񎶲񏾅򪟶򀾳򻟘򜾣򝟣񻨞򭑨򯿓򸌝񤳡򾆡򛚬񁗎򾾏򕟮򶼐񫮐򼐍񯇺񫧥򿴇򨠁򺺓񇿭򸺴񏵨򟑩򿑰񏟾򮪉򭶉򷍉򌄆򭊆򘈈񾄾򝰵񗺚񍳚񸼉򺽣򫫰񿐲񏿊򜟘򿔊񧷏򏹒򍑋򼫙񶢄񇾅򮂊񗥀򉽴񵵮򿐯񹤈򳰃򾨄򏕅񟕹񟰔򻏭񸛩򨀇񡝗񫷰򏳟򪯹񼻠򙎙񶛧򳟛򽅓򶩥򢵼򒞃򟋧񿏓򣩱򍳸񀡫񧼍򞚫񨺕񥘡򳫥񜒇񣴞򴞘񻏸񴥘񺬬񌮶񳖀񹺄񮝰򳣪򞝀򾉼򱐯񕤴񎸍򋃽򝙵򘅡񒍐񧬞񇏊򖘈񯜷񦶖񫕻򫧬񊙋򨇵򃳲򕨒򦭪񴝎񼼲򳡁񖳣񵿓񼱑񡻡񨦛񝋜񜺢񧎏򝶮񺺸񬈬񙣂񝞎򗂍񶏋򲪨񿎯񓁋񃠱񘬿򫑚񂓂񢲞򦋄񽁯񥵜򮚈򓚲񼴫񝤈񧦞񵯝򺹑򤑩򹹬񾮚򍋱򡜯񧙽񗂒񎗛򺧛򧚈򖭆񪕯򗘭򛗡񹈓񲧔񖙱򶤁򸍧򨯊򏜾򝜇񤆨򪷜򏩿򖲫򳍍򻘡򮑡񫘷񥉕񑬞򮘭򍧺񔯵򌒵򈏢򅑿񈬫񱝁񌇵񨏍򌷲򥚋񼝗񝢯򺮚򞣳񻓌򥪧򊻳򠽕񣇈򟵁񑐋񸀷򵮆򥉆񫷒񵾡򃝇񷁃򇾤򏅄򓊩񍛳񼘁񜼥񳗪򸅉񕂮򹞕򶮤򟳶򣊨񉄅񦈥񳞓񍱧񙸔򖃱񩵕򦇜򌩳񛕨񽕒򇣩񫌛񊊈򁪝񉗍񵁠񟸊񢘋񝤺񩧇򕯨񻅷򮖪򽤱򏋑񯥛򺯤"
U"򨺊񉗈򓹗򃕕񺟖򔕭񽛶񬵏񴿊򖙵񪜗񓧎񡾛򪾻򦷂򷞍񎋟񽐀򔩘񃉥񳽿򖿏񄺁򿔧񰼝򱹜񒪯򸛢򾫵򳴷򢼥򷐇򋤄񾄨񣥴񟐍񳴽񝗣򶼕񺭖򛔹񄫄򛛓񖋷񂳘򖮳񶍈񞬊񏌨򲾯񑑫򛕨񚑹򬑫򥖪񪽦񨺯񬻗򰿿򶒪򗧞򺗢򠨹񖏸򧘟򛅠񀂂񕁃񡮢򆘠񬉍򌫆񎔶񚶦򕨗򎁽񊕲񱕢򄚭񃁹򉺂򵺇񥀧񕎚򱡱񮘘񷈸򌃜񗏘񄨒񗗚񐈖񌅍񘟄񳀹򹪯񳓇񂄬򵇛򱷊񓦬򄐹񊊄񻫱񛃀򸿀񔻜򇎚򏷍񉋎񪜁񙂺򴴼򈬗򐥵񣒒񯊲򮻗򂬟񷣡񗽄񹧎򢵽򗯇򶄁򆱅񾉺򴤕򟶽񡎳򭺜򥟶򱶩򇒊񱄪򵊍򲦷񑟼񰙿򉬏񥖸򮷥񰆠񄘶񞳏򍳟򢣊򆞢򸋤򫟉򧤧򣮬񗎆񀍁򱓥񙳩񌨙񐧛򢣾򔅐򤕰񢖾񖡲򫈞򴲁񥆸񮢦񴣥򛒜򂋰񓪚򍃙򴭇򓪣񋜁񠫌񡕃򠧾򎊕񞐢򒊽򍹧񲶃򁷩򳫠񭢮񮱗񌎉񖤒򨶔񥔚򗥼򈛲򙆄򃪋򎜥񦜕񧯭򲙪񶠦񎯦񪶟񑪅񕷨򯙱򇊀򖽴񳒄񟮼񹫡򰿁򣱅񸕩򥚃򦨍񙵏񯸑򰲷񻪕񟧙򞗏򞛴򴼌񴧎򢦗򖉩񔳥򱞧򉳲񮗔񥋅񫡥򆟜񩛞򄵌򒅵񵉪񾗷񮧪񺎤򞉟򍦢񐢓򷆆򴶌򜮏񛨊򙴵񚻨񳬞򩑒񹱌񺄻򎵘񹑙񸓡񪟐񤉋򽦂񦌆񆧸񳩟򎐤򡃒񮷒򠪙򮮷񍑋򪩠񐐷򺌪򥉒򠪀򫇠򾵯򔳘򓓤񤔞򰚧򔃓򺨻񜉍񨈂񵜓򆝟񸅵񩴪񁻖񬬂򩍀񺋕򒬒򚪍񩣹򄆨񎷫򚳀񛠎񓅸񻷫񶗴񱞙񣱮򖘿򺾫򭨣򽉢򋚣򍺥񽄉򭷠򨭖򻥂񿃈򚛙򻇸񯣸򽏺񅜦񾂕򵯟񵶊񖹵񝗶򻷲񺆛򘻏򊲿򮈧񵪿񍫉򵨼򭠥򎍸񻛈񗌔򇆐򈤥򐺯񱳒򏅓򉠻񪪹򇤢򧒓񣀌񪞖񞫢񏖐񢸰񑧮񩵐񎍱񊺏񫠝򄿠񹸳򋩃򶿅񹎩򌡤򾻬񗴀񯦼񬖧򝪆򦢉񭎗񉛜򮽊򛯩񢿏񋰃񔍏򜽭򻷍򶿿񸆙񅩉򯝉򑊠򭠨򶸶򈼫񋮩񯡽񍮼򬣁򎫜򾿼򟚠򗏹񘗱򯼪򞹨򑣥򼶋񮓃񆬶񝡪񰋝񆷎򄯓񶅞񬈑򫊐򝼣񵧾񙅂򲐽񄽝򫺖򛗄򲹣򨌯򺅖򅀾򵚛򇩃򵹆񷴬񯚔򕘀񓳾񆢮񄭵򎪑򽅉񣮇򹋓񵠇򷓗񸩟򵤄񆎒򛨸򕟐򆹑񇹌񖄃򚳣񒑞񔨊򆵞񍇋򊈑򝰻񖦩񘬰򈹴򹔇񎈜򁊢񵳌񰻜񕟌򓖈񠶟򇺤񇜲򻵁񣉞򭻙򙧌򇻁򒐏񸢊񔴝񙱨񜴓񦙽񜝪򆖿򤁡򂉛򈔨򄂿򭰬񫡋񊚚"
U"񉃺򍎜񭺁򿙱򘕈򵏣򙶍񭰫񴥒򙘽򮈽񍃺򬇰񀻲򈸆񹮽񪴳򮼸񫫑񀡐񂄪򣒲񈐀񂨅񵐆񤰤񔈒򇂈񨑪񀰅򀃩񘌎񀈧򽇠򶆲򂳟򊳁򧏉򣹋򍼯񑕱񗏮򼳄񲫃񖮤񁍽򇒂񌢼򹶾񱻜򉻗񄷷򯓾񓉾򶌞񶭒򶭟򓚰񤋫񳸘񆅪񞺊򵩹򦥘񑯗򕹵򞤣򛉝򓈵򬤝򆺾򂾴򆈝񈦡򹶜񗐫񝓑򪼰񕘥򉣏򪪫򬮧򦰮򬼪򣸣񶩃񫡺򼯢򠥲򵈸񝠝򑱿񳧤򈨯񤲠񔊹񾙹񸣻񶦻򎶃򿨫񻉱񸙟񟳘򇩱򼲴񬎱򻕷񁡖񶿊񫯁򿚭򙮇񗺞򃢵򛹰򿢫򙮅񮣿򨒫򻡼򿆋񳞛򬮷񴫍񾗽񮩢񱶅񗪪򾍰񩝵򧾟񵵿򕛙񲩍򗆾򑕀񵽪񳗣򿂚񝼇򴗧򵦎򋪓񝼠񇗴򄲂򭢻򯧌񯜼򰲶򒂋񻴷򉨔񴺏򍪡񄵨񂭢򧍬򑘙񦵮񋌍񳅿񵧈񦑨񴦦򀴌򦻎򚢹򩴡񚃪򛮘򐿇񏍌񦖍񿥟񭉤򄆪򈩖򵙫񳟊񊬫򻆴񣅗򢨢񣺡񪪑򱪴򅭕򠩡񭂴񶰇񃔾򓐵񼜻򃶾򄎩񞵈񅓂񿹹񽡶񴮙񢹒򖗼񰔭򼳬񮨂򶀀򱀌򱧾򯽵򱬿򻜬񘤁񃹍񽿢򽱻񁵵򤜆񯾠򃾸򶗣񾭕򪯣򿇊񴮃񃹝񞂀򛕛򻼩񘨉򾩙򴀅򞍄򀤢񭩃򺖚򥁂򯀆񷵍򳛘񃰆񸴀񷼚񻿰񿫀񿺓򝩊򽴂񓗸򭛘򐌵򢴟򹰆򜚉򦛝򕿾񟱬򰏒򻶖򼗼񹌅򅜴񟕠򂲨񞷢򐀆񼢴򀾢򝤹򛳃򤐊򻾡򠷙񒦶򈆵񏿶򳥤򝷊򽲕񱟴򞽼򰷼񳤶񝧻񝱅򸩬񪇪񶭓񸺜񟕲񞏱򞛧򾫯񿫢򡻧񁃻񟹠񹽲򜑿񇼹򯻃񟾡򸩶񏤝򧑄򞒠򷸅񳅢򠃼򐾡򕟦򜾇򵬋򾦃򎿶񻛪񒮙񽯖򀶎񞢰򺛒򮸓򹟙񷯁򶨻񷎁򚼘򴺳򮛳򫾳򲨬򯹻񴮜񿇹񰸽񻼄򳸕򲜘񌯺񔕵򤾿򮨎򚗪򩗕򚃋򇐋򦠳򾿢񬟰򇣟򰱖񕄔򆬠񶝠򱍥򸩼򴮗򖒐򀊀񁝤񤘶񪀵򐋌򝄎񊓌򨹨򰊄򎱖񌡑񘧖򬯅򝓘񄪊񳱑򀁝򅉸򏗪񊁃񎢧򏉖򷭛񵿻񑨺񅸤񊩲򄵻򦋂򬛠򾊩򝋏񲤭񔂵񰉶񢑾񕃂񚆃񭦤򁚵񆤤򧠱򭱾򴂒񚰩񧲻򫩛򁀩񠠕񨐎񧍳񽛥򕴷񟃋񪰭򞓟򤐧񥦀򘺹񪚽򷢁򅾼򋘝򍬔񃣸񒯡򐉳򱙼񔦫񰉂񗍧񋔓񀚒񁰊񅘋񨒊򊀳򜱊򈠍򅋕񳢳򝙡񀀑񧥨򏩈򕜡񧉇򲇆򌥚񚫔񝦽򘑇񌗌񒤢򆵣񉧭򇳢򾑀򰦫򨚿񩭄򴥒򰔠񛂏򅚪񚘖򮆹񂜲񀞢򠣮򬕡򔊢񢓟򣇤񧖊񨑱񡈰񡑄򰔩򲷣򣭧"
U"񆓎򬈰򔆿򔛵񉏳򊇣񆧘򄥂񕪅񖩲򔧸򃮙򫪧񈬳򧩆񨐧񺢪򡱎񨹧񊮒񜄾򡊄񁎒񊪧򤫠񃀕򦌗򑧁򂭑򒅎񒻷񘟦񻩟񧝾򫗈򠚐򐸗򢷊񿋺񜉜򞀃򄜓򎂼񙅶򾨯򛼹򪫚򶖦񲰒񺸷񆁎񢅫񊉭񈱌򥦜񴡶񓖋򡔧񼙚񂈠񖖹򧅆񞫵񬎊񈤜񒃥񏭼񥑹򘢅񅚬򪹠񽛵򮫟򨚃񵲩񲨓񃳷򋙳򑩄񽾉򩳻񤅅򎡘񟉬񲲔򁏰񗀰񊀀򘓑񂢘񪻜򂫱񘄚񨰈򍐫򇠴񺰊񋢀򜠋򏙟񧶕񞹶񌔯򿰷򚼩򇮂񴋔򢬯򈛁򌮃񖚢򄖲򢎻񶬂񅙥񖒫񑣮񭶈񤵖򉩬򁆮򊂤򡂎򮅥񞘸񍦕񌲈򙠾򕷮񸮦񕺈񴡖񤓝񺵂򷉧񥲵򧂨񂨢򘟡򪇓񚘩񾉗񠳺񳱙񌄧򪨼򜘑񌌙򲤖񛞐񐒉񖕪񕀤񼉴񔄇򝠕񺴮񗆪񪪤񐲦񨥎񓂑򡄙񪳄򔰞񱫂򂑳񨕹񉉣񝅴򿨫򇂮񓥈򊀅񳎘񨬍񵏕񵨎򔛱򲃳񡚈񼪨򕎤񛦋򔊼򏂜񆈈񥕙񘮆񛈥񃐲񄈥񞢏򌚐񒬮񢳫񆵆򒤇򽦪񷏓񠼼򂶜򦜋񆪵񟐳򄱞񄠹񖰫񹈙񴍥񾵤򬬅򳅕񺅄񸀰񘃤񚆈񦢎񾎛򋊟򁚏񈕠򒁔򍜙񠂅񫚘򳢴򱐮񍤒򀺨񹖁򞵀򌣓򍉠򪶐򍭎񆱴򏩛񥴨򲿇򭆋񯏪񄮣񰰭񿛢񽢢򩒣򄙗񞶬򢚯񤺋񞌅򂐍򤉍񢲒񅨮񀙵򙗌񕜚򃛙񮎨򫴭񍦋񃏤񙴪򱞝񬦟򵋔񯌝񓞖񘜆򔏘򍬥񁠏񄤋񨓨򨀦򴳛򄥥򬆢񱕃򱖫򃋕񱔍򧂴񊮳񀒪򸍎񵥍򒁌򦟘񮆢񘖧񽬥񏍄񔞚򄭈򭃚򎨶񮣩񹉋񬝣񨊭񨺀񋞦򿞧򆢕򅿖񣨀񅫭񡽚򱤑򻫩򲢙񣕫񴜷򪘍򘶬񪨯񞑋򠕉񺬋񁩀񥆆񜴆򜉦򹂮񟨵񽔌񌊻񃂩򌥑򐨲񷥌񹘶򻍆񐥍򯚦򣯅񙆓񟨒񫠚񞪵񈅧򇪕򶟽񊆌򠏱򏒔񕬓򍬨򝀴񔁌񲄎񖪊򡦵򘦄򘽏񡕥񄙑򳋉򇨤񰦘򪐠򢁮򳊴񎭉񏏛򎜷񆬣񱯂񺭃򮈛񀄲񄱰񑘤񩽂򥤮򼒕򤨟񬡅񒊼񢁬񓤸񲞼񕤺񐮢򞂊򸢂񔀈񩓩򡂲񉕶򙙦񋗂񔢽񠕩񦦨񛻟񿻴񟔛򒶮񺧐򓱢񚦵򼖐򃻙񭀃񫍹񅴒񕓶򜁉򬙲򮔹򍌨򳧤񡠸򣢸򋪁򡎑񀺴򑈕񑒌򐔋񦝩񬮑񱐹񎍀򧏱򹹂񢙰񕌅񔣫񜒫򈧊񜴫򑢒񛑑񅓕򏒪񝘼򥈘򻬰򭅴񬪳򵤍񤬃򋀾򑓼򴔲񅜬񙃌񡩚񦀉򍨘񧢎񡰴򈸐񀒋򂂤򧅤򞣄򒇕򏂶򝠚񵏊򒑎򧤖򹡁򂎫򿇧񫽷񎹱򴆆񙳎򪾪񈹶򕢑򽈕򗘐"
U"򵏥񓋝񎀳񐵞񀠄񾘊񸺺񋔴񓃨񀈹񮮞񣀄񓝳򫗴񽐯򲆮񪍠񐔹򜫙򭨁򬥆򙥒򢏈񼆸򘛱񜥴򀪗򮥺񙣈򁍍񥝤񑽤񯶘񡫍򔖨񑖜񣘇򆩓񢦐񛲴򢒄򸋞񒆏񪡭񮥹򑲳򀁙򏏖򳥌򄢀򬡍񫎘񀀀", 7616);
        l0.read(b);
        l1.read(b);
        l2.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[48];
        l0.apply(x,z0,true);
        float z1[48];
        l1.apply(z0,z1,true);
        l2.apply(z1,y,false);
    }
};
const sprintNetModel sprintNet;
}
namespace tl {
struct Contest {
static Duo plain(const Field &s){
Duo d;
for(int i=0;i<2;i++){
if(s.ready(i))d.u[i].k=V{W-s.b.p.x,C-s.b.p.y}.unit(800);
else d.u[i].a=arrive(s.p[i],{s.b.p.x+1300,C});
}
return d;
}
static Duo option(const Field&s,int index){
if(!index)return plain(s);
int foot=s.ready(0)?0:1,other=foot^1;
V ball=s.b.p;
int way=ball.y<C?1:-1;
Duo d;
auto &p=s.p[other];
V kick;
if(index==1)kick={};
else if(index==2)kick=(drift(p,1)-ball).unit(800);
else if(index==3)kick=V{0,800*way};
else if(index==4)kick=V{800,0};
else{
int id=index-5;
kick=tab.dirs[(id%24)*2].unit(id>=24?465:800);
kick.y*=way;
}
d.u[foot].k=kick;
V target=project(ball+kick);
d.u[other].a=accel(target-drift(p,2));
if(s.ready(other))d.u[other].k=kick;
return d;
}
static Duo counter(const Field &s,int k){
Duo q;
int lead=s.p[2].p.x<=s.p[3].p.x?2:3;
if(!s.ready(lead))lead^=1;
if(k==0){
auto a=plain(s.mirror());
for(auto &d:a.u){d.k.x*=-1;d.a.x*=-1;}
return a;
}
int way=s.b.p.y<C?1:-1;
int j=lead-2;
V kick;
if(k<10){
kick=tab.dirs[(48+3*(k-5))%48].unit(800);
kick.y*=way;
q.u[j^1].a=V{16,37*way};
q.u[j].k=kick;
}else if(k==10||k==11){
kick=V{-122,-way*790};
q.u[j].k=kick;if(k==11)q.u[j^1].k=kick;
}else if(k==12){
q.u[j].k={-800,0};
}else if(k==13){
q.u[j^1].a=V{0,40*way};
q.u[j].k=(s.p[lead^1].p-s.b.p+V{0,370*way}).cap(800);
}else if(k==14){
q.u[j].k=V{0,-way*800};
}else if(k==15){
q.u[j].k=V{-390,way*696};
}else if(k==16){
q.u[j].k=V{-760,way*245};
}
return q;
}
static double assess(Field s,const Duo &d,const Duo &q,int depth){
Cmd c[4]={d.u[0],d.u[1],q.u[0],q.u[1]};
int goal=step(s,c);if(goal)return goal*1800.;
int closest[2]={99,99};double pad[2]={0,0};
V initial=s.b.p,area=initial;
int age=0;
for(;age<=depth;age++){
for(int i=0;i<4;++i){
auto &p=s.p[i];int j=i/2;
if(closest[j]<age)continue;
int margin=500+tab.radius[age]-dist(p.p,s.b.p);
bool foot=!p.cd;
if(margin>=0&&foot){
closest[j]=age;pad[j]=max(pad[j],.475*min(240,margin));
}else if(age>0&&margin>=50)pad[j]=max(pad[j],32.);
}
if(min(closest[0],closest[1])+3<=age)break;
if(age==depth)break;
s.b.p=s.b.p+s.b.v;goal=finish(s.b);
if(goal){
if(closest[0]>age&&closest[1]>age)return goal*1540.;
break;
}
if(min(closest[0],closest[1])>age)area=s.b.p;
for(auto &p:s.p)travel(p,{});
}
int l=closest[0],r=closest[1];
double bonus=.013*(area.x-6000)+.007*(initial.x-6000);
if(l==r)return bonus+pad[0]-pad[1];
int t=min(l,r);
double w=t==0?860:t==1?661:t<4?487:t<8?359:255;
return (l<r?1.:-1.)*(w+min(3,abs(r-l))*52)+.6*(pad[0]-pad[1])+bonus;
}
static int choose(const Field &s,int style,int depth,int risk){
Duo enemy[18];
for(int k=0;k<18;k++)enemy[k]=counter(s,k);
int best=0;double high=-1e9;
for(int i=0;i<53;i++){
if(i&&Deadline::late(2870))break;
auto d=option(s,i);
double score=0,worst=1e6,total=0;
for(int k=0;k<18;k++){
double value=assess(s,d,enemy[k],depth);
double weight=k==0?7:k<10?1:k<12?4:2;
if(style==2)weight=k==0?2:k<6?4:k<10?1:k==14?2:1;
if(style==3)weight=k==0||k==10||k==11?7:1;
if(style==4)weight=1;
if(style==5)weight=k==0?4:k<=5?3:k==11?6:k<10?1:1.5;
if(style==6)weight=k==0?2:k<6?3:k<=11?1:k>=15?3:2;
worst=min(worst,value);score+=weight*value;total+=weight;
}
score=score/total+.01*risk*worst;
if(!i)score+=26;
if(score>high){high=score;best=i;}
}
return best;
}
};
}
namespace tl {
struct decisionNetModel {
    Linear<88,32> l0;
    Linear<32,32> l1;
    Linear<32,8> l2;
    decisionNetModel(){
        Unpack b(
U"񔩤򌘹򇌤򣧚񹳮񜺆񐜼񈐡񔈒򂄑񡂨򒥔񨒩񔩔򚤲񡁷򎡒򈖭񕊔򊔱񥒸򚥜򊒱񵩘򒥔񩒩򚩬򫖵񵪚򚵕񩒹񖩤򪖵򅨜񲤱񭢩񒭔򉒱񔩚򊤳񩊩񒥌򉒭񤩖򒔳񥊘򔩜񪒩񔩔򊄏񥊙񒥌񩒩񄩒򊄱񡂘򒡔񉒡񄉒򂔰񡂈񐡃򧐬򳧜񹳭񘱥񌘩򅴞񗴉򥴙򦫇򼩾񵖩򦿬񿲣򲽭񪜱򮯺񗋑򏾦񻏕򳽩򃟤򟃂񗷯򉗽񭒟򰯲񟨹򪫶򿏸񯳎򾉌򋴶򍀄򺾰񿿝򭛶򕺧񍉽񾵰򇶬򃳽񯴣񻽛񫱣񣦋򱧉񕕽򬒔򽼊񤻃񧽣򺯽򫟥񃿙񎧧򿵬򫿑񫗣򱺁򿸪񖲬򐸑񇀘򔜇򺄽򽧕򻕛򺻍򽚙񯠊񽯖򠩡򳻁򚄍򈯆񯓓򻒴򑵩񒶗򘑷񒛢򞝵񃘕򾔜񃫵򊦋񠽺񹖘򽊩򖆐񠰃񮽴򰟃򴍛񰩣񷈖񴥚򱂇򮅕򁊆񫞴񉥩򰝋򹽵񁮹򥽌򿠆񞂅򒮄񌇏򬏩򘚙򹽚򽹔򑽟񾭒񳙒򧍍񅥙񢡫񇈔񌘊񈌔񚁤򩃼򤡪򌑀񳤩񊆄񸈝򧽺򲶾򃣵򸋘򛗨򓀪򙞜񉒇򈄈򈱸򃤙񅇷򲣁򲈮򅢑򬿸񟳿򒾳񮿧򄐧񔝟򢟝򴊗򒾿񨝝򹈹򛸇򸗜򂖆񣶩򧪊񿗅񑞰򽷦򪧧񾟪񏶑񾿀򫾭񬚃򌟺񺇥򹶴򷍹񙾥򥶱򮱡򪺬񜳀򯞙򵺭򅜆򲫩񗨌򄙱򉻓񚻁񭑘򶥎򻦴񎃪򌻷񻾠򤋗񺳴񿮎򄇜񝛳򄻘񡤃򙱦򪇪򸦏񭹪񉳄򛐄򭜓򔰂򚟨񤼢񫜀򦶲񻋔񢞙񬳹򃟔򘇊򿏗򸖖񿜐򂬘򨶎񈁠񀄌񘐊򦆱񒂨񰉆񎋘򈧙񗂚񘅕򃋡򏮹񰣊򄂞򌪃񮨎񨳫򒢭񳡆򌨨򊌣򗘏񐘂򩠵񳸟񻖹񛲖񦆱򎣛򒖳񌆁񔬪򪠸򰁮򳄮򆬘򽇘񭈌񁅅򁇭򸩿񠻝򼘠񝦾񍚪񻛅򴘎񥃭񖃇򞈖򢹨򉙽񝝘񗰙񧞃򆗂򐑃򒫶򄨼񦃦򀋮񭙖񌊜򄥑򒥽򴶑򳪰񊓅򡑱񓲂񥓥򉸶򅯦񋭓򋰣򄷥񋩟򴒋񔑵񎖩񠱇񅧔򥶏򞏜񍣼򁂾򌩬񶣬򯂽񲈈񽊐񅜂򱌒񪜕򀥎򃕺򂕗񑍞򪲝񃊓񦬉񒢫򩦢򝍲񭦑򈱈񳎵񻱸񔱦񮎐񵨦򐛂򪡜񷙯򙒲򄳳򆜂򫐍񠬉񋂌򑀍񘅎񀃃񖌳񸡩񁤮񦌞񱈾񲙲򐘭򠅞򣐱񌖏񐂳򲙥򑄬񀚜񂵼񬩠񰂊񓇢񎟿񩝕񒁾򃯶񲈋񭾷򁆲򑙖񹃇񼎚񸔽񆮧񌄅򮒑񭱍񨯋񹣓򉧉򋒕񴪝񽅼񘽳򲆚񣓒񐙓񅈳򁈌񷋢񚑠񧩗񆑼񔲠򘒍񳝸񑳵򝨫򧉣񑅸򤝹򥭼񗘘񳰹򑉃򑘧򶾲񔀃񼠧򪒦򍳀򗍎񔩻񙕩򌓖񏥃񽋩"
U"򤭅򍔁򬯷򷓜򔈬񇻑򕱰򦦺񔆈񷊥򒡐񞵙򅲷򮪅񟃃򥧰򃢻񷬥򪧂񬝊򗨟򝛯񚣙񾳴񍩩񫹻򾯢򜷁񊂺񻛒򌥎򶋨񽪿򎯃򎃼򽏓񝘇򙠱򕴨񙲧񼡟񈝜򺊉򈜋򃲰񺽏򛃠򍬾򻝷򒶡򽫳񛽾񖅄򒐻򦀡񦅔򘙕񂥕򋊪񂒩񅈺򈥅񕶚񶉅񽊪򷓱򀱯񪯳򀚓򿅱򏸞񏚨򅵸򎙁򢍓񬴄򩩇򇗾򞶢񼵸򌸹񴵉򂬳񅛛񡧼񼟝򒫆򿫷񦼙򺀈񏯹򤃇򴎹񛨅򵏢򨮱򽇰򢍷򆷚򻬣򻩿񑻕񎰭򡼫򇹤򲍛򽾚򺶵򸟺򐗤񭓲򽉮񸿠񡵡򿛣򲗛񡻪򽘈򖥭򼒔򙌰񀀌񒄊񁐰򀁨񶓒򛠛񠩆񔮺񮲝򘒚񔺕񳁋򇒠񰎘򡘐򘗌񙲐񒻮򅖏񠂎񪐞򘐼򁋎񬚠򂄞򏠶񍁬򵲩񅄥򫋷񽑃򐹧񲀌񑕛񖲵񃶹񈍦򓥝򎗃񈻡򙗰񞮍񽀟򰂙񎊭򙢔򉗞򲀏񭘎񓔩񩦧񠞶򌴚򂸶񉤳񑷡򎫮񤬄񠠌򠭬񠤛񀁅򁚈񲀚񋂩񦅨򆥳񈍠񂱬񍏒񈙑񣐤񈰹򙬾񁜃񹑨򗉳򳀴񔙆񌬓񨂴򡲿򄐤򻱂񑢧򃆲񬙜񣣱񀈡񖔵񶎢򤆬򉣔򪁩񣭦򌥪򍖢򃪌򲖖򍧁񑤴񟈪򜃓򲁬񓆧񔤺򹻖򌐢񸕷񷥾񬿉򆕩񥭱򺮺񌕞򫴠񢃨񼙗񵃵򇴴񆞬򴟻񔷍񮭷񯘹񃏋򲐀򱭑򂹧򰞡򸦦񟨜򎘀򌡴򽫛򾓩򩇡񿈶򿡠񽖩򶼍񝽐򳪍򮹲򓷥򖩳򚻵򳇀񷳜򳹂򊥣񕭎񮱿򂵗򛞋񑔋񳢩񋂰񃂤񗙔񁐨񏂔򰕑񳲒򁃬򫳌񅥎񢴾򫗘񔁱񥮇񜄠򷘪򜰲񟀍񔯰򁊕񸈠򜫐񛯗񆝼򨛇򘜇򦇱򴩁񷄿񜛈򙸄򣆬񷘗񖊱񋎥򌥱񁀖򇜒񍝥񎦃񌉓򃆺򫢰򷷮򍑕򡛴񜈰򐽊򦻒񼶢񷋐򰤄򳹈񂷖񀔌򬚫򂞟񙥧񛹴񚨧򆾹񁦙񺬌񚯖񂧑򺝽񌙚򲏛򋚀򷉟򰻳򫢮򰾸񨟗򙗔򝱐򠷪򼘅򗥶򣢤򦼴򪟯򧹃򝻁񱗃񤎺򈮠񾗜񙝢񭽵򜷭񬸼񟑼񮠛򾛟񾤻񹗈򦎄񺺸򬜄񔥭򊐄򝈂򴙍񑹤򖞝򍖭򊁜񼻙򴟖򺵭񵹉򦏽񿲣򫎙񉷳񈘻򦯳򏬨򣼛򿎑򇙫򆛅񓛐򴛝񘺍򃰇񼇧򷨬񾄁񼫪򾐄񘬔򇎄򠃏񂆀񖰩񎑦򀪏񿘷񌋒򤙾򒔄񴑙񄪗񛊖񘺒񸔮񽾧񠼌򌲣񒣛񫦗񳏒򊎢񼞙񽤜򒆍򠇬񉈱񳎮񼥕񕻜򊺃򾤉񎱹񍩴򾀀򼎴򂽒񞽗񵺭񝩿񰺹񬣫򕏌򗽐򵹙񞓬񙡦򿙈񥷠񹛥򬭫񼹩񸐰񝫜򠘻򉡦񦓬򲌺򏀁򌧻򞽐򜩣񌵫򼇝򴰙򭆇񛏧񜗶񛢎"
U"򇵱񢹪񶴨񨅌򕴼򀀝񖭞񃞣򇀢񜙯򬮵򅿍򍑹򢎵񁾙񪽋񞺼񏌆񃓌򂩠񃀈񚳅񹒾򄣜񓡇򐰆񜊢񰗧򭗐򋡟񗗈򢚨񋄔񑂆񌡩򨣡񹠍򖝆򧎸򁓱񆒻򠈮򻹠򸒁񗞬񡋋񺻯񲑊񉌒򑏩񡟙򡪐򆗢񔊞񛲧񫔽񀁉񤪵񟢩񭝉򭸶򖹱񿆹񍋁򝱓򄰴񋝒񝒖򧸷򝑁񡍇򛎀򉟏򔓵񻑐򸲪򥗸򣘕򮙵򕵻񂒍򳺙򷞩򺚁򦎩򅕬񎽜񨒽򣑰񿂂񉔚񲴯񱔤򶝨򜧉񬤲񈑐񌅂񮈤񾈽񮓰򞳭񼥄񪢞򈲰򍰳񘧂񆞚񢃌򗜒񤯈񭶥򊒴򊇇򳞈򭵩񙚚񳣊񸒱򅆤񑘮񤡥򍦸񵝣񖋻񚪥񢬭񔄯򁛉񶀪񔔃򂱙񅦌򅆫񈱨񀖆򠫸񐈓񻘆򒻺򛄶񵒎񘒌񶢨񖐜񂠫񛆆񑔫񡻜񣔪򶄱񫡙񘔵񭖂򳯩񇑵񊍹񨼒񲿚򧻧򲴕񡾩񕥶񻓫򚛭򭀃񲻬򕥙񟡺񍭻򘿺򮶛򮵮򿍮񿛩򺮮򩛟򢲋񫜹򧾩򳏕򿳰򾜉񦝛򠵣򃿗񿷴򅿋񶱓򞾿񏗟򾐃񚧮񪝸񴋺򨣑򫂐񒩛񣅖򌁥򌥎񣅰򡘘񳼈򔕉񈃨񓘱򼽤񎾲񫏳񯴲򬊲񂷔򌬏򲓯򃱩񣅀񁶊񼖈򍝞򹝄򶁎򓬐񢳜򲺭񤯢򒯕񥮰򃘆񳯟񫴉񯹱򻴄񚫥򾯦򜊀񞝡񶰍񽧢񒪝򞢀򾝑򎻻񽻁򠭀򏯪򱿶񣭲򗓇񽻯񟓙򻀍򔨍򟂆񮕻򇟚򼷬񟒯򛭐򱐬򆩹򟮻񑏛򺨁򪻏񷞵򾔊򭷡򶞚򡵣񋮟򊾵򟭵񯫓򏵃򷽹񯷳򛔁񅕙񚂑񫾋򓭄򕳺򳄈򳫈򋻼򿧥򕛝򶾲򽙤񺮃򦹗򒟞񝳮񯮳񃑯򾵷򅵧򙭖򂀃򏕿򧿇򮎒򽨐򉵚񭿩򯽭򋔃򷵭򟝙򓇻񛯳򻧄񾭣񛙑򑿩򧊸򭆂񵖮򬀉񠶺񲀄򁴆򋾌񏐶񉅡򄒾򷿻񾋠򠻋򄎳񟦫񚒃򁽣񭬊򿸻񵦟򱪴񇦵񊪃򔟃񩠒񙪞򗿝񦵨񂟦򿗎򒀈񸇎򿂻򧪾򒓱񟵨򟻗񫡖򍸍򦠋򚃎򬟙񿲭񅺓򾛅򀼫򐷅򌇥񻵩񃹥򆧳񗿖򆠤򗰠񚿔򻎺򁧧򱪦񝻖񙽥򋿒񊶾򕟌򷺇񏶝񅏐񉒔򩦧򣞣򂯬򪞕񶃡񂏄򈰯񙿪򼉧񲡽򵻫񼻒򀔬񯯘񇒌򘄋񬳙򶸄򉯄񝧊򶭠񺺉򣼆򿸬򌱆񞓏򫫟񩘫򔵃򱫱򤜓򰹿񎁿򻜨񎉥񶡔򷥆񇲏򁔼򍷈򳀋򭟶򭘒򅍺񲇬򌼺񜡠򡲘񠯈򻴝򝈭򪪏񚩔񪋢򆁯򰨘񁇲򬾡򦄇򝩕򍥟񤃟񱊿򵁷򐢖򀭄򲌣񐷥򍅪򍼁򕷘񼙠񊕤򘨁򯩡񹊢񤴒񰝭򳞬񝂍򍪴񙓔񢔂񅅖񬳊򸂒񙣳񁂇񕝕񓌘򪭥񋷄񌽛񴾴򽰀򡙞"
U"򃾆񳘢򗇱񼧸񨷩񇓉񒰠񵐅񫯑򨨐񱕽򌯇񫝚򍲡򰑽򲼼񧕕񹲴򆖅񣨀񒹥򼪽񁾋񯜃񖫧񰎱򻾣򘽈򜧴򮟠򤽭򖻱򇲗򡜡񏧬򖨁񨪴񼺺񨲘򐞟񅹵񋐂񂙽񆳁򬁝񽋬򺱳򎵧񱏻񄈛񊙜񹢟򡲆񌟋񇓒򥾦򪘲򅯨񦩬򞛦񰏉򅲁񁛖򑩹򟷑񏩰򒫰񟀜򻐂񩭷񏽧򢛁񏁫񜟰񾥍񠏃񎎡򗐕򤓾񼅏򘅱򥖗񽅖򋑥񎁴򤖙񹻯񱯸񱨷򰍏񰑩򡞼򘽕򣕲񘲎򳎠񴆝񵹜򣔤񌡉򮦿򡒳򅯣򞍻򰸗򂵴򣃱򮥨񼜸񡠿򽁫򑥋򝁲򁓰񭶞򇪇񨱍򋦶򃭮񊑧񐠶򉏧񦽚򕬴񚫊񦄺򣾛񐫶򢬼򰡎񮋒򄉥񉪼񪜐򘊖򇥉򑮩򅫹񭾋񙩞򖾛򚿥򍞃񺹤񠽹򮕏򘚩񂶷򽓲򋡍񲱍򟀆򩥼򣅘񵻚񼄚񀕂򓑞񯖗񢪓񑋆񑎮񕋞񑛂񂠁򝶢񹀉񩡗񉹠񫨪򜔻򅄺񂣊򂵭򆙖򫢕񯩛򶳡񕠙񾦞򣂱񎿳񰿝򏊰򖒄򭑸򿍫񘶱񅽵񲦂񿾞񜚾򖹇򣓅򷆇򌕞񶽳񢷲򡒶񆁆񗂌񓪣񀁉򲱋񴝜򲖒񅵠򁱊򤺅񹑾򟡰򺏋񑵛񣘲񷼝򹔄򨹉񁚩򪆡򘜎򲍝񋎄񌢛񖉟񪄊񽤭񆒡򻃕񴏪򞑬򈠻񊶗񀈌򓃮򘷲򽷔񲊖񂯢񩑤򜋒򆐾򢒟򱉿򵬥򩫠񐦵񘸫򣘍񊱱򱕽񮣶򸥎򠩀򛦁񣛞񺤮򯙠񲭊򹓅򘵗򐅚񻨺򅫜򏏗񲌶񩕸򨄒񌱾򋂀񻊹򬆹򲴠񞘻񧶈񷵮򧲇񃪤򲿀񧓂񩥨񅯤񻊬򼎐򌑔񩝋򆻙򠛇񭻺񬟜򳗶񹯯򹷒򜹽񬁮򻜅򴋫򺛩򸽥򲺍񢟙񏥽򛻿򰌨򽄹񞡀򯏛򓏶񿶄񶫺񕬹񁽎򣪳򸗾񾾅򗚉򶐌򛽑񏘜񥈣񃎵򝯋򹔉򠠉򝟯򮜹񼄾񷤇񯢖򍒑񕲝񔥣򫄷򋘑񋲼񌪘򀰿񽁙񜹶򮒨򰰢񾁦񤱎񜰥򐜿򫲺񎌶񖀮񕙢򅂪񗔜򍈺񲀹򈆲򸵷򱶨񊺇񖬎򀇴񛒷򧫍񔰖񬈄򋆔񚂘񴘫񕴟񺰋򉲻򗓧񾁌񊊱񊦤񌶳񘀽򉛌򊍌򅶤򨔭񐖜񀃨򖨽򡘰񆰈񷩹񝸭񽚖򉨼񩵔򔡶񰽐񚑞񏗡򝓃񆹚񲃠񊹴򕈴򧋝񽙧񔻔򊌱򘑕򃂯񷅑񐑟񅬄򓆙򂲝򩴠򄔬񥳯򼾎񀀀", 4672);
        l0.read(b);
        l1.read(b);
        l2.read(b);
    }
    void run(const float*x,float*y)const{
        float z0[32];
        l0.apply(x,z0,true);
        float z1[32];
        l1.apply(z0,z1,true);
        l2.apply(z1,y,false);
    }
};
const decisionNetModel decisionNet;
}
namespace tl {
struct Opening {
int pick=0;
void tick(const Field&s,int age,int,int,const Options&){
if(!age&&s.p[0].p.x==5500){
int wing=s.p[1].p.y<C?-1:1;
pick=(s.p[2].p.y-C)*wing>140?7:6;
}
}
};
struct Tandem {
static constexpr int span=18;
struct Line {
Duo a[span];
int n=0;
} kept;
int until=-1;
Field expect;
bool follows(const Field&s)const{
if(s.b.p!=expect.b.p||s.b.v!=expect.b.v)return false;
for(int k=0;k<2;k++)if(s.p[k].p!=expect.p[k].p||s.p[k].v!=expect.p[k].v)return false;
return true;
}
bool use(const Field&s,int tick,Duo &d){
d=kept.a[kept.n-(until-tick)];
Cmd c[4]={d.u[0],d.u[1]};
expect=s;step(expect,c);return true;
}
bool plan(const Field&s,int tick,int mode,Duo&d){
if(!mode||s.ready(2)||s.ready(3))return false;
if(until>tick&&follows(s))return use(s,tick,d);
until=-1;
if(s.b.v.x>=-90||s.b.p.x<540)return false;
Path z;z.trace(s.b,span);
if(z.goal!=-1||z.n<2)return false;
if(race(s.p[2],z,span).t<z.n||race(s.p[3],z,span).t<z.n)return false;
int n=z.n-1;
bool meet=false;
for(int j=1;j<=n;j++)if(dist(drift(s.p[0],j),drift(s.p[1],j))<620+2*tab.radius[j])meet=true;
if(!meet&&mode<3)return false;
Chase go[2]={race(s.p[0],z,span,true),race(s.p[1],z,span,true)};
if(min(go[0].t,go[1].t)<n&&mode==1)return false;
V dst=z.b[n].p;
int best=-BIG;
V direct[2]={accel(dst-drift(s.p[0],n)),accel(dst-drift(s.p[1],n))};
struct Guess {V a[2];int hold;};
Guess seed{};
int trials=0;
auto trial=[&](Guess g){
++trials;
Field h=s;Line line;
bool hit=false;int value=-BIG;
for(int j=0;j<=n;j++){
Cmd c[4]{};
for(int k=0;k<2;k++){
V a=g.a[k];
int t=max(n-j,1);
if(hit||j>=g.hold)a=accel(dst-drift(h.p[k],t));
line.a[j].u[k].a=c[k].a=a;
}
int goal=step(h,c);if(goal)break;
int dist0=dist(h.p[0].p,h.b.p),dist1=dist(h.p[1].p,h.b.p);
int range=min(dist0,dist1);
bool saved=h.ready(0)||h.ready(1);
bool rival=h.ready(2)||h.ready(3);
if(saved&&!rival){
int room=min(dist(h.p[2].p,h.b.p),dist(h.p[3].p,h.b.p));
value=8200+min(4000,room)/9-j*65+clip(h.b.p.x,0,3500)/8;
line.n=j+1;break;
}
if(rival)break;
if(j==n){
if(!mouth(h.b.p.y)||h.b.v.x>=0){value=3000;line.n=j+1;}
break;
}
int near=n-j-1;
int gap=min(dist(drift(h.p[0],near),dst),dist(drift(h.p[1],near),dst));
value=max(value,(-range-1000));
if(j+1==n)value=-gap;
if(dist(h.p[0].p,h.p[1].p)<605)hit=true;
}
if(value>best){best=value;seed=g;if(value>0)kept=line;}
};
for(int i=0;i<2;i++){
Guess v{{direct[0],direct[1]},n};
if(go[i].t<=n)v.a[i]=go[i].a;
v.a[i^1]=accel(drift(s.p[i],3)-drift(s.p[i^1],3));
trial(v);
}
if(best<8000&&meet){
int group=mode==1?12:16;
for(int i=0;i<group&&best<8000;i++){
if(Deadline::late(2090))break;
for(int j=0;j<group;j++){
trial({{tab.dirs[i*(48/group)],tab.dirs[j*(48/group)]},n});
if(best>=8000)break;
}
}
for(int radius:{15,6,3}){
if(best>=8000||Deadline::late(2250))break;
auto now=seed;
for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++){
Guess v=now;
for(int k=0;k<2;k++){
V r=now.a[k];
v.a[k]=accel(r+V{r.y,-r.x}.scale((k?j:i)*radius,40));
}
trial(v);
}
}
}
if(best<=0)return false;
until=tick+kept.n;
return use(s,tick,d);
}
};
struct Backrun {
int wing=0;
struct Shape {int fx,fy,ux,uy,kx,ky,vx,vy,ax,ay,rx,ry,at,delay;};
static V arriveAt(const Body&p,V x,V v,int n){
if(n<=1)return (x-p.p-p.v).cap(40);
double a=0,b=0,c=0;
for(int i=1;i<=n;i++){
double g=tab.inertia[i],h=1.-g*.1;
a+=g*g;b+=g*h;c+=h*h;
}
double r=tab.inertia[n],q=1.-.1*r;
double inv=1./(a*c-b*b);
V gap=x-drift(p,n),change=v-p.v.scale(q);
return (gap.scale((r*c-q*b)*inv)+change.scale((q*a-r*b)*inv)).cap(40);
}
static Duo align(const Field&s,int age,int sy,const Shape &p){
Duo d;
int n=p.at-age;
bool strike=s.ready(2)||s.ready(3);
auto a=[&](int i,int x,int y,int u,int v,int dx,int dy){
if(strike||n< -p.delay)return V{dx,dy*sy}.cap(40);
if(n<=0)return V{u/9,sy*v/9}.cap(40);
return arriveAt(s.p[i],{x,C+y*sy},{u,v*sy},n);
};
d.u[0].a=a(0,p.fx,p.fy,p.ux,p.uy,p.ax,p.ay);
d.u[1].a=a(1,p.kx,p.ky,p.vx,p.vy,p.rx,p.ry);
return d;
}
};
struct EndLine {
static Duo response(const Field&s,int k){
if(k==0)return Contest::counter(s,0);
if(k>=9)return Contest::counter(s,k==9?12:k==10?13:k==11?14:k==12?5:k==13?15:k==14?17:3);
int sy=s.b.p.y<C?1:-1;
int j=s.p[2].p.y*sy>s.p[3].p.y*sy?0:1;
if(k&1)j^=1;
if(!s.ready(j+2))j^=1;
V v;
if(k<=2)v=(V{0,C}-s.b.p).unit(800);
else if(k<=5)v=V{-68,798*sy};
else if(k==6)v=V{-324,731*sy};
else v=(V{0,C-990*sy}-s.b.p).unit(800);
Duo a{};
a.u[j].k=v;
if(k==5||k==8)a.u[1-j].k=v;
a.u[1-j].a=accel(s.b.p+V{300,1150*sy}-drift(s.p[3-j],4));
return a;
}
static double outcome(Field f,const Duo&d,const Duo&q,int depth){
Cmd c[4]={d.u[0],d.u[1],q.u[0],q.u[1]};
int goal=step(f,c);if(goal)return goal*4100.;
int turn[2]={25,25},gap[2]={-900,-900};
int space=0,center=0;
for(int h=0;h<depth;h++){
for(int i=0;i<4;i++){
int who=i/2;
if(h>turn[who])continue;
auto &p=f.p[i];int pad=dist(p.p,f.b.p);
int margin=(p.cd?(h?447:0):500)+tab.radius[h]-pad;
if(margin>=0&&(!p.cd||h>0)){
turn[who]=h;gap[who]=max(gap[who],min(margin,390)-(p.cd?120:0));
}
}
if(min(turn[0],turn[1])>=h){space=f.b.p.x;center=abs(f.b.p.y-C);}
if(min(turn[0],turn[1])+3<=h)break;
f.b.p=f.b.p+f.b.v;goal=finish(f.b);
if(goal){
if(min(turn[0],turn[1])>h)return goal*3600.;
break;
}
for(auto &p:f.p)travel(p,{});
}
double local=.043*min(space,7400)+.018*center;
if(turn[0]==turn[1])return local+(turn[0]==25?0:.27*(gap[0]-gap[1]));
int dtime=abs(turn[0]-turn[1]);double lead=480+min(dtime,4)*89;
if(min(turn[0],turn[1])==0)lead+=435;
if(turn[0]<turn[1])return local+lead+gap[0]*.33;
return local-lead-.25*gap[1]-clip(2800-space,0,2550)*.14;
}
static Duo decide(const Field&s,int mode,int risk){
Duo replies[16];
for(int k=0;k<16;k++)replies[k]=response(s,k);
Duo ans=Contest::plain(s);
double best=-1e9;
for(int i=0;i<53;i++){
if(i&&Deadline::late(2600))break;
auto d=Contest::option(s,i);
double sum=0,total=0,low=1.e9;
for(int k=0;k<16;++k){
double v=outcome(s,d,replies[k],10);
double w=k==0?18:k<5?6:k==5?10:k<9?4:1;
if(mode==2)w=k==0?42:k<=4?7:k==5?14:1;
if(mode==3)w=k==0?8:k<5?11:k==5?5:1.;
if(mode==4)w=k<=5?4:2.;
if(mode>=5)w=k==0?20:k<3?11:k==5?9:k>=9?5:1;
if(v< -2600)v*=1.5;
sum+=v*w;total+=w;low=min(low,v);
}
double value=sum/total+low*risk*.01+(i?0:52);
if(value>best){best=value;ans=d;}
}
return ans;
}
};
struct Sweep {
int epoch=-1,planned=0,direction=1,runner=0,estimate=0,seen=0,rate=0,lastx=0,oldv=0;
bool act(const Field&s,int age,int tick,int left,int diff,const Options&o,Duo&d){
auto b=s.b.p;int z=min(b.y,H-b.y);
if(age==1){
epoch=-1;
if(left<o.sweepRemain||b.x<6090||b.x>6450||s.b.v.x<110||s.b.v.x>385||
abs(s.b.v.y)<175||abs(s.b.v.y)>401||s.p[2].v.x<=0)return false;
direction=s.b.v.y<0?1:-1;
if(direction*s.p[3].v.y> -8)return false;
if(-direction*s.p[2].v.y<o.wideCue)return false;
if(o.postCue&&s.p[2].v.x<o.postCue)return false;
z=direction>0?b.y:H-b.y;
int h=0,vy=abs(s.b.v.y),vx=s.b.v.x;
estimate=b.x;
for(int u=z;u>151&&h<27;h++){
u-=vy;estimate+=vx;vy=vy*97/100;vx=vx*97/100;
}
if(h>24||h<9)return false;
planned=o.sweepAt+(h-17)*o.sweepLate/100;
planned=clip(planned,24,63);
epoch=tick-1;runner=0;rate=-o.sweepSpeed;seen=0;
estimate+=o.sweepOffset+rate*max(0,planned-h-1);
}
if(epoch!=tick-age||age<o.sweepBegin||age>planned)return false;
if(z>1000&&age>=24||direction*s.b.v.y>370||b.x<1350||
age>2&&(s.b.v.size()>sq(494)||b.x>11250)){epoch=-1;return false;}
int gap=max(dist(s.p[2].p,b),dist(s.p[3].p,b));
if(z<=380&&gap<770){
int c=(s.p[2].p.x+s.p[3].p.x+2*b.x)/4;
int pace=(s.p[2].v.x+s.p[3].v.x)/2;
if(seen)pace=(pace*2+clip(c-lastx,-270,180))/3;
if(!seen)oldv=pace;
if(o.sweepActive&&seen>=o.sweepCheck&&rate>-42&&(abs(oldv)<25||abs(pace)<15)){
epoch=-1;return false;
}
rate=(rate*o.sweepMemory+clip(pace,-205,110)*2)/(o.sweepMemory+2);
estimate=c+rate*max(0,planned-age)+o.sweepLean;
++seen;lastx=c;
}else if(age>=24||seen>2){epoch=-1;return false;}
int n=planned-age;
auto&p=s.p[runner];
int y=direction>0?p.p.y:H-p.p.y,v=direction*p.v.y;
int step=clip(n,1,34);
V dest={clip(estimate+o.sweepX,550,W-600),0};
int ax;
if(n>8){
int diff=dest.x-p.p.x;
int before=clip(n-9,1,28);
int drift0=ir(p.v.x*tab.inertia[step]);
double weight=tab.thrust[step]-tab.thrust[step-before];
ax=ir((diff-drift0)/max(1.,weight));
ax=clip(ax,-o.sweepWide,o.sweepWide);
}else{
ax=ir((dest.x-drift(p,step).x)/tab.thrust[step]);
ax=clip(ax,-o.sweepNear,o.sweepNear);
}
int thrust=int(sqrt(1680.-ax*ax)),ay=-thrust;
if(n>1){
int h=n-1,j=clip(h,1,35);
double sum=y+v*tab.inertia[j]-o.sweepPull*tab.thrust[j];
int u=ir(-o.sweepPull+(o.sweepHeight-sum)/tab.inertia[j]);
ay=clip(u,-thrust,thrust);
}
d.u[runner].a={ax,direction*ay};
return true;
}
};
static void resetAttack(Options&o,Pacing&pace,int mode){
if(mode<=0)return;
o.coachPolicy=0;
bool press=mode<=3;
o.range=press?0:4;o.hold=press?0:10;
pace.armed=!press;
if(mode==1){
o.escort=3;o.loose=1;o.channel=0;o.quality=1.28;o.finish=1.67;
o.side=1.29;o.staging=.90;o.guard=1.31;o.volatileRisk=1.17;
}
if(mode==2){
o.escort=6;o.loose=1;o.channel=0;o.guard=1.24;o.finish=1.82;
o.tempo=1.18;o.feed=210;o.depth=.96;o.quality=.81;
}
if(mode==3){
o.escort=7;o.loose=1;o.channel=0;o.approach=0;o.attack=2;
o.guard=1.22;o.staging=1.36;o.side=1.08;o.feed=-238;
o.depth=.62;o.tempo=1.48;o.finish=1.35;o.volatileRisk=1.42;
o.quality=.75;o.clutchPower=265;o.judgeCost=123;
}
if(mode==4){
o.approach=0;o.volley=23;o.zone=7380;o.minimum=46;o.buffer=221;
o.wallSide=1870;o.releaseAt=56;o.circle=3;o.goal=57;
}
if(mode==5){
o.volley=16;o.zone=9020;o.wallSide=2150;o.buffer=210;o.approach=3;
o.workLeft=69;o.drawClock=56;o.stageArea=8910;o.minimum=32;
o.releaseAt=63;o.launch=40;o.circle=5;o.escort=3;
}
if(mode==6){
o.range=0;o.hold=12;o.lane=3910;o.wide=1840;o.protect=185;
o.finalTicks=39;o.approach=0;o.escort=2;o.loose=1;o.channel=0;
}
if(mode==7){
o.volley=49;o.zone=8530;o.wallSide=1700;o.buffer=215;o.minimum=50;
o.approach=1;o.workLeft=254;o.drawClock=252;o.circle=7;
o.escort=5;o.tempo=1.2;o.feed=180;
}
}
// after each joint first action. Make only a small correction to the policy.
static void shade(const Field&s,const Options&o,int left,Duo&d){
if(!o.shadeStyle||left>o.shadeEnd||left<2||Deadline::late(2470))return;
int offset=0;
V ball=s.b.p;
if(!s.ready(2)&&!s.ready(3)){
if(!o.readAhead||s.b.v.len()<o.readMove)return;
Path path;path.trace(s.b,min(18,left));
if(path.goal<0)return;
for(int h=1;h<=min({path.n,left-2,o.readAhead});h++){
V pos=path.b[h].p;
for(int j=0;j<2;j++)if(dist(pos,drift(s.p[j],h))<=500+tab.radius[h])return;
for(int j=2;j<4;j++)if(s.p[j].cd<=h&&dist(pos,drift(s.p[j],h))<=500+tab.radius[h]*o.readDisc/100){
offset=h;ball=pos;
}
if(offset)break;
}
if(!offset)return;
}else if(!o.readBefore)return;
if(ball.x>o.shadeX||ball.x<310)return;
int clock=left-offset;
if(clock>o.shadeAlways&&o.shadeSpare>=0){
int distance=dist(ball,{0,clip(ball.y,3000,5000)});
int t=1;while(t<clock&&tab.advance[t][800]<=distance)t++;
if(clock>t+o.shadeSpare)return;
}
const int N=13;
int last=min(14,left)-offset;
V move[2][N],where[2][N][15];
for(int i=0;i<2;i++)for(int k=0;k<N;k++){
V a=k?tab.dirs[(k-1)*4]:d.u[i].a;
move[i][k]=a;
Body p=s.p[i];
for(int t=1;t<=last+offset;t++){travel(p,t==1?a:V{});where[i][k][t]=p.p;}
}
int sum[N][N]{},hi[N][N]{},count=0;
auto test=[&](V kick,int ticks,int bank){
if(kick.size()>641600||kick.x>=0)return;
Body b=s.b;b.p=ball;b.v=kick;
V path[15];
int end=0;
for(int j=1;j<=ticks;j++){
b.p=b.p+b.v;
if(j==1&&!offset){
for(int k=2;k<4;k++)if(dist(b.p,s.p[k].p+s.p[k].v)<421)return;
}
int result=finish(b);
path[j]=b.p;
if(result==-1){end=j;break;}
if(result||b.v.x>0)return;
}
if(!end)return;
int margin[2][N];
for(int i=0;i<2;i++)for(int k=0;k<N;k++){
int gap=2000;
for(int j=1;j<=end;j++){
int r=j+offset<s.p[i].cd||j==end?449:500;
gap=min(gap,dist(path[j],where[i][k][j+offset])-tab.radius[j+offset-1]-r);
}
margin[i][k]=gap;
}
int weight=bank?o.shadeBank:10;
count+=weight;
for(int i=0;i<N;i++)for(int j=0;j<N;j++){
int gap=min(margin[0][i],margin[1][j]);
int risk=clip(gap+o.shadePad,0,445)+(gap>0?175:0);
sum[i][j]+=risk*weight;
hi[i][j]=max(hi[i][j],risk);
}
};
for(int h=1;h<=last;h++){
if(tab.advance[h][800]<=ball.x)continue;
if(Deadline::late(3480))break;
int x=-tab.inverse(h,ball.x+7);
if(x> -80||x< -800)continue;
for(int j=0;j<8;j++){
int y=tab.inverse(h,3014+j*282-ball.y);
test({x,y},h,0);
if(j==0||j==7||j==4)test({max(x-49,-800),y},h,0);
}
if(o.shadeBank&&h>=4){
int top=int(sqrt(641600-x*x));
for(int side:{-1,1}){
int far=side<0?ball.y:H-ball.y;
if(far+3170>tab.advance[h][top])continue;
for(int j=0;j<11;j++)test({x,side*(top-j*26)},h,1);
}
}
}
if(!count)return;
int best=BIG,one=0,two=0;
for(int i=0;i<N;i++)for(int j=0;j<N;j++){
if(o.shadeStyle==1&&i&&j)continue;
int cost=dist(move[0][0],move[0][i])+dist(move[1][0],move[1][j]);
int value=sum[i][j]*10/count+hi[i][j]*o.shadeHigh+cost*o.shadePrior+(i||j?o.shadeGate:0);
if(value<best){best=value;one=i;two=j;}
}
d.u[0].a=move[0][one];d.u[1].a=move[1][two];
}
struct Team {
int shifted=-1;
void chooseContinuation(){
int age=t-epoch,span=left+age;
if(!opt.pickTempo||!decideTempo||!side||age<=0||age>=19||span<opt.pickMin||span>opt.pickMax||delta>0||delta< -1)return;
if(opt.pickEven==1&&delta||opt.pickEven==2&&!delta)return;
if(s.ready(2)||s.ready(3)||(!s.ready(0)&&!s.ready(1)))return;
float x[88],y[8];
Tempo::encode(s,prev,age,left,delta,s.ready(0)?0:1,x);
decisionNet.run(x,y);
int chosen=0;
float high=y[0]+.001f*opt.pickPad;
for(int k=1;k<8;k++){
if(opt.pickFilter&&(opt.pickFilter&(1<<k)))continue;
if(y[k]>high){chosen=k;high=y[k];}
}
if(opt.pickMode)chosen=opt.pickMode;
if(chosen){
decideTempo=false;
resetAttack(opt,pace,chosen);
}
}
Sweep burst;
int towardsWall=-1;
int cornerThreat=0,cornerTouches=0,cornerCount=0,cornerEnd=0,cornerSpeed=0;
bool cornerCross=false,cornerLine=false;
void watchRail(bool fresh){
if(!opt.readWall)return;
if(fresh){
if(cornerCount>5){
if(cornerCross)cornerThreat=opt.readGames;
else if(cornerLine)cornerThreat=max(0,cornerThreat-1);
++cornerTouches;
}
cornerCount=cornerSpeed=cornerEnd=0;
cornerCross=cornerLine=false;
return;
}
if(side)return;
V u=old.b.p;int y=min(u.y,H-u.y);
int gap=max(dist(old.p[2].p,u),dist(old.p[3].p,u));
if(gap>=783)return;
if(y<=390){
if(u.x<=4530&&u.x>=1170){
++cornerCount;
cornerSpeed=cornerSpeed?(cornerSpeed*3+clip(-old.b.v.x,0,296))/4:clip(-old.b.v.x,0,296);
}
bool released=s.p[2].cd==5||s.p[3].cd==5;
if(released&&u.x>=755&&u.x<=3150&&s.b.v.size()>=sq(420)&&
(s.b.p.x<u.x-240||s.b.v.x< -160||u.x<1500&&abs(s.b.v.y)>500))cornerCross=true;
}
if(u.x<545&&y>800){cornerLine=true;++cornerEnd;}
}
void adjust(int age,Options&q)const{
int k=q.readWall;
if(!k||side||age<9)return;
bool speed=cornerCount>=5&&cornerSpeed<q.readSpeed;
bool defend=cornerThreat>0;
if(k==2)defend|=speed;
if(k==3)defend=speed;
if(k==4)defend|=!cornerTouches;
if(k==5)defend|=speed&&s.b.p.x<2400;
if(k==6)defend|=s.b.p.x<q.readFrom;
if(k==7)defend|=s.b.p.x<q.readFrom&&cornerSpeed<q.readSpeed;
if(k==8)defend|=cornerEnd==0&&s.b.p.x<q.readFrom&&cornerCount>8;
if(k==9)defend=cornerThreat>=2;
if(!defend)return;
q.bendX=q.readDepth;q.bendY=q.readSide;q.bendOff=q.readLength;
}
Tandem contactSave;
int retreat=0,receptions=0,offer=0;
int plansTried=0,sawPass=0,sawShot=0,since=0,failed=0,expected=-1;
void adjustScreen(){
int age=t-epoch;
if(!age&&expected>=0){
if(expected&&delta<0)++failed;
expected=-1;
}

}
bool baitShot(int age,Duo&d){
if(!age)retreat=0;
if(side||!opt.drop)return false;
if(age==1){
int adv=s.b.p.x-6000;
++plansTried;

bool cross=adv>=opt.dropLow&&adv<=opt.dropHigh&&abs(s.b.v.y)>=opt.dropWide;
bool wider=opt.curve&&adv>=opt.curveLo&&adv<=opt.curveHi&&abs(s.b.v.y)>=opt.curvePower&&left>=opt.curveStart;
if((!cross||left<opt.dropStart)&&!wider||receptions>=opt.dropLimit)return false;
retreat=s.b.v.y>0?-1:1;
offer=opt.drop;
if(opt.dropSwap&&receptions%2)offer=opt.dropSwap;
if(wider&&(!opt.curveRotate||receptions%opt.curveRotate))offer=7+opt.curve;
if(wider&&opt.curveSplit&&s.b.p.y+(s.b.v.y<0?810:-810)>C)offer=7+opt.curveSplit;
++receptions;
}
if(!retreat)return false;
if(age>opt.dropEnd||age>=6&&(s.b.v.x< -70||s.p[2].cd==5||s.p[3].cd==5)){retreat=0;return false;}
static const Backrun::Shape modes[]={
{3159,734,-207,123,1925,745,20,74,-39,-24,-10,-39,11,1},
{3143,732,-200,137,1973,717,0,79,-39,-18,-14,-38,11,1},
{3171,727,-206,147,1940,749,16,72,-38,-19,-14,-38,11,1},
{3201,640,-203,146,1946,700,18,69,-40,-22,-16,-38,11,1},
{3060,809,-219,140,1891,783,31,74,-40,-21,-15,-40,11,1},
{3131,790,-223,158,1641,800,16,94,-40,-15,-11,-36,11,0},
{3330,615,-241,140,1687,499,-25,120,-35,-23,-8,-40,10,1},
{2702,876,-205,122,1741,833,-27,81,-39,-18,-8,-40,13,1},
{2696,895,-205,116,1858,808,-32,96,-34,-22,-8,-40,13,1},
{2700,864,-219,114,1777,845,-29,73,-36,-19,-11,-40,13,1},
{2780,665,-180,130,1640,780,10,60,-38,-15,0,-40,13,0},
{2960,510,-194,99,1610,715,4,85,-38,-15,0,-40,12,0}
};
d=Backrun::align(s,age,retreat,modes[(offer-1)%size(modes)]);
return true;
}
press::Pulse pulse;
int lineRead=0,nearRead=0,relief=-1,initialTime=0;
void watchCenter(bool fresh){
if(fresh){lineRead=nearRead=0;relief=-1;initialTime=left;}
if(!opt.approach||!side)return;
const auto a=s.p[2].p,b=s.p[3].p;
int deep=max(a.x,b.x),front=min(a.x,b.x);
bool shield=deep>=opt.workReach&&front>=opt.workFloor&&abs(a.x-b.x)>=opt.workGap;
bool compact=max(abs(a.y-C),abs(b.y-C))<=opt.workHeight;
int distance=min(dist(a,s.b.p),dist(b,s.b.p));
if(opt.approach==2)shield=deep>=opt.workReach;
if(opt.approach==3)compact=abs(a.y-b.y)<=opt.workHeight;
if(opt.approach==4)shield=front>8000&&deep>opt.workReach;
if(opt.approach==5)shield=compact=true;
lineRead=clip(lineRead+(shield&&compact?2:-1),0,90);
nearRead=clip(nearRead+(distance<1270?3:-1),0,80);
if(lineRead>=opt.workTime*2&&t-epoch>=opt.workAge)relief=t;
}
bool priority()const{
if(!opt.approach||!side||delta>0||relief<epoch||t-relief>opt.stageStart)return false;
if(opt.workSide==1&&delta==0||opt.workSide==2&&delta<0)return false;
if(opt.stagePress&&nearRead>opt.stagePress)return false;
return true;
}
Options natural;
int lastEpoch=-1;
bool decideTempo=false;
void planTempo(int owner){
int age=t-epoch,span=left+age;
if(!decideTempo||!age)return;
decideTempo=false;
if(!opt.coachPolicy||age>=19||span<opt.coachBegin||span>opt.coachEnd||delta<-1||delta>0)return;
if(opt.coachPolicy==2&&!delta||opt.coachPolicy==3&&delta)return;
float x[Tempo::size],values[Tempo::count];
Tempo::encode(s,prev,age,left,delta,owner,x);
tempoNet.run(x,values);
int which=max_element(values,values+Tempo::count)-values;
auto prob=[](float y){return 1./(1.+exp(-double(y)));};
if(opt.coachPolicy==4){
which=0;for(int j:{1,5,7})if(values[j]>values[which])which=j;
}
if(prob(values[which])-prob(values[0])<opt.coachGate*.001)which=0;
if(opt.coachOverride)which=opt.coachOverride;
Tempo::adopt(opt,pace,which);
}
Curtain curtain;
Opening opening;
KickMemory memory;
Options opt; Pacing pace; Timing timing; Hunt hunt; Unlock neutral;
int t=0,left=0,delta=0,launch=-100,epoch=0,side=0,serve=0,role=0,parked=0,last=-1;
int passes=0,shots=0,openings=0,loses=0,cut=0,phase=0;
Field s,old;
V prev[4];
Opp opp[2];
Route route;
bool keepShot=false;
int tag=0,flightUntil=-1,commit=-1,link=0;
bool kickoff()const{
return s.b.p.x==6000 && s.b.v==V{} && s.p[0].v==V{} && s.p[1].p.x==2000 &&
s.p[2].v==V{} && (s.p[0].p.x==5500||s.p[2].p.x==6500);
}
void forecast(){
for(int i=0;i<2;i++)opp[i].build(s.p[i+2],prev[i+2].scale(.72));
tracker(s,prev,opp);
}
// If the passer can be pushed into a return ball, check a short set of
// alternative runs. Keep the receiver's instructions and the kick fixed.
Duo stayClear(Duo move,int offset,int who,const Options &o){
if(!o.evade||route.target<0||route.n-offset<=1)return move;
int runner=1-route.target;
int steps=min(route.n-offset,6);
auto p=s.p[runner];
bool press=dist(p.p,route.men[runner][max(0,offset)])>40&&offset>0;
bool risk=false;
for(int j=1;j<=steps;j++){
travel(p,route.a[runner][offset+j]);
for(int k=2;k<4;k++){
if(dist(p.p,drift(s.p[k],j))<668+tab.radius[j])press=true;
}
if(press&&dist(route.ball[offset+j],p.p)<min(1300,480+tab.radius[j]+j*56))risk=true;
}
if(!risk||Deadline::late(3870))return move;
int top=-BIG;V best=move.u[runner].a;
for(int it=-1;it<16;it++){
if(it>=0&&Deadline::late(4000))break;
V dir=it<0?move.u[runner].a:tab.dirs[it*3];
int low=BIG,sum=0;
for(int model=0;model<5;model++){
Field h=s;
int value=2000,pad=500,margin=300;
for(int j=1;j<=steps;j++){
Cmd c[4]{};
c[runner].a=it<0||j>3?route.a[runner][offset+j]:dir;
c[1-runner].a=route.a[1-runner][offset+j];
if(j==1)c[who].k=move.u[who].k;
for(int k=2;k<4;k++){
auto &f=h.p[k];
c[k].a=model==0?prev[k].scale(.63):model==1?V{}:model==2?accel(h.b.p-drift(f,3)):
model==3?accel(drift(h.p[runner],3)-drift(f,3)):accel(route.ball[offset+steps]-drift(f,steps+1-j));
}
int result=step(h,c);
if(result||h.b.p!=route.ball[offset+j]||h.p[1-runner].p!=route.men[1-runner][offset+j]){
value=-1600+50*j;break;
}
pad=min(pad,dist(h.b.p,h.p[runner].p)-450);
for(int k=2;k<4;k++)margin=min(margin,dist(h.p[k].p,h.p[runner].p)-600);
}
value+=clip(pad,0,140)+clip(margin,0,145)/5;
low=min(low,value);sum+=value;
}
int merit=low*2+sum-(it>=0?o.dodgeCost:0);
if(merit>top){top=merit;best=dir;}
if(it<0&&low>=2055)break;
}
move.u[runner].a=best;
return move;
}
Duo start(int owner,const Route &p,int kind){
route=p;launch=t;tag=kind;passes++;
return stayClear(p.cmd(0,owner),0,owner,opt);
}
Route restart(){
Route res;
int bait=opening.pick?opening.pick:opt.bait;
int pref=sign(s.p[1].p.y-C);
if(!pref)pref=1;
for(int wing:{pref,-pref}){
int dir=wing;
Track back,lead;
lead.start(s.p[0]);
for(int i=1;i<=14;i++){
auto p=lead.q[i-1];
V a=i<=6?V{23,-dir*33}:V{40,-dir*5};
if(abs(p.p.y-C)>1760)a={34,dir*22};
if(bait==6)a=i<=5?V{40,0}:V{10,-dir*39};
lead.add(i,a);
}
for(int angle:{0,6,10,14,18,22,26}){
V a{int(sqrt(1680.-angle*angle)),dir*angle};back.start(s.p[1]);
for(int i=1;i<=14;i++)back.add(i,a);
if(Deadline::late(3400)&&res.n)return res;
for(int ky=708;ky<=788;ky+=4){
Body b=s.b;b.v={0,ky*dir};
V path[15];
for(int i=1;i<=14;i++){
b.p=b.p+b.v;finish(b);path[i]=b.p;
if(i<10)continue;
auto q=back.q[i];V target=q.p;
if(abs(b.p.y-target.y)>440)continue;
for(int dx:{225,382,460}){
int kx=tab.inverse(i,target.x+dx-6000);
if(kx*kx+ky*ky>=641601)continue;
V at{6000-tab.advance[i][-kx],b.p.y};
if((at-target).size()>249900)continue;
int gap=dist(at,opp[0].free[i])-tab.radius[i];
double val=-270*abs(i-11)+.32*dx+.22*gap-abs(abs(at.y-C)-1180)*.57-abs(14-angle)*(12+opt.orient*30)+.6*ky;
if(val<=res.merit)continue;
bool good=true;
for(int j=1;j<i;j++){
V pt{6000-tab.advance[j][-kx],path[j].y};
if((pt-back.q[j].p).size()<202500||(pt-lead.q[j].p).size()<202500){good=false;break;}
}
if(!good)continue;
res.kick={kx,dir*ky};res.n=i;res.target=1;res.merit=val;
for(int j=1;j<=i;j++){
res.ball[j]={6000-tab.advance[j][-kx],path[j].y};
res.a[0][j]=lead.a[j];res.a[1][j]=back.a[j];
res.men[0][j]=lead.q[j].p;res.men[1][j]=back.q[j].p;
}
}
}
}
}
}
return res;
}
Duo shoot(int owner,Finish shot){
Duo d;
d.u[owner].k=shot.k;
shots++;tag=3;flightUntil=t+shot.t;
keepShot=opt.contactShot&&shot.worst>=9||opt.protectFlight&&(left<=opt.closing||opt.protectFlight>=2)&&shot.worst>=14;
return d;
}
// A return pass gives up an open angle. Prefer a controllable touch
// on the same side of the pitch with a verified shot at the next touch.
// A passer being hit can redirect their own bank pass. Moving without
// contact is not a sufficient guarantee for the ball on its return.
bool endDanger(const Route &r,int who,Finish shot)const{
if(!opt.secure||delta>0||shot.t>left||shot.worst<32||r.at.x+830>=s.b.p.x)return false;
int lead=left-shot.t;
if(lead<10)return true;
bool veryLate=delta<0&&left<opt.protectTime;
if(veryLate&&shot.worst>=180&&min(r.sure,r.body)<opt.releasePad)return true;
int off=1-r.target;
int near=10000;
for(int h=1;h<=min(7,r.n);h++){
for(int j=0;j<2;j++){
near=min(near,dist(opp[j].free[h],r.men[off][h])-600-tab.radius[h]);
}
if(near<55&&dist(r.men[off][h],r.ball[h])<opt.bankGap)return true;
}
if(opt.secure>=2&&near<0&&r.sure<145&&shot.worst>190)return true;
if(opt.secure>=3&&r.sure<215&&s.b.p.x-r.at.x>2120&&shot.worst>240)return true;
return false;
}
// Detect an empty goal independently of the intended pass.
bool withdrawn(const Finish &shot,const Route &p)const{
if(!opt.abandon||left<opt.openMin||left>opt.openMax||delta>0||shot.t>left||shot.t>=99)return false;
bool retreat=p.at.x+opt.backStep<s.b.p.x;
if(opt.offSide==1&&!delta||opt.offSide==2&&delta<0)return false;
int nearest=15000;
for(int j=2;j<4;j++)nearest=min(nearest,dist(s.p[j].p,{W,clip(s.p[j].p.y,3000,5000)}));
bool vacant=nearest>=opt.farPost;
bool clean=shot.worst>=opt.freeRisk;
if(opt.abandon==1)return retreat&&clean&&vacant;
if(opt.abandon==2)return retreat&&(clean||vacant&&shot.worst>=80);
if(opt.abandon==3)return clean&&vacant&&(retreat||shot.t<=opt.instant);
if(opt.abandon==4)return clean&&(shot.t<=opt.instant||vacant);
if(opt.abandon==5)return clean&&(retreat||min(p.body,p.sure)<175);
if(opt.abandon==6)return shot.worst>=64&&vacant;
if(opt.abandon==7)return clean&&shot.t<=opt.instant;
return false;
}
// A tackle may speed up the nearer defender. Recheck the pass against
// both paths whenever they can collide before the receiver's touch.
bool crossing(const Route &p)const{
if(!opt.checkRelay||left<29||!p.n||p.sure>620||Deadline::late(3210))return false;
int h=min(9,p.n);
Relay zone;
zone.generate(s,opp,h,opt.checkRelay);
if(!zone.active)return false;
for(int j=2;j<=h;j++)for(int k=0;k<2;k++){
auto &z=zone.zone[k][j];
if(z.extended&&z.gap(p.ball[j])<500+opt.contactCut)return true;
}
return false;
}
bool doorway(PlanSearch &control,Route &p,Finish &shot){
if(!opt.keepAngle||delta>0||!p.n||Deadline::late(2970))return false;
bool retreat=p.at.x+opt.backStep<s.b.p.x;
int m=opt.keepAngle;
if(!retreat&&m!=4&&m!=5&&m!=6&&m!=10)return false;
if(s.b.p.x<5350||left<9)return false;
if(max(s.p[2].p.x,s.p[3].p.x)>10200&&left>75&&s.b.p.x<8800)return false;
GoalSearch now{s,opp,left};
now.crossGuard=opt.contactLine;
shot=now.run(false,1,opt.cover,opt.lineStyle);
if(withdrawn(shot,p))return true;
if(shot.t>=99||shot.t>left||shot.worst<opt.freeLine)return false;
int spare=left-shot.t;
if(spare<10)return true;
if(m==3&&delta<0&&spare<15)return true;
int width=clip(min({p.sure,p.body,790}),0,790);
const Route *choice=nullptr;
double score=-1e9;
int sought=0;
Route *possible[PlanSearch::SLOTS];int count=0;
for(auto &v:control.pool){
if(!v.n||v.at.x+430<s.b.p.x||v.n+2>left||min(v.sure,v.body)<max(75,width/4))continue;
if(v.at.x>11340||min(v.at.y,H-v.at.y)<520)continue;
possible[count++]=&v;
}
partial_sort(possible,possible+min(count,12),possible+count,[](auto a,auto b){return a->merit>b->merit;});
for(int j=0;j<min(count,12);j++){
if(Deadline::late(3770))break;
auto &v=*possible[j];
int worst=4096,room=4000;
for(int kind:{0,4}){
Future f;
if(!f.build(s,opp,v,control.owner,kind,1)){worst=-BIG;break;}
Opp pred[2];
for(int k=0;k<2;k++){
pred[k].build(f.h.p[2+k],{});
room=min(room,dist(f.h.p[2+k].p,v.at));
}
GoalSearch test{f.h,pred,left-v.n};
auto next=test.run(false,0,0,1);
if(next.t>=99||next.t+v.n>left){worst=-BIG;break;}
worst=min(worst,next.worst);
if(worst<20)break;
}
if(worst<20)continue;
++sought;
double merit=.3*v.merit+1.4*min(800,v.sure)+1.1*min(v.body,650)
+1.3*min(600,worst)+.37*min(2400,room)-.42*abs(v.at.x-8860);
if(m==2||m==5)merit+=50*v.n;
if(m==6||m==7)merit-=.74*abs(v.at.x-s.b.p.x);
if(merit>score){score=merit;choice=&v;}
}
if(choice){
if(retreat||m==4||m==5||m==6||width<350)p=*choice;
return false;
}
if(endDanger(p,control.owner,shot))return true;
if(m==8||m==4)return retreat&&width<300&&left<=80;
if(m==9)return retreat&&width<360&&spare<19;
if(m==10)return retreat&&delta<0&&width<270&&spare<35;
return false;
}
int lastPause=-10,pauses=0;
bool layoff(int owner,Duo &out){
if(!opt.layoff||left<=max(4,opt.freeClock)||Deadline::late(3500))return false;
if(t-lastPause>2)pauses=0;
if(pauses>=3)return false;
int best=-BIG;
V home{W,C};
for(int k=0;k<36;k++){
if((k%4)==0&&Deadline::late(4050))break;
Cmd c[4]{};
for(int i=0;i<2;i++){
auto &p=s.p[i];V d=s.b.p-p.p;
if(k<4)c[i].a=k==0?V{}:k==1?accel(-p.v):k==2?accel(d-p.v):accel(home-p.p);
else c[i].a=tab.dirs[((k-4)*3+i*int((k-4)/8+1)*9)%48];
}
for(int j=0;j<12;j++){
c[owner].k={};
if(j>0){
if(s.p[1-owner].cd>1)continue;
auto &mate=s.p[1-owner];
V target=mate.p+mate.v+c[1-owner].a;
V kick=target+tab.dirs[(j*4)%48].scale(11.7)-s.b.p;
if(!kick.size()||kick.size()>641600)continue;
c[owner].k=kick;
}
Field v=s;
if(step(v,c)||v.ready(2)||v.ready(3))continue;
if(!v.ready(0)&&!v.ready(1))continue;
int pad=4000,bumpGap=4000;
for(int m=2;m<4;m++){
pad=min(pad,dist(s.p[m].p+s.p[m].v,v.b.p)-541);
for(int p=0;p<2;p++)
bumpGap=min(bumpGap,dist(s.p[m].p+s.p[m].v,v.p[p].p)-655);
}
if(pad<30||bumpGap<0||v.b.p.x<510&&abs(v.b.p.y-C)<1220)continue;
int score=min(pad,800)+min(bumpGap,550)-abs(v.b.p.x-10300)/4
+min(1200,dist(v.p[0].p,v.p[1].p))/4+(j?0:230);
if(v.ready(0)&&v.ready(1))score+=90;
if(score>best){best=score;out.u[0]=c[0];out.u[1]=c[1];}
}
}
if(best==-BIG)return false;
lastPause=t;++pauses;tag=26;return true;
}
// When no ordinary pass exists, allow a deliberate rebound off a player
// or board. Score the next reachable touch after the first exact step.
int regain=-1;
bool toBall(Duo&d){
if(t>regain||!opt.reclaim)return false;
if(s.ready(2)||s.ready(3)){regain=-1;return false;}
Path z;z.trace(s.b,min(18,left));
if(z.goal<0)return false;
Chase target;int k=-1;
int rival=min(race(s.p[2],z,z.n,true).t,race(s.p[3],z,z.n,true).t);
if(z.goal==1&&rival>=z.n)return false;
for(int i=0;i<2;i++){
auto &p=s.p[i];
for(int n=max(1,p.cd);n<=min({z.n,target.t,rival+opt.skipRace});n++){
V b=z.b[n].p;
if(dist(project(drift(p,n)),b)>tab.radius[n]+525)continue;
for(V a:{aim(p,b,n),accel(b-drift(p,n)),accel(b-p.p)}){
Body u=p;bool good=true;
for(int j=1;j<=n;j++){
travel(u,a);
if(j<n&&(u.p-z.b[j].p).size()<202500){good=false;break;}
}
int slack=500-dist(b,u.p);
if(good&&slack>=0&&(target.t>n||slack>target.slack)){
target={n,a,b,slack,true};k=i;
}
}
}
}
if(k<0)return false;
d.u[k].a=target.a;
auto &m=s.p[k^1];V b=target.dst;int sy=b.y<C?1:-1;
V outlet=project(b+V{1280,sy*1830});
if(dist(m.p,b)<2380)outlet=project(b+V{-1300,sy*1660});
if(opt.reclaim>=2)outlet=project(b+V{-2400,sy*1030});
d.u[k^1].a=accel(outlet-drift(m,6));
return true;
}
int looseValue(const Duo &d,int who,int scenario)const{
Cmd c[4]={d.u[0],d.u[1]};
for(int i=2;i<4;i++){
auto &p=s.p[i];
if(scenario==0)c[i].a=(opp[i-2].next[1]-p.p-p.v).cap(40);
if(scenario==1)c[i].a=accel(s.b.p-p.p-p.v);
if(scenario==2)c[i].a=accel(s.b.p+d.u[who].k-p.p-p.v);
if(scenario==3)c[i].a=prev[i];
if(scenario==4)c[i].a=accel(V{W-340,C}-p.p-p.v);
}
Field f=s;
int goal=step(f,c);
if(goal)return goal*32000;
bool have=f.ready(0)||f.ready(1),theirs=f.ready(2)||f.ready(3);
if(theirs)return have?-3800:-29000;
if(have)return 11000+f.b.p.x/2;
int horizon=min(left-1,19);
int hit[4]={99,99,99,99};
int margin=3000;
for(int n=1;n<=horizon;n++){
auto &ball=f.b;
ball.p=ball.p+ball.v;
bool line=(ball.p.x>W||ball.p.x<0)&&mouth(ball.p.y);
for(int j=0;j<4;j++){
Body &p=f.p[j];
travel(p,{});
int radius=(p.cd||line)?449:500;
int room=dist(p.p,ball.p)-radius-tab.radius[n];
if(room<=0&&hit[j]==99){
if(j>=2||!p.cd||!opt.assist)hit[j]=n;
else if(opt.assist>=3&&dist(p.p,ball.p)<450)return -opt.bumpCost;
}
if(j>=2&&room>0&&room<opt.scramblePad&&opt.assist>=2&&hit[j]==99)hit[j]=n;
if(j>=2)margin=min(margin,room);
}
V oldSpot=ball.p;
goal=finish(ball);
if(oldSpot!=ball.p&&!goal){
for(int j=0;j<4;j++){
int room=dist(f.p[j].p,ball.p)-500-tab.radius[n];
if(room<=0&&hit[j]==99&&(j>=2||!f.p[j].cd))hit[j]=n;
if(j>=2)margin=min(margin,room);
}
}
int ours=min(hit[0],hit[1]),foe=min(hit[2],hit[3]);
if(goal>0&&foe==99&&ours==99)return 26000+min(1900,margin)-45*n;
if(goal<0&&ours>=n)return -31000;
if(ours<=n||foe<=n){
int x=clip(ball.p.x,0,W);
int forward=x-s.b.p.x;
if(foe<ours)return -13700+x/2+clip(forward/3,-1000,1000)+n*60;
if(foe==ours)return -5100+x/2-n*90;
int y=abs(ball.p.y-C);
int speed=clip(int(ball.v.len()),0,1250);
int charge=0,space=6000;
for(int j=0;j<2;j++){
if(hit[j]==ours&&f.p[j].cd==0)charge=1;
for(int k=2;k<4;k++)if(hit[j]==ours)space=min(space,dist(f.p[j].p,f.p[k].p));
}
int price=charge?2400:-1300;
return 3500+price+min(900,margin)*5+min(space,2000)+x/4-2*max(0,y-3050)-n*120-speed/3;
}
}
return -2900;
}
// Search through cooldown contacts instead of assuming the ball will keep its velocity.
bool retrieve(int who,Duo&out){
if(!opt.recoverPlan||left<=opt.recoverClock||Deadline::late(2930))return false;
int mate=1-who;
int span=min({left-1,opt.recoverSteps,12});
Route best;int top=-BIG;
V ball=s.b.p;
V projected[2][14];
for(int k=0;k<2;k++){
auto p=s.p[2+k];
for(int j=1;j<=span;j++){travel(p,{});projected[k][j]=p.p;}
}
int gdir=ball.y<C?1:-1;
int speed[]={800,260,91,517,137,696,385,42,224,630,152,343};
for(int k=0;k<opt.recoverTry;k++){
if(k==1352&&best.n)break;
if(!(k&15)&&Deadline::late(3430))break;
int ds=k%48,row=k/48;
V kick=tab.dirs[(k*19+row*7)%48].unit(speed[(row+ds)%12]);
if(k%23==0)kick={};
if(k%21==0)kick=tab.pass(clip(3+row%8,3,10),drift(s.p[mate],4)-ball).cap(800);
V accel0=tab.dirs[(k*7+row*13)%48];
int slot=row%5;
int close=clip(2+(k%7),2,8);
Field f=s;
int clearance=2300,body=1800;int role=-1,until=0;
V line[2][14],men[2][14],path[14];
for(int j=1;j<=span;j++){
Cmd c[4]{};
if(j==1)c[who].k=kick;
V point=project(f.b.p+(j==1&&kick.size()?kick:f.b.v)*min(4,close));
c[mate].a=accel(point-drift(f.p[mate],close));
if(slot==1)c[mate].a=accel(f.b.p-drift(f.p[mate],2));
if(slot==2)c[mate].a=accel(V{clip(ball.x-1900,2500,8600),C+1450*gdir}-drift(f.p[mate],6));
if(j<=min(5,2+row%6))c[who].a=accel0;
else c[who].a=accel(point-drift(f.p[who],max(1,7-j)));
if(slot==3&&j<=3)c[who].a=accel(point-drift(f.p[who],4));
if(slot==4&&j<=4)c[who].a=accel(f.p[who].p-point);
if(j==1)for(int i=2;i<4;i++)c[i].a=prev[i].scale(.58).cap(40);
if(step(f,c)||f.ready(2)||f.ready(3))break;
int radius=tab.radius[j]*opt.recoverRisk/100;
for(int i=0;i<2;i++){
line[i][j]=c[i].a;men[i][j]=f.p[i].p;
clearance=min(clearance,dist(f.b.p,projected[i][j])-500-radius);
body=min(body,dist(f.p[who].p,projected[i][j])-600-radius);
}
path[j]=f.b.p;
if(clearance<opt.recoverGap)break;
if(f.ready(who)||f.ready(mate)){
role=f.ready(mate)?mate:who;
until=j;break;
}
}
if(role<0||body<opt.recoverBody)continue;
int y=abs(f.b.p.y-C);
int cover=1700;
for(int j=1;j<=until;j++)for(int i=0;i<2;i++)cover=min(cover,dist(men[role][j],projected[i][j])-600-tab.radius[j]);
int space=clip(min(dist(f.p[2].p,f.b.p),dist(f.p[3].p,f.b.p)),500,3300);
int score=clip(clearance,-430,510)*7+2*clip(cover,-850,460)+space+f.b.p.x/5
-3*max(0,y-3100)-until*61+(role==mate?240:0);
if(score<=top||score<opt.recoverFloor)continue;
top=score;best.kick=kick;best.n=until;best.target=role;best.sure=clearance;
best.body=cover;best.at=f.b.p;best.safe=clearance;best.merit=score;
for(int h=1;h<=until;h++){
best.ball[h]=path[h];
for(int i=0;i<2;i++){best.a[i][h]=line[i][h];best.men[i][h]=men[i][h];}
}
}
if(!best.n)return false;
regain=t+opt.scrambleAge;
out=start(who,best,43);
return true;
}

bool scramble(int who,Duo &out,const Route* saved=nullptr){
if(retrieve(who,out))return true;
// A clear pass with a small risk of body contact beats a blind loose ball.
if(opt.softExit&&saved&&saved->n&&saved->sure>=0&&saved->body>=-300)return false;
if(Deadline::late(3560)||left<=10)return false;
struct Option {Duo d;int value=-BIG;};
Option choices[64]{};
int mate=who^1;
for(int k=0;k<1376;k++){
if((k&15)==0&&Deadline::late(4030))break;
int step=(k/96)%4;
double power=step==0?800.:step==1?365.:step==2?70.:625.;
int turn=(k*37)%96;
V u=tab.dirs[turn/2];
if(turn&1)u=u+tab.dirs[(turn/2+1)%48];
Duo z;
z.u[who].k=u.unit(power);
if(k<96&&k%2==0)z.u[who].k={};
else if(k<192&&k%3==0)z.u[who].k=(s.p[mate].p+s.p[mate].v-s.b.p).cap(800);
int move=k/384;
for(int j=0;j<2;j++){
auto &a=s.p[j];
V x=z.u[who].k;
if(!move)z.u[j].a=accel(s.b.p+x-a.p-a.v);
if(move==1)z.u[j].a=accel(a.p-s.b.p-x-a.v);
if(move==2)z.u[j].a=tab.dirs[(k*13+19*j)%48];
if(move==3)z.u[j].a=accel(V{W,C}-a.p-a.v.scale(4));
}
int value=looseValue(z,who,0);
if(value<=-13500)continue;
int idx=(turn/6)*4+step;
if(value>choices[idx].value)choices[idx]={z,value};
}
sort(begin(choices),end(choices),[](auto &u,auto &v){return u.value>v.value;});
int top=-BIG;
for(auto &q:choices){
if(q.value<=-BIG||Deadline::late(4500))break;
int low=q.value,sum=q.value;
for(int j=1;j<=5;j++){
int v=looseValue(q.d,who,j);
sum+=v;low=min(low,v);
}
int val=sum/6+low*2/3;
if(low< -20000)val-=6800;
if(val>top){top=val;out=q.d;}
}
// Before committing to an unsafe return, check if it immediately gifts the ball away.
if(top<opt.escapeFloor&&saved&&saved->n&&saved->sure<0&&opt.blockPass){
bool danger=false;
Duo d=saved->cmd(0,who);
for(int mode=0;mode<3;mode++){
Field f=s;Cmd c[4]={d.u[0],d.u[1]};
for(int k=2;k<4;k++){
auto &p=s.p[k];
if(mode==1)c[k].a=prev[k];
if(mode==2)c[k].a=accel(s.b.p+d.u[who].k-p.p-p.v);
}
if(!step(f,c)&&(f.ready(2)||f.ready(3))&&!f.ready(0)&&!f.ready(1))danger=true;
}
bool playLoose=top>=opt.exitValue&&danger;
if(playLoose&&(opt.blockPass==1||opt.blockPass==3||
opt.blockPass==4&&delta>=0&&left<=61))top=opt.escapeFloor;
else if(opt.blockPass>=2&&!Deadline::late(2840)){
auto oldOpt=opt;
opt.recoverGap=-275;opt.recoverBody=-640;opt.recoverRisk=73;
opt.recoverFloor=-2050;opt.recoverTry=1450;
bool won=retrieve(who,out);
opt=oldOpt;
if(won)return true;
if(playLoose)top=opt.escapeFloor;
}
}
if(top<opt.escapeFloor)return false;
regain=t+opt.scrambleAge;
tag=27;return true;
}
// Change the first shooting angle by carrying without spending the kick.
int nudgeUntil=-1,curveSign=0;
bool nudge(int owner,bool fresh,Duo &out){
if(!opt.nudge||owner||!side||delta>0||left<=8)return false;
if(fresh){
nudgeUntil=-1;
if(left<opt.nudgeStart||left>opt.nudgeEnd)return false;
int n=min(opt.nudge,left-9);
if(!n)return false;
nudgeUntil=t+n;
curveSign=s.b.p.y>=s.p[2].p.y?1:-1;
if(opt.lean==1)curveSign=s.b.p.y>C?1:-1;
if(opt.lean==2)curveSign=s.p[3].p.y<=C?1:-1;
}
if(t>=nudgeUntil)return false;
forecast();
GoalSearch gs{s,opp,left};
auto shot=gs.run(false,1,opt.cover,opt.lineStyle);
if(shot.t<=left&&shot.worst>=0){nudgeUntil=-1;out=shoot(owner,shot);return true;}
int shift=clip(curveSign*opt.nudgeAngle,-38,38);
if(opt.swerve&&t-epoch>=opt.swerve)shift=-shift;
Duo d;
d.u[0].a={int(sqrt(1680.-shift*shift)),shift};
d.u[1].a=V{37,-curveSign*17};
Cmd c[4]={d.u[0],d.u[1]};
Field next=s;
if(step(next,c)||!next.ready(0)){nudgeUntil=-1;return false;}
for(int i=0;i<2;i++){
if(opp[i].safety(next.b.p,1)<opt.nudgeGuard||dist(opp[i].free[1],next.p[0].p)<650){
nudgeUntil=-1;return false;
}
}
out=d;tag=29;return true;
}
int recipe=-1;
void lastKickoff(){
recipe=-1;nudgeUntil=-1;opt.nudge=0;
if(!opt.sprint||delta>0||delta<-1||left<opt.dashLo||left>opt.dashHi)return;
constexpr int plays[20]={-1,0,37,62,38,11,81,24,61,52,63,2,58,50,139,64,27,71,73,17};
float f[48],z[40];memory.features(s,left,delta,f);
int j=28;
for(int t:{14,16,18,20,22,24,26,28,30,32})f[j++]=clip(left-t,-6,6)*.5f;
float a=f[0],b=f[1],c=f[2];
float e[]={a*b,a*c,b*c,abs(b),abs(c),abs(a-b),abs(a-c),float(b>a)-float(b<a),float(c>0)-float(c<0),float(b>0)-float(b<0)};
copy_n(e,10,f+j);
sprintNet.run(f,z);
int best=0;double merit=-1e9;
for(int i=0;i<20;i++){
double score=1./(1.+exp(-double(z[2*i])))+.19/(1.+exp(-double(z[2*i+1])));
if(!i)score+=.001*opt.dashBias;
if(score>merit){merit=score;best=i;}
}
int code=plays[best];
if(opt.sprint==2)code=left<17?-1:left<20?73:left<24?11:left<28?37:24;
if(opt.sprint==3&&code>60)code=-1;
if(opt.sprint==4&&code<=60)code=-1;
recipe=code;
if(code<0)return;
opt.fast=0;
if(code>=61&&code<=90){
const int angles[5]={0,-25,28,-36,36};
opt.nudge=1+(code-61)/5;
opt.nudgeAngle=angles[(code-61)%5];
}
if(code==139){
opt.attack=2;opt.tempo=.82;opt.guard=.92;opt.side=1.62;opt.feed=-200;opt.clutchPower=333;
}
}
// Prefer extra return time over a direct outlet when no shot or pass can finish.
void clearLate(Duo &d,int who){
if(delta<0||left<4||left>opt.clearClock||s.b.p.x>6450)return;
int best=-BIG,limit=min(left,22);
V zone[4][23];
for(int j=0;j<4;j++){
Body a=s.p[j];
for(int h=1;h<=limit;h++){
travel(a,{});
zone[j][h]=a.p;
}
}
for(int k=0;k<145;k++){
if(!(k%12)&&Deadline::late(4020))break;
V u=k==0?d.u[who].k:V{ir(800*cos((k-72)*.0209)),ir(800*sin((k-72)*.0209))}.cap(800);
Body b=s.b;b.v=u;
int cost=60000,space=1050;
for(int h=1;h<=limit;h++){
b.p=b.p+b.v;
int gap=min(dist(b.p,zone[2][h]),dist(b.p,zone[3][h]))-500-tab.radius[h];
if(h<=4)gap=min(gap,min(dist(b.p,zone[0][h]),dist(b.p,zone[1][h]))-500);
int goal=finish(b);
if(goal<0){cost=-BIG;break;}
gap=min(gap,min(dist(b.p,zone[2][h]),dist(b.p,zone[3][h]))-500-tab.radius[h]);
if(gap<=0||goal>0||h==limit){
int distance=dist(b.p,{0,clip(b.p.y,3000,5000)});
int arrival=0;
while(arrival<24&&tab.advance[arrival][800]<=distance)++arrival;
cost=(h+arrival)*1530+min(space,680)+min(gap,0)/3+distance/9;
if(goal>0&&gap>0)cost+=72000;
break;
}
space=min(space,gap);
}
if(cost>best){best=cost;d.u[who].k=u;}
}
}
Duo attack(int i,bool fresh){
launch=-100;
forecast();
if(opt.vacant&&!fresh&&left>=opt.netFloor&&left<=opt.netEnd&&s.b.p.x>=opt.netStart){
auto distGoal=[](V p){return dist(p,{W,clip(p.y,3000,5000)});};
int required=opt.netGuard;
if(opt.vacant==2&&delta<0)required+=420;
int nearest=min(distGoal(s.p[2].p),distGoal(s.p[3].p));
bool behind=opt.earlyFinish&&delta<0&&left<=opt.finishTime;
if(behind)required=min(required,opt.finishSpan);
if(nearest>=required){
GoalSearch free{s,opp,min(left,opt.netTime)};
free.crossGuard=opt.contactLine;
auto chance=free.run(false,1,opt.cover,opt.lineStyle);
int room=opt.verifiedMargin;
if(opt.earlyFinish>=1&&behind&&chance.t<=10)room=min(room,opt.deepSafe);
if(opt.earlyFinish>=2&&nearest>=opt.wideOpen&&chance.t<=9&&(delta||opt.earlyFinish>=3))room=min(room,opt.farSafe);
if(opt.vacant>=3&&chance.t>7)room+=105;
if(opt.vacant==4&&delta<0&&left<=128)room+=240;
if(chance.t<=opt.netTime&&chance.t<=left&&chance.worst>=room)return shoot(i,chance);
}
}
// Take a clean close-range finish before considering a backwards pass.
if(opt.tapIn&&!fresh){
int depth=min(left,opt.tapIn);
int distance=dist(s.b.p,{W,clip(s.b.p.y,3000,5000)});
if(depth>=1&&distance<=tab.advance[min(depth,10)][800]){
GoalSearch close{s,opp,depth};
auto f=close.run(false,1,0,3);
if(f.t<=depth&&(f.worst>=opt.tapRoom||f.t==1&&f.worst>=10))
return shoot(i,f);
}
}
bool wait=pace.circulate(s,left,delta,opt);
bool advance=opt.range>0&&delta>=-1&&timing.opposed==false;
if(opt.range==2&&delta<0)advance=advance&&pace.armed;
if(opt.reset&&t<commit)wait=advance=false;
if(opt.lock&&delta<=0&&t-epoch>opt.lock&&s.b.p.x<3800)advance=wait=false;
if(advance){
int due=opt.volley+max(0,9650-s.b.p.x)/240;
if(opt.border!=72&&t-epoch>0&&left<=opt.border&&min(s.p[2].p.x,s.p[3].p.x)>10500)due+=7;
if(opt.earlySet>0&&min(s.p[2].p.x,s.p[3].p.x)>10000)due+=opt.earlySet;
if(delta>0)due=11;
wait=left>due;
}
bool pressure=priority();
int escape=delta<0&&opt.drawClock?opt.drawClock:opt.workLeft;
if(opt.finishLimit)escape+=clip((8800-s.b.p.x)/230,-12,20);
if(pressure&&left<=escape)wait=advance=false;
if(!fresh&&wait){
Duo calm;
int style=advance?2:1;
if((opt.range==3||opt.range==5||opt.range==6)&&left>=95&&s.b.p.x<6600)style=1;
auto attackPlan=opt;
if(pressure&&left<=opt.workLeft+opt.stageStart&&opt.stagePos){
attackPlan.zone=opt.stageArea;
attackPlan.wallSide=opt.stageSpread;
attackPlan.circle=opt.stagePos>2?0:attackPlan.circle;
attackPlan.releaseAt=190;
attackPlan.launch=68;
attackPlan.border=escape+36;
if(opt.stagePos>=2)attackPlan.buffer=min(188,attackPlan.buffer);
if(opt.stagePos>=4)attackPlan.minimum=min(32,attackPlan.minimum);
style=2;
}
PlanSearch control{s,opp,attackPlan,i,left,style};
auto q=control.run();
bool can=style==2?(q.sure>=opt.minimum&&q.body>=opt.minimum&&q.at.x>=min(3700,s.b.p.x)&&
(q.at.x>=5900||q.at.x>s.b.p.x+1250)&&q.n+6<left):
(opt.hold>=8?timing.protectedBall(s,q,opt,left,delta):(q.sure>=16&&q.body>0&&q.at.x<8050));
bool transition=opt.earlyCut>0&&left-q.n<opt.earlyCut&&min(s.p[2].p.x,s.p[3].p.x)>10000&&delta<=0;
if(q.n&&((!transition&&(can||(style==2&&opt.retain)))||Deadline::late(3430))){
Finish now;
if(doorway(control,q,now))return shoot(i,now);
if(!crossing(q))return start(i,q,11);
if(now.worst>=35&&now.t<=left)return shoot(i,now);
}
pace.armed=false;
wait=false;commit=t+opt.reset;
}
GoalSearch gs{s,opp,left};
if(left<=opt.closing&&delta>=-1&&delta<=0&&
(opt.flightClock!=2||delta<0)&&(opt.flightClock!=3||!delta)){
gs.clockMode=opt.flightClock;gs.clockPad=opt.closingPad;gs.window=opt.boundary;
}
if(left>opt.contactEnd)gs.crossGuard=opt.contactLine;
auto shot=gs.run(left<=34&&delta==0,1,opt.cover,opt.lineStyle);
if(opt.banks){
auto a=Banks::solve(s,opp,left,shot,opt.banks);
if(a.k!=shot.k&&!Recovery::cross(s,a.t,opt.flightGuard))shot=a;
}
if(opt.flightGuard>=3&&shot.t>=7&&left>shot.t+6&&Recovery::cross(s,shot.t,opt.flightGuard-2))
shot.worst=min(shot.worst,-170);
// Risking a turnover to shoot before the whistle has little value when leading.
bool ahead=delta>0&&left<=opt.holdMarginTime&&shot.worst<0;
if(ahead){
PlanSearch safe{s,opp,opt,i,left,1};
auto r=safe.run();
if(r.n&&r.sure>=opt.preferSafe&&r.body>=opt.preferBody)return start(i,r,11);
if(left<=opt.clearClock&&s.b.p.x<=6450){
Duo u;tag=4;u.u[i].k=(V{W,C}-s.b.p).unit(800);clearLate(u,i);return u;
}
}
bool ready=!ahead && !wait && shot.t<99 && shot.t<=left &&
(shot.worst>=10||(!fresh&&shot.clear>=105+opt.shot&&shot.worst>=(-8+opt.avoidShot))||left<=shot.t+1);
if(ready)return shoot(i,shot);
if(fresh&&i==0&&recipe>0&&recipe<=60){
auto r=FastStart::run(s,left,recipe);
if(r.n)return start(i,r,1);
}
if(fresh&&opt.fast&&left>=opt.beginAt&&left<=opt.until&&i==0){
int kind=opt.fast;
kind=memory.choice(s,left,delta,opt.fast,opt.fastBias);
auto r=FastStart::run(s,left,kind);
if(r.n&&r.sure>=opt.least)return start(i,r,1);
}
if(fresh&&left>(opt.shortplay==1?22:26) && opt.attack!=2&&opening.pick!=7){
auto p=restart();
if(p.n){openings++;return start(i,p,1);}
}
Options tuning=opt;
if(pressure&&opt.stageSkip){
tuning.loose=1;tuning.escort=opt.stageSkip;
tuning.brake=opt.rough;tuning.channel=0;
}
PlanSearch search{s,opp,tuning,i,left};
auto p=search.run();
if(!fresh&&opt.layoff&&shot.worst<5&&(!p.n||opt.layoff>=2&&p.sure<0&&left>14)){
Duo u;if(layoff(i,u))return u;
}
if(opt.trapped&&!fresh&&shot.worst<(opt.risky?opt.turnLimit:-20)&&left>=max(16,opt.freeClock)){
bool trouble=!p.n||(opt.trapped>1&&p.sure< -90&&p.body<0);
if(opt.trapped==3&&p.n&&p.body<-260&&p.sure<50)trouble=true;
if(opt.trapped>=4&&p.n&&p.sure<(opt.trapped==4?-85:opt.trapped==5?-28:0))trouble=true;
if(opt.risky&&p.n&&left>opt.riskLimit){
if(p.sure<0||p.body<-opt.bodyLimit&&p.sure<65)trouble=true;
if(opt.risky>=2&&p.body<-opt.bodyLimit&&p.sure<240)trouble=true;
if(opt.risky>=3&&p.sure<25)trouble=true;
}
if(opt.forceEscape&&p.n&&p.sure<opt.forceEscape&&p.body<=-140)trouble=true;
if(trouble){
Duo u;if(scramble(i,u,&p))return u;
}
}
int threshold=opt.lastGap>0?shot.t+opt.lastGap:10;
bool forced=left<=threshold;
if(opt.lastGap&&p.n&&left<=14){
int n=1;while(n<16&&tab.advance[n][800]<=W-p.at.x)n++;
forced=forced||(p.n+n>left);
}
if(ahead&&p.n&&p.sure>=opt.preferSafe&&p.body>=opt.preferBody)return start(i,p,2);
if(shot.t<=left && shot.t<99 && (forced || !p.n || shot.worst>=opt.strict) && (p.n==0||(shot.clear>max(-75,p.safe-42)&&shot.worst> -140)||
(p.sure<0&&shot.clear> -10+opt.shot)||forced))return shoot(i,shot);
if(p.n){
if(opt.checkRelay>2&&crossing(p)){
Duo escape;if(scramble(i,escape))return escape;
}
return start(i,p,2);
}
Duo d;tag=4;
V target{W,C+(s.p[3].p.y>=C?-900:900)};
d.u[i].k=(target-s.b.p).unit(800);
d.u[i].a=accel(target-s.p[i].p);
d.u[i^1].a=accel(s.b.p-s.p[i^1].p);
clearLate(d,i);
return d;
}
V keeper(int i,int y,int x=330)const{
auto p=s.p[i];
int dx=x-p.p.x,dy=y-p.p.y;
V dv=V{clip(dx/2,-340,340),clip(dy/2,-300,300)}-p.v;
if(x<400&&p.p.x>850)dv.x=-340-p.v.x;
return dv.cap(40);
}
int oLimit()const{return opt.gate==5?6300:13000;}
Duo defend(){
if(opt.bendReact&&s.b.p.x<=2600&&s.b.v.len()>420&&
!s.ready(2)&&!s.ready(3)&&min(s.b.p.y,H-s.b.p.y)<2950){
Path z;z.trace(s.b,14);
if(z.goal<0){
Duo intercept;
for(int i=0;i<2;i++){
auto c=race(s.p[i],z,14,true);
if(c.t<100)intercept.u[i].a=c.a;
else intercept.u[i].a=accel(z.b[max(1,z.n-2)].p-drift(s.p[i],max(1,z.n-2)));
}
tag=5;return intercept;
}
}
if(opt.wallGuard){
Duo held;
for(int i=0;i<4;i++)curtain.history[i]=prev[i];
Options coverage=opt;adjust(t-epoch,coverage);
if(coverage.gapPlay>=2&&(left<opt.joinLimit||delta>0&&opt.joinProtect||
curtain.reach<opt.duoMinimum||opt.wallLead&&s.b.p.x<opt.wallLead))coverage.gapPlay=1;
if(curtain.plan(s,t,t-epoch,left,coverage,held)){tag=23;return held;}
}
if(opt.unlock && neutral.active(s,t)){
tag=17;
return neutral.plan(s,opt.unlock);
}
if(opt.wall>0&&Wall(s).active(s,660)){
tag=12;
return presswall::recover(s,left,opt.wall-1);
}
Options tactics=opt;
if(opt.earlyPress&&timing.opposed){
int before=left+t-epoch;
if(before>=opt.rushMin&&before<=opt.rushMax){
tactics.pressAge=opt.rushAt;
if(opt.earlyPress==2){tactics.stick=230;tactics.track=60;}
if(opt.earlyPress==3&&s.b.p.x<4300)tactics.pressAge=opt.pressAge;
if(opt.earlyPress==4&&t-epoch>opt.rushAt+9&&s.b.p.x<4800)tactics.pressAge=opt.pressAge;
}else if(before<=opt.defendUntil&&opt.earlyPress!=5){
tactics.hunt=0;tactics.pressAge=0;
}
}
bool chasing=hunt.active(s,t,t-epoch,left,delta,tactics);
bool assigned=opt.urgencyPress&&((left+t-epoch<=opt.limitTime)||(left<=opt.closeStop&&t-epoch>=opt.closeBegin));
if(opt.defendEarly&&t-epoch>=opt.defendEarly)assigned=true;
if(towardsWall==epoch&&t-epoch<opt.slideTime&&left>opt.closeStop&&left+t-epoch>opt.slideMin)assigned=false;
if(opt.closeRange>0&&left<=opt.closeRange){
assigned=true;chasing=false;
}
if(chasing&&(!assigned||!opt.closeHunt)){
tag=13;return hunt.respond(s,delta,left,tactics);
}
if(opt.defense==4||opt.defense==5){
bool regular=parked<6;
if(opt.defense==5 || assigned&&opt.closeHunt || (regular&&t-epoch<80)){
tag=9;
if(assigned)
return press::policy(s,prev,t-epoch,opt.endingStyle,delta,left,opt.urgencyPress);
return press::anticipate(s,prev,t-epoch,opt.style,opt.temperature,&pulse,left,delta);
}
}
Duo d;Path ball;ball.trace(s.b,32);
Chase c[4];
bool threat=s.ready(2)||s.ready(3);
for(int i=0;i<4;i++){
c[i]=race(s.p[i],ball,32,i<2);
if(s.ready(i))c[i]={0,{},s.b.p,0,true};
}
int ours=c[0].t<=c[1].t?0:1,them=c[2].t<=c[3].t?2:3;
int a=c[ours].t,b=c[them].t;
int back=1,front=0;
if(s.p[0].p.x+650<s.p[1].p.x)back=0,front=1;
int y=s.b.p.y;
bool touchline=min({y,H-y,s.b.p.x,W-s.b.p.x})<365;
bool cage=touchline&&dist(s.p[2].p,s.b.p)<860&&dist(s.p[3].p,s.b.p)<860;
bool slow=parked>=6||cage;
int bias=clip((y-C)/10,-210,210);
if(opt.defense==0||opt.defense==2){
int up=role;
if(s.p[0].p.y+780<s.p[1].p.y)up=0;
if(s.p[1].p.y+780<s.p[0].p.y)up=1;
role=up;
for(int i=0;i<2;i++)
d.u[i].a=keeper(i,C+(i==up?-554:554)+bias/3);
}else{
d.u[back].a=keeper(back,C+bias,450);
V p=b<26?c[them].dst:s.b.p;
int x=clip(p.x-2300,750,5500);
d.u[front].a=arrive(s.p[front],{x,clip(p.y,1500,6500)});
if(opt.defense==3)d.u[front].a=accel(p-s.p[front].p-s.p[front].v.scale(3));
}
if(slow&&opt.defense!=2){
int first=dist(s.p[0].p,s.b.p)<dist(s.p[1].p,s.b.p)?0:1;
V aimpos=ball.b[min(5,ball.n)].p;
d.u[first].a=accel(aimpos-s.p[first].p-s.p[first].v.scale(2.0));
d.u[first^1].a=keeper(first^1,C+bias,600);
if(cage||(parked>28&&s.b.p.x>4200)){
V away=s.b.p.x<400?V{1,0}:s.b.p.x>11600?V{-1,0}:V{0,y<C?1:-1};
V v=aimpos+away*420;
d.u[first^1].a=accel(v-s.p[first^1].p-s.p[first^1].v.scale(1.7));
}
tag=6;
}
if((a<=b&&a<100&&!threat)|| (ball.goal<0&&b>=ball.n)){
if(a<100)d.u[ours].a=c[ours].a;
if(c[ours^1].t<100&&ball.goal<0&&a>=ball.n-2)d.u[ours^1].a=c[ours^1].a;
tag=5;
}
if(a==100&&ball.goal<0&&b>=ball.n){
V p=ball.b[ball.n].p;
for(int i=0;i<2;i++)d.u[i].a=accel(p-drift(s.p[i],ball.n));
}
return d;
}
int patched=-1;
// Replan a threatened reception during the flight. Simulate the same
// simultaneous body contacts as the referee under several reactions.
bool collectBall(int age,Duo &result){
if(left<=opt.freeClock||!opt.repair||age<1||age>route.n+2||route.target<0||left<1)return false;
int n=route.n-age,actor=route.target,mate=actor^1;
bool aligned=age<route.n&&route.valid(s,age);
if(!aligned&&age>=route.n&&patched!=launch)return false;
if(aligned&&patched!=launch){
if(route.body>opt.bodyGate&&route.sure>100)return false;
int near=2000;
for(int j=1;j<=min(n,5);j++)for(int k=2;k<4;k++){
int d=dist(route.men[actor][age+j],project(drift(s.p[k],j)));
near=min(near,d-600-tab.radius[j]);
}
if(near>opt.contactPad)return false;
}
if(!aligned&&opt.repair==1&&patched!=launch)return false;
Path flight;flight.trace(s.b,16);
if(flight.goal<0||flight.goal>0&&flight.n<=4)return false;
int horizon=min({max(n+3,5),11,left,flight.n});
V rivals[5][2][12]{};
forecast();
int anchor=clip(n,1,horizon);
for(int m=0;m<5;m++)for(int k=0;k<2;k++){
Body man=s.p[k+2];
auto earliest=race(man,flight,horizon,true);
for(int j=1;j<=horizon;j++){
int t=min(horizon,max(j+1,anchor));
V x=flight.b[t].p;
V a{};
if(m==0)a=aim(man,opp[k].guess[min(DEPTH,j+2)],3);
if(m==1)a=accel(project(drift(s.p[actor],min(j+2,horizon)))-drift(man,3));
if(m==2)a=accel(x-drift(man,t-j+1));
if(m==3)a=j<=2?prev[k+2]:V{};
if(m==4)a=accel(flight.b[min(horizon,j+2)].p-drift(man,3));
if(j==1&&m<3)a=(opp[k].next[1]-man.p-man.v).cap(40);
if(m>1&&earliest.t<=horizon&&j<=earliest.t)a=earliest.a;
rivals[m][k][j]=a;travel(man,a);
}
}
V plan[2][12]{};
for(int i=0;i<2;i++)for(int j=1;j<=horizon;j++){
if(j<=n)plan[i][j]=route.a[i][age+j];
else plan[i][j]=accel(flight.b[horizon].p-drift(s.p[i],horizon));
}
if(aligned){
auto d=stayClear(route.cmd(age,0),age,0,opt);
plan[mate][1]=d.u[mate].a;
}
int trials=opt.repair>=3?5:4;
int best=-BIG,base=-BIG,top=0,cleanBase=0,saved=0;
int cmax=opt.repair>=3?131:83;
for(int c=0;c<cmax;c++){
if((c&7)==0&&Deadline::late(2940))break;
int key=c-1,aimAt=clip(n+(c>80?(c%4)-1:0),1,horizon);
V first=c==0?plan[actor][1]:c==1?aim(s.p[actor],flight.b[aimAt].p,aimAt):
c==2?accel(flight.b[aimAt].p-drift(s.p[actor],aimAt)):
tab.dirs[((c-3)%16)*3];
int length=c<3?horizon:(c-3)/16;
int total=0,low=BIG,clean=0;
for(int m=0;m<trials;m++){
Field h=s;int value=-3500;
for(int j=1;j<=horizon;j++){
Cmd cmds[4]{};
cmds[mate].a=plan[mate][j];
auto &r=h.p[actor];
if(!c)cmds[actor].a=plan[actor][j];
else if(j<=length+1)cmds[actor].a=first;
else if(length==1&&j<=n)cmds[actor].a=plan[actor][j];
else{
int at=max(j,aimAt);
auto point=flight.b[at].p;
if(length>=3)point=point+(r.p-point).unit(468);
cmds[actor].a=aim(r,point,at-j+1);
}
for(int k=0;k<2;k++)cmds[k+2].a=rivals[m][k][j];
int goal=step(h,cmds);
bool us=h.ready(0)||h.ready(1),foe=h.ready(2)||h.ready(3);
if(goal||us||foe){
if(goal){value=goal*15800;break;}
if(foe)value=us?30:-10000;
else{
int pad=min(dist(h.p[2].p,h.b.p),dist(h.p[3].p,h.b.p));
value=8900+clip((pad-600)/2,-100,750)+clip((h.b.p.x-7000)/8,-330,375)-j*31;
if(j<left)++clean;
}
break;
}
if(j==horizon){
int reach=min(dist(h.b.p,h.p[actor].p),dist(h.b.p,h.p[mate].p));
int away=min(dist(h.b.p,h.p[2].p),dist(h.b.p,h.p[3].p));
value=-2700+clip(away-reach,-2500,2500);
}
}
total+=value;low=min(low,value);
}
int score=total/trials+low*opt.downside/100+clean*340;
if(!c){
base=score;cleanBase=clean;
if(aligned&&clean==trials)return false;
}
if(score>best){
best=score;top=c;saved=clean;
result.u[actor].a=first;
result.u[mate].a=plan[mate][1];
}
}
if(aligned&&(!top||best<base+opt.repairGain||saved<cleanBase))return false;
if(!aligned&&best<-1900&&saved==0)return false;
patched=launch;return true;
}
Duo act(const soccer::Obs &o){
Deadline::begin();s=Field::read(o);left=o.left;t=o.t;delta=o.my_score-o.opp_score;tag=0;
bool fresh=kickoff();
if(fresh){
if(lastEpoch<0)natural=opt;
opt=natural;lastEpoch=t;decideTempo=s.p[0].p.x==5500;
epoch=t;side=s.p[0].p.x==5500;role=s.p[0].p.y<s.p[1].p.y?0:1;
launch=-100;parked=0;phase=0;
}
opt.goalDeficit=delta<0;
if(s.b.v.size()<sq(74)&&!fresh)++parked;else parked=0;
for(int i=0;i<4;i++)prev[i]=fresh?V{}:(s.p[i].p-old.p[i].p-old.p[i].v).cap(40);
if(!side&&t==epoch+1&&s.b.p.x>6000&&s.b.v.x>105&&s.b.v.x<420&&
abs(s.b.v.y)>170&&abs(s.b.v.y)<420&&s.p[2].v.x>0&&sign(s.b.v.y)*s.p[3].v.y>=opt.slidePower)
towardsWall=epoch;
if(!fresh){
chooseContinuation();
if(side&&shifted!=epoch){
if(s.ready(2)||s.ready(3))shifted=epoch;
else if(opt.enterAt&&left<=opt.enterAt&&left>opt.enterAt-36&&
left+t-epoch>=opt.enterSpan&&delta<=0&&delta>=-1&&(s.ready(0)||s.ready(1))){
shifted=epoch;
int off=s.ready(0)?1:0;
V p=s.p[off].p;
if(!opt.enterGate||min(dist(p,s.p[2].p),dist(p,s.p[3].p))<=opt.enterGate)
resetAttack(opt,pace,opt.enterMode);
}
}
}
watchRail(fresh);old=s;
if(side&&t-epoch<=12)memory.tick(s,t-epoch);
watchCenter(fresh);
pulse.read(s,t-epoch);
pace.tick(s,t,left,delta,fresh,opt);
timing.observe(s,fresh,t);
adjustScreen();
opening.tick(s,t-epoch,delta,left,opt);
if(opt.hold>=8&&fresh&&side)pace.armed=timing.keep(left,delta,opt);
if(fresh||s.ready(0)||s.ready(1))regain=-1;
if(fresh){flightUntil=commit=-1;link=0;}
if(s.ready(2)||s.ready(3))decideTempo=false;
if((opt.lockshot||keepShot)&&t<flightUntil){
Path z;z.trace(s.b,min(flightUntil-t,30));
if(z.goal==1&&!(s.ready(2)||s.ready(3)))return {};
flightUntil=-1;
}
if(s.ready(0)||s.ready(1)){
int i=s.ready(0)?0:1;
if(s.ready(2)||s.ready(3)){
tag=7;
auto b=s.b.p;
bool rail=min(b.y,H-b.y)<400&&min(b.x,W-b.x)>=opt.clashNear;
bool post=min(b.x,W-b.x)<400;
if(opt.endLine&&b.x<opt.endRange&&max(dist(b,s.p[2].p),dist(b,s.p[3].p))<opt.endPair)
return EndLine::decide(s,opt.endLine,opt.endWeight);
bool pair=max(dist(b,s.p[2].p),dist(b,s.p[3].p))<=max(500,opt.clashFar);
if(opt.clashFar==0||opt.clashFar>0&&pair){
int version=opt.fight;
if(opt.clashSide==2&&side)version=0;
if(opt.clashWall==1&&!rail)version=0;
if(opt.clashWall==2&&!post)version=0;
if(opt.clashWall==3&&(!rail&&!post))version=0;
if(version>=10)return Contest::option(s,version-10);
if(version)return Contest::option(s,Contest::choose(s,version,opt.clashDepth,opt.clashRisk));
}
return Contest::plain(s);
}
planTempo(i);
if(fresh)lastKickoff();
Duo quick;
if(nudge(i,fresh,quick))return quick;
bool paused=pace.stand>=0;
return attack(i,fresh||paused);
}
if(!s.ready(2)&&!s.ready(3)&&launch>=0&&t-launch<=route.n+2){
Duo corrected;
if(collectBall(t-launch,corrected)){tag=25;return corrected;}
}
if(route.valid(s,t-launch)&&!s.ready(2)&&!s.ready(3)){
tag=8;return stayClear(route.cmd(t-launch,0),t-launch,0,opt);
}
if(t-launch>0&&t-launch<=route.n){loses++;launch=-100;}
Duo block;
if(toBall(block)){tag=35;return block;}
if(baitShot(t-epoch,block)){tag=31;return block;}
if(contactSave.plan(s,t,opt.pushSave,block)){tag=30;return block;}
auto action=defend();
if(tag==9)shade(s,opt,left,action);
if(!side&&opt.sweepAt&&burst.act(s,t-epoch,t,left,delta,opt,action))tag=46;
if(opt.rescue&&Recovery::solve(s,prev,action,opt.rescue))tag=18;
return action;
}
};
soccer::Action output(const Cmd &a){return {a.a.x,a.a.y,a.k.x,a.k.y,0};}
}
#ifndef LOCAL_MATCH
int main(){
ios::sync_with_stdio(false);cin.tie(nullptr);
string line;
for(int i=0;i<7;i++)if(!getline(cin,line))return 0;
soccer::Obs o{};istringstream(line)>>o.idx;
tl::Team team;
while(cin>>o.t>>o.left>>o.my_score>>o.opp_score>>o.mate_msg>>o.bx>>o.by>>o.bvx>>o.bvy){
for(auto &p:o.pl)if(!(cin>>p.x>>p.y>>p.vx>>p.vy>>p.cd))return 0;
auto a=tl::output(team.act(o).u[o.idx]);
cout<<a.ax<<' '<<a.ay<<' '<<a.kx<<' '<<a.ky<<" 0\n"<<flush;
}
}
#endif
