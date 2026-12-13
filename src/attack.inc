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
    /// Short restarts use the original 15-to-31-step window when level or one goal down.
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
    /// Check obvious finishes first, then possession, ordinary shots, passes and finally an emergency clearance.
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
