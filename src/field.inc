/// One translation unit. The referee mirrors the right team so both sides attack toward increasing x.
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
/// Linux uses per-thread CPU time. Windows uses a monotonic clock. Only optional search is cut short.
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
/// Place our players in jersey order regardless of the observing process. The opponents already arrive in order.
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
/// Precompute drag, reach and the inverse ball displacement table used to aim at an integer tick.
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
