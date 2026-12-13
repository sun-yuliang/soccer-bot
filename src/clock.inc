/// Treat the remaining number of steps as a resource when deciding whether to keep possession.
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
/// Measure possession lengths across restarts to estimate the time needed for another attack.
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
/// Only chase when the ball and the current clock allow pressure without losing cover.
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
/// Test banked shots against the ball path after reflection.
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
