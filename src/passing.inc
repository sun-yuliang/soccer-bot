/// A route includes both runners and the ball. A changed ball or receiver position invalidates it.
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
/// Release defaults. Match-local copies can change after kickoff or a change of pace.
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
/// Keep a candidate per receiver and pitch cell, so many similar kicks cannot crowd out another lane.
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
        /// Two receivers times eight columns times nine rows give 144 route slots.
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
    /// Bound the flight by time left, then test self-passes, passes to the other runner and banked paths.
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
