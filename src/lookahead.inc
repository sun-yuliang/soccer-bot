/// Replay selected receptions against different defender responses. Include the weakest result in the score.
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
/// Encode the projected receiver, shooting lane and goal coverage for the last few touches.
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
        /// The mean rewards useful continuations. The worst case discourages fragile routes.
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
