    /// Move toward a goal-side anchor with braking. Re-evaluate the roles every step.
    V keeper(int i,int y,int x=330)const{
        auto p=s.p[i];
        int dx=x-p.p.x,dy=y-p.p.y;
        V dv=V{clip(dx/2,-340,340),clip(dy/2,-300,300)}-p.v;
        if(x<400&&p.p.x>850)dv.x=-340-p.v.x;
        return dv.cap(40);
    }
    int oLimit()const{return opt.gate==5?6300:13000;}
    /// Special-case urgent goal threats and board play before choosing chase, normal pressure or late coverage.
    Duo defend(){
        if(opt.bendReact&&s.b.p.x<=2600&&s.b.v.len()>420&&
            !s.ready(2)&&!s.ready(3)&&min(s.b.p.y,H-s.b.p.y)<2950){
            Path z;z.trace(s.b,14);
            if(z.goal<0){
                Duo intercept;
                for(int i=0;i<2;i++){
                    auto c=race(s.p[i],z,14,true);
                    if(c.t<100)intercept.u[i].a=c.a;
                    else intercept.u[i].a=accel(z.b[max(1,z.n-2)].p-drift(s.p[i],max(1,z.n-2)));
                }
                tag=5;return intercept;
            }
        }
        if(opt.wallGuard){
            Duo held;
            for(int i=0;i<4;i++)curtain.history[i]=prev[i];
            Options coverage=opt;adjust(t-epoch,coverage);
            if(coverage.gapPlay>=2&&(left<opt.joinLimit||delta>0&&opt.joinProtect||
                                          curtain.reach<opt.duoMinimum||opt.wallLead&&s.b.p.x<opt.wallLead))coverage.gapPlay=1;
            if(curtain.plan(s,t,t-epoch,left,coverage,held)){tag=23;return held;}
        }
        if(opt.unlock && neutral.active(s,t)){
            tag=17;
            return neutral.plan(s,opt.unlock);
        }
        if(opt.wall>0&&Wall(s).active(s,660)){
            tag=12;
            return presswall::recover(s,left,opt.wall-1);
        }
        Options tactics=opt;
        if(opt.earlyPress&&timing.opposed){
            int before=left+t-epoch;
            if(before>=opt.rushMin&&before<=opt.rushMax){
                tactics.pressAge=opt.rushAt;
                if(opt.earlyPress==2){tactics.stick=230;tactics.track=60;}
                if(opt.earlyPress==3&&s.b.p.x<4300)tactics.pressAge=opt.pressAge;
                if(opt.earlyPress==4&&t-epoch>opt.rushAt+9&&s.b.p.x<4800)tactics.pressAge=opt.pressAge;
            }else if(before<=opt.defendUntil&&opt.earlyPress!=5){
                tactics.hunt=0;tactics.pressAge=0;
            }
        }
        bool chasing=hunt.active(s,t,t-epoch,left,delta,tactics);
        bool assigned=opt.urgencyPress&&((left+t-epoch<=opt.limitTime)||(left<=opt.closeStop&&t-epoch>=opt.closeBegin));
        if(opt.defendEarly&&t-epoch>=opt.defendEarly)assigned=true;
        if(towardsWall==epoch&&t-epoch<opt.slideTime&&left>opt.closeStop&&left+t-epoch>opt.slideMin)assigned=false;
        if(opt.closeRange>0&&left<=opt.closeRange){
            assigned=true;chasing=false;
        }
        if(chasing&&(!assigned||!opt.closeHunt)){
            tag=13;return hunt.respond(s,delta,left,tactics);
        }
        if(opt.defense==4||opt.defense==5){
            bool regular=parked<6;
            if(opt.defense==5 || assigned&&opt.closeHunt || (regular&&t-epoch<80)){
                tag=9;
                if(assigned)
                    return press::policy(s,prev,t-epoch,opt.endingStyle,delta,left,opt.urgencyPress);
                return press::anticipate(s,prev,t-epoch,opt.style,opt.temperature,&pulse,left,delta);
            }
        }
        Duo d;Path ball;ball.trace(s.b,32);
        Chase c[4];
        bool threat=s.ready(2)||s.ready(3);
        for(int i=0;i<4;i++){
            c[i]=race(s.p[i],ball,32,i<2);
            if(s.ready(i))c[i]={0,{},s.b.p,0,true};
        }
        int ours=c[0].t<=c[1].t?0:1,them=c[2].t<=c[3].t?2:3;
        int a=c[ours].t,b=c[them].t;
        int back=1,front=0;
        if(s.p[0].p.x+650<s.p[1].p.x)back=0,front=1;
        int y=s.b.p.y;
        bool touchline=min({y,H-y,s.b.p.x,W-s.b.p.x})<365;
        bool cage=touchline&&dist(s.p[2].p,s.b.p)<860&&dist(s.p[3].p,s.b.p)<860;
        bool slow=parked>=6||cage;
        int bias=clip((y-C)/10,-210,210);
        if(opt.defense==0||opt.defense==2){
            int up=role;
            if(s.p[0].p.y+780<s.p[1].p.y)up=0;
            if(s.p[1].p.y+780<s.p[0].p.y)up=1;
            role=up;
            for(int i=0;i<2;i++)
                d.u[i].a=keeper(i,C+(i==up?-554:554)+bias/3);
        }else{
            d.u[back].a=keeper(back,C+bias,450);
            V p=b<26?c[them].dst:s.b.p;
            int x=clip(p.x-2300,750,5500);
            d.u[front].a=arrive(s.p[front],{x,clip(p.y,1500,6500)});
            if(opt.defense==3)d.u[front].a=accel(p-s.p[front].p-s.p[front].v.scale(3));
        }
        if(slow&&opt.defense!=2){
            int first=dist(s.p[0].p,s.b.p)<dist(s.p[1].p,s.b.p)?0:1;
            V aimpos=ball.b[min(5,ball.n)].p;
            d.u[first].a=accel(aimpos-s.p[first].p-s.p[first].v.scale(2.0));
            d.u[first^1].a=keeper(first^1,C+bias,600);
            if(cage||(parked>28&&s.b.p.x>4200)){
                V away=s.b.p.x<400?V{1,0}:s.b.p.x>11600?V{-1,0}:V{0,y<C?1:-1};
                V v=aimpos+away*420;
                d.u[first^1].a=accel(v-s.p[first^1].p-s.p[first^1].v.scale(1.7));
            }
            tag=6;
        }
        if((a<=b&&a<100&&!threat)|| (ball.goal<0&&b>=ball.n)){
            if(a<100)d.u[ours].a=c[ours].a;
            if(c[ours^1].t<100&&ball.goal<0&&a>=ball.n-2)d.u[ours^1].a=c[ours^1].a;
            tag=5;
        }
        if(a==100&&ball.goal<0&&b>=ball.n){
            V p=ball.b[ball.n].p;
            for(int i=0;i<2;i++)d.u[i].a=accel(p-drift(s.p[i],ball.n));
        }
        return d;
    }
    int patched=-1;
    /// The planned reception can fail even if the ball follows its expected trajectory.
    // Replan a threatened reception during the flight. Simulate the same
    // simultaneous body contacts as the referee under several reactions.
    bool collectBall(int age,Duo &result){
        if(left<=opt.freeClock||!opt.repair||age<1||age>route.n+2||route.target<0||left<1)return false;
        int n=route.n-age,actor=route.target,mate=actor^1;
        bool aligned=age<route.n&&route.valid(s,age);
        if(!aligned&&age>=route.n&&patched!=launch)return false;
        if(aligned&&patched!=launch){
            if(route.body>opt.bodyGate&&route.sure>100)return false;
            int near=2000;
            for(int j=1;j<=min(n,5);j++)for(int k=2;k<4;k++){
                    int d=dist(route.men[actor][age+j],project(drift(s.p[k],j)));
                    near=min(near,d-600-tab.radius[j]);
                }
            if(near>opt.contactPad)return false;
        }
        if(!aligned&&opt.repair==1&&patched!=launch)return false;
        Path flight;flight.trace(s.b,16);
        if(flight.goal<0||flight.goal>0&&flight.n<=4)return false;
        int horizon=min({max(n+3,5),11,left,flight.n});
        V rivals[5][2][12]{};
        forecast();
        int anchor=clip(n,1,horizon);
        for(int m=0;m<5;m++)for(int k=0;k<2;k++){
                Body man=s.p[k+2];
                auto earliest=race(man,flight,horizon,true);
                for(int j=1;j<=horizon;j++){
                    int t=min(horizon,max(j+1,anchor));
                    V x=flight.b[t].p;
                    V a{};
                    if(m==0)a=aim(man,opp[k].guess[min(DEPTH,j+2)],3);
                    if(m==1)a=accel(project(drift(s.p[actor],min(j+2,horizon)))-drift(man,3));
                    if(m==2)a=accel(x-drift(man,t-j+1));
                    if(m==3)a=j<=2?prev[k+2]:V{};
                    if(m==4)a=accel(flight.b[min(horizon,j+2)].p-drift(man,3));
                    if(j==1&&m<3)a=(opp[k].next[1]-man.p-man.v).cap(40);
                    if(m>1&&earliest.t<=horizon&&j<=earliest.t)a=earliest.a;
                    rivals[m][k][j]=a;travel(man,a);
                }
            }
        V plan[2][12]{};
        for(int i=0;i<2;i++)for(int j=1;j<=horizon;j++){
                if(j<=n)plan[i][j]=route.a[i][age+j];
                else plan[i][j]=accel(flight.b[horizon].p-drift(s.p[i],horizon));
            }
        if(aligned){
            auto d=stayClear(route.cmd(age,0),age,0,opt);
            plan[mate][1]=d.u[mate].a;
        }
        int trials=opt.repair>=3?5:4;
        int best=-BIG,base=-BIG,top=0,cleanBase=0,saved=0;
        int cmax=opt.repair>=3?131:83;
        for(int c=0;c<cmax;c++){
            if((c&7)==0&&Deadline::late(2940))break;
            int key=c-1,aimAt=clip(n+(c>80?(c%4)-1:0),1,horizon);
            V first=c==0?plan[actor][1]:c==1?aim(s.p[actor],flight.b[aimAt].p,aimAt):
                                            c==2?accel(flight.b[aimAt].p-drift(s.p[actor],aimAt)):
                                                       tab.dirs[((c-3)%16)*3];
            int length=c<3?horizon:(c-3)/16;
            int total=0,low=BIG,clean=0;
            for(int m=0;m<trials;m++){
                Field h=s;int value=-3500;
                for(int j=1;j<=horizon;j++){
                    Cmd cmds[4]{};
                    cmds[mate].a=plan[mate][j];
                    auto &r=h.p[actor];
                    if(!c)cmds[actor].a=plan[actor][j];
                    else if(j<=length+1)cmds[actor].a=first;
                    else if(length==1&&j<=n)cmds[actor].a=plan[actor][j];
                    else{
                        int at=max(j,aimAt);
                        auto point=flight.b[at].p;
                        if(length>=3)point=point+(r.p-point).unit(468);
                        cmds[actor].a=aim(r,point,at-j+1);
                    }
                    for(int k=0;k<2;k++)cmds[k+2].a=rivals[m][k][j];
                    int goal=step(h,cmds);
                    bool us=h.ready(0)||h.ready(1),foe=h.ready(2)||h.ready(3);
                    if(goal||us||foe){
                        if(goal){value=goal*15800;break;}
                        if(foe)value=us?30:-10000;
                        else{
                            int pad=min(dist(h.p[2].p,h.b.p),dist(h.p[3].p,h.b.p));
                            value=8900+clip((pad-600)/2,-100,750)+clip((h.b.p.x-7000)/8,-330,375)-j*31;
                            if(j<left)++clean;
                        }
                        break;
                    }
                    if(j==horizon){
                        int reach=min(dist(h.b.p,h.p[actor].p),dist(h.b.p,h.p[mate].p));
                        int away=min(dist(h.b.p,h.p[2].p),dist(h.b.p,h.p[3].p));
                        value=-2700+clip(away-reach,-2500,2500);
                    }
                }
                total+=value;low=min(low,value);
            }
            int score=total/trials+low*opt.downside/100+clean*340;
            if(!c){
                base=score;cleanBase=clean;
                if(aligned&&clean==trials)return false;
            }
            if(score>best){
                best=score;top=c;saved=clean;
                result.u[actor].a=first;
                result.u[mate].a=plan[mate][1];
            }
        }
        if(aligned&&(!top||best<base+opt.repairGain||saved<cleanBase))return false;
        if(!aligned&&best<-1900&&saved==0)return false;
        patched=launch;return true;
    }
