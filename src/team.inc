/// One Team instance lives for a match in each process. Its methods continue in the following fragments.
struct Team {
    int shifted=-1;
    /// Keep the default action unless a different plan beats its raw score by the configured margin.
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
    /// A successful continuation override consumes the decision before this fallback can run.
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
