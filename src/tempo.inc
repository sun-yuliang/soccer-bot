/// Encode the first reception after our kickoff. A chosen plan changes subsequent search parameters.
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
/// The first network ranks possession plans. The second rates 20 short-clock restarts with two outputs each.
// @model tempoNet
// @model sprintNet
