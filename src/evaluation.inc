/// Describe a candidate at reception, including the interception and body-contact margins.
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
/// Adjust the route score using the four outputs of the general value model.
// @model valuation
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
/// The terminal model rates a pass when the next touches may decide the match.
// @model endNet
