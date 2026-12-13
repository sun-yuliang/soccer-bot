    /// Backup plays for loose balls, rebounds and contested recoveries.
    // When no ordinary pass exists, allow a deliberate rebound off a player
    // or board. Score the next reachable touch after the first exact step.
    int regain=-1;
    bool toBall(Duo&d){
        if(t>regain||!opt.reclaim)return false;
        if(s.ready(2)||s.ready(3)){regain=-1;return false;}
        Path z;z.trace(s.b,min(18,left));
        if(z.goal<0)return false;
        Chase target;int k=-1;
        int rival=min(race(s.p[2],z,z.n,true).t,race(s.p[3],z,z.n,true).t);
        if(z.goal==1&&rival>=z.n)return false;
        for(int i=0;i<2;i++){
            auto &p=s.p[i];
            for(int n=max(1,p.cd);n<=min({z.n,target.t,rival+opt.skipRace});n++){
                V b=z.b[n].p;
                if(dist(project(drift(p,n)),b)>tab.radius[n]+525)continue;
                for(V a:{aim(p,b,n),accel(b-drift(p,n)),accel(b-p.p)}){
                    Body u=p;bool good=true;
                    for(int j=1;j<=n;j++){
                        travel(u,a);
                        if(j<n&&(u.p-z.b[j].p).size()<202500){good=false;break;}
                    }
                    int slack=500-dist(b,u.p);
                    if(good&&slack>=0&&(target.t>n||slack>target.slack)){
                        target={n,a,b,slack,true};k=i;
                    }
                }
            }
        }
        if(k<0)return false;
        d.u[k].a=target.a;
        auto &m=s.p[k^1];V b=target.dst;int sy=b.y<C?1:-1;
        V outlet=project(b+V{1280,sy*1830});
        if(dist(m.p,b)<2380)outlet=project(b+V{-1300,sy*1660});
        if(opt.reclaim>=2)outlet=project(b+V{-2400,sy*1030});
        d.u[k^1].a=accel(outlet-drift(m,6));
        return true;
    }
    int looseValue(const Duo &d,int who,int scenario)const{
        Cmd c[4]={d.u[0],d.u[1]};
        for(int i=2;i<4;i++){
            auto &p=s.p[i];
            if(scenario==0)c[i].a=(opp[i-2].next[1]-p.p-p.v).cap(40);
            if(scenario==1)c[i].a=accel(s.b.p-p.p-p.v);
            if(scenario==2)c[i].a=accel(s.b.p+d.u[who].k-p.p-p.v);
            if(scenario==3)c[i].a=prev[i];
            if(scenario==4)c[i].a=accel(V{W-340,C}-p.p-p.v);
        }
        Field f=s;
        int goal=step(f,c);
        if(goal)return goal*32000;
        bool have=f.ready(0)||f.ready(1),theirs=f.ready(2)||f.ready(3);
        if(theirs)return have?-3800:-29000;
        if(have)return 11000+f.b.p.x/2;
        int horizon=min(left-1,19);
        int hit[4]={99,99,99,99};
        int margin=3000;
        for(int n=1;n<=horizon;n++){
            auto &ball=f.b;
            ball.p=ball.p+ball.v;
            bool line=(ball.p.x>W||ball.p.x<0)&&mouth(ball.p.y);
            for(int j=0;j<4;j++){
                Body &p=f.p[j];
                travel(p,{});
                int radius=(p.cd||line)?449:500;
                int room=dist(p.p,ball.p)-radius-tab.radius[n];
                if(room<=0&&hit[j]==99){
                    if(j>=2||!p.cd||!opt.assist)hit[j]=n;
                    else if(opt.assist>=3&&dist(p.p,ball.p)<450)return -opt.bumpCost;
                }
                if(j>=2&&room>0&&room<opt.scramblePad&&opt.assist>=2&&hit[j]==99)hit[j]=n;
                if(j>=2)margin=min(margin,room);
            }
            V oldSpot=ball.p;
            goal=finish(ball);
            if(oldSpot!=ball.p&&!goal){
                for(int j=0;j<4;j++){
                    int room=dist(f.p[j].p,ball.p)-500-tab.radius[n];
                    if(room<=0&&hit[j]==99&&(j>=2||!f.p[j].cd))hit[j]=n;
                    if(j>=2)margin=min(margin,room);
                }
            }
            int ours=min(hit[0],hit[1]),foe=min(hit[2],hit[3]);
            if(goal>0&&foe==99&&ours==99)return 26000+min(1900,margin)-45*n;
            if(goal<0&&ours>=n)return -31000;
            if(ours<=n||foe<=n){
                int x=clip(ball.p.x,0,W);
                int forward=x-s.b.p.x;
                if(foe<ours)return -13700+x/2+clip(forward/3,-1000,1000)+n*60;
                if(foe==ours)return -5100+x/2-n*90;
                int y=abs(ball.p.y-C);
                int speed=clip(int(ball.v.len()),0,1250);
                int charge=0,space=6000;
                for(int j=0;j<2;j++){
                    if(hit[j]==ours&&f.p[j].cd==0)charge=1;
                    for(int k=2;k<4;k++)if(hit[j]==ours)space=min(space,dist(f.p[j].p,f.p[k].p));
                }
                int price=charge?2400:-1300;
                return 3500+price+min(900,margin)*5+min(space,2000)+x/4-2*max(0,y-3050)-n*120-speed/3;
            }
        }
        return -2900;
    }
    // Search through cooldown contacts instead of assuming the ball will keep its velocity.
    /// Include acceleration and collisions during the ticks when a recent kicker cannot kick again.
    bool retrieve(int who,Duo&out){
        if(!opt.recoverPlan||left<=opt.recoverClock||Deadline::late(2930))return false;
        int mate=1-who;
        int span=min({left-1,opt.recoverSteps,12});
        Route best;int top=-BIG;
        V ball=s.b.p;
        V projected[2][14];
        for(int k=0;k<2;k++){
            auto p=s.p[2+k];
            for(int j=1;j<=span;j++){travel(p,{});projected[k][j]=p.p;}
        }
        int gdir=ball.y<C?1:-1;
        int speed[]={800,260,91,517,137,696,385,42,224,630,152,343};
        for(int k=0;k<opt.recoverTry;k++){
            if(k==1352&&best.n)break;
            if(!(k&15)&&Deadline::late(3430))break;
            int ds=k%48,row=k/48;
            V kick=tab.dirs[(k*19+row*7)%48].unit(speed[(row+ds)%12]);
            if(k%23==0)kick={};
            if(k%21==0)kick=tab.pass(clip(3+row%8,3,10),drift(s.p[mate],4)-ball).cap(800);
            V accel0=tab.dirs[(k*7+row*13)%48];
            int slot=row%5;
            int close=clip(2+(k%7),2,8);
            Field f=s;
            int clearance=2300,body=1800;int role=-1,until=0;
            V line[2][14],men[2][14],path[14];
            for(int j=1;j<=span;j++){
                Cmd c[4]{};
                if(j==1)c[who].k=kick;
                V point=project(f.b.p+(j==1&&kick.size()?kick:f.b.v)*min(4,close));
                c[mate].a=accel(point-drift(f.p[mate],close));
                if(slot==1)c[mate].a=accel(f.b.p-drift(f.p[mate],2));
                if(slot==2)c[mate].a=accel(V{clip(ball.x-1900,2500,8600),C+1450*gdir}-drift(f.p[mate],6));
                if(j<=min(5,2+row%6))c[who].a=accel0;
                else c[who].a=accel(point-drift(f.p[who],max(1,7-j)));
                if(slot==3&&j<=3)c[who].a=accel(point-drift(f.p[who],4));
                if(slot==4&&j<=4)c[who].a=accel(f.p[who].p-point);
                if(j==1)for(int i=2;i<4;i++)c[i].a=prev[i].scale(.58).cap(40);
                if(step(f,c)||f.ready(2)||f.ready(3))break;
                int radius=tab.radius[j]*opt.recoverRisk/100;
                for(int i=0;i<2;i++){
                    line[i][j]=c[i].a;men[i][j]=f.p[i].p;
                    clearance=min(clearance,dist(f.b.p,projected[i][j])-500-radius);
                    body=min(body,dist(f.p[who].p,projected[i][j])-600-radius);
                }
                path[j]=f.b.p;
                if(clearance<opt.recoverGap)break;
                if(f.ready(who)||f.ready(mate)){
                    role=f.ready(mate)?mate:who;
                    until=j;break;
                }
            }
            if(role<0||body<opt.recoverBody)continue;
            int y=abs(f.b.p.y-C);
            int cover=1700;
            for(int j=1;j<=until;j++)for(int i=0;i<2;i++)cover=min(cover,dist(men[role][j],projected[i][j])-600-tab.radius[j]);
            int space=clip(min(dist(f.p[2].p,f.b.p),dist(f.p[3].p,f.b.p)),500,3300);
            int score=clip(clearance,-430,510)*7+2*clip(cover,-850,460)+space+f.b.p.x/5
            -3*max(0,y-3100)-until*61+(role==mate?240:0);
            if(score<=top||score<opt.recoverFloor)continue;
            top=score;best.kick=kick;best.n=until;best.target=role;best.sure=clearance;
            best.body=cover;best.at=f.b.p;best.safe=clearance;best.merit=score;
            for(int h=1;h<=until;h++){
                best.ball[h]=path[h];
                for(int i=0;i<2;i++){best.a[i][h]=line[i][h];best.men[i][h]=men[i][h];}
            }
        }
        if(!best.n)return false;
        regain=t+opt.scrambleAge;
        out=start(who,best,43);
        return true;
    }

    bool scramble(int who,Duo &out,const Route* saved=nullptr){
        if(retrieve(who,out))return true;
        // A clear pass with a small risk of body contact beats a blind loose ball.
        if(opt.softExit&&saved&&saved->n&&saved->sure>=0&&saved->body>=-300)return false;
        if(Deadline::late(3560)||left<=10)return false;
        struct Option {Duo d;int value=-BIG;};
        Option choices[64]{};
        int mate=who^1;
        for(int k=0;k<1376;k++){
            if((k&15)==0&&Deadline::late(4030))break;
            int step=(k/96)%4;
            double power=step==0?800.:step==1?365.:step==2?70.:625.;
            int turn=(k*37)%96;
            V u=tab.dirs[turn/2];
            if(turn&1)u=u+tab.dirs[(turn/2+1)%48];
            Duo z;
            z.u[who].k=u.unit(power);
            if(k<96&&k%2==0)z.u[who].k={};
            else if(k<192&&k%3==0)z.u[who].k=(s.p[mate].p+s.p[mate].v-s.b.p).cap(800);
            int move=k/384;
            for(int j=0;j<2;j++){
                auto &a=s.p[j];
                V x=z.u[who].k;
                if(!move)z.u[j].a=accel(s.b.p+x-a.p-a.v);
                if(move==1)z.u[j].a=accel(a.p-s.b.p-x-a.v);
                if(move==2)z.u[j].a=tab.dirs[(k*13+19*j)%48];
                if(move==3)z.u[j].a=accel(V{W,C}-a.p-a.v.scale(4));
            }
            int value=looseValue(z,who,0);
            if(value<=-13500)continue;
            int idx=(turn/6)*4+step;
            if(value>choices[idx].value)choices[idx]={z,value};
        }
        sort(begin(choices),end(choices),[](auto &u,auto &v){return u.value>v.value;});
        int top=-BIG;
        for(auto &q:choices){
            if(q.value<=-BIG||Deadline::late(4500))break;
            int low=q.value,sum=q.value;
            for(int j=1;j<=5;j++){
                int v=looseValue(q.d,who,j);
                sum+=v;low=min(low,v);
            }
            int val=sum/6+low*2/3;
            if(low< -20000)val-=6800;
            if(val>top){top=val;out=q.d;}
        }
        // Before committing to an unsafe return, check if it immediately gifts the ball away.
        if(top<opt.escapeFloor&&saved&&saved->n&&saved->sure<0&&opt.blockPass){
            bool danger=false;
            Duo d=saved->cmd(0,who);
            for(int mode=0;mode<3;mode++){
                Field f=s;Cmd c[4]={d.u[0],d.u[1]};
                for(int k=2;k<4;k++){
                    auto &p=s.p[k];
                    if(mode==1)c[k].a=prev[k];
                    if(mode==2)c[k].a=accel(s.b.p+d.u[who].k-p.p-p.v);
                }
                if(!step(f,c)&&(f.ready(2)||f.ready(3))&&!f.ready(0)&&!f.ready(1))danger=true;
            }
            bool playLoose=top>=opt.exitValue&&danger;
            if(playLoose&&(opt.blockPass==1||opt.blockPass==3||
                              opt.blockPass==4&&delta>=0&&left<=61))top=opt.escapeFloor;
            else if(opt.blockPass>=2&&!Deadline::late(2840)){
                auto oldOpt=opt;
                opt.recoverGap=-275;opt.recoverBody=-640;opt.recoverRisk=73;
                opt.recoverFloor=-2050;opt.recoverTry=1450;
                bool won=retrieve(who,out);
                opt=oldOpt;
                if(won)return true;
                if(playLoose)top=opt.escapeFloor;
            }
        }
        if(top<opt.escapeFloor)return false;
        regain=t+opt.scrambleAge;
        tag=27;return true;
    }
