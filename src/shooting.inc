/// Trace a free ball first. Reach tests and contact checks add players back into the picture.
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
/// A goal terminates the flight. The sign is relative to our attacking direction.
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
/// Two defenders can push one another into a passing lane. Compare their extended reach with the free path.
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
/// Enumerate integer velocities and score the narrowest clearance on the way to the goal.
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
