/// The continuation model may replace the default plan only when the predicted gain clears a margin.
// @model decisionNet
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
/// Check simultaneous contacts and possible changes to a shot before trusting an interception.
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
/// Resolve a contested ball at our own end line separately from ordinary sideline contests.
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
/// Time the approach to a moving pair by the wall. Leave the other player available for cover.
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
/// Evaluate direct and banked shots against the remaining goalkeeper coverage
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
