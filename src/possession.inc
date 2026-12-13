    /// Once a pass has been chosen, both players run their part of the same plan.
    // If the passer can be pushed into a return ball, check a short set of
    // alternative runs. Keep the receiver's instructions and the kick fixed.
    Duo stayClear(Duo move,int offset,int who,const Options &o){
        if(!o.evade||route.target<0||route.n-offset<=1)return move;
        int runner=1-route.target;
        int steps=min(route.n-offset,6);
        auto p=s.p[runner];
        bool press=dist(p.p,route.men[runner][max(0,offset)])>40&&offset>0;
        bool risk=false;
        for(int j=1;j<=steps;j++){
            travel(p,route.a[runner][offset+j]);
            for(int k=2;k<4;k++){
                if(dist(p.p,drift(s.p[k],j))<668+tab.radius[j])press=true;
            }
            if(press&&dist(route.ball[offset+j],p.p)<min(1300,480+tab.radius[j]+j*56))risk=true;
        }
        if(!risk||Deadline::late(3870))return move;
        int top=-BIG;V best=move.u[runner].a;
        for(int it=-1;it<16;it++){
            if(it>=0&&Deadline::late(4000))break;
            V dir=it<0?move.u[runner].a:tab.dirs[it*3];
            int low=BIG,sum=0;
            for(int model=0;model<5;model++){
                Field h=s;
                int value=2000,pad=500,margin=300;
                for(int j=1;j<=steps;j++){
                    Cmd c[4]{};
                    c[runner].a=it<0||j>3?route.a[runner][offset+j]:dir;
                    c[1-runner].a=route.a[1-runner][offset+j];
                    if(j==1)c[who].k=move.u[who].k;
                    for(int k=2;k<4;k++){
                        auto &f=h.p[k];
                        c[k].a=model==0?prev[k].scale(.63):model==1?V{}:model==2?accel(h.b.p-drift(f,3)):
                                                               model==3?accel(drift(h.p[runner],3)-drift(f,3)):accel(route.ball[offset+steps]-drift(f,steps+1-j));
                    }
                    int result=step(h,c);
                    if(result||h.b.p!=route.ball[offset+j]||h.p[1-runner].p!=route.men[1-runner][offset+j]){
                        value=-1600+50*j;break;
                    }
                    pad=min(pad,dist(h.b.p,h.p[runner].p)-450);
                    for(int k=2;k<4;k++)margin=min(margin,dist(h.p[k].p,h.p[runner].p)-600);
                }
                value+=clip(pad,0,140)+clip(margin,0,145)/5;
                low=min(low,value);sum+=value;
            }
            int merit=low*2+sum-(it>=0?o.dodgeCost:0);
            if(merit>top){top=merit;best=dir;}
            if(it<0&&low>=2055)break;
        }
        move.u[runner].a=best;
        return move;
    }
    Duo start(int owner,const Route &p,int kind){
        route=p;launch=t;tag=kind;passes++;
        return stayClear(p.cmd(0,owner),0,owner,opt);
    }
    /// For a wide return, choose the vertical kick first and solve the horizontal speed for the target tick.
    Route restart(){
        Route res;
        int bait=opening.pick?opening.pick:opt.bait;
        int pref=sign(s.p[1].p.y-C);
        if(!pref)pref=1;
        for(int wing:{pref,-pref}){
            int dir=wing;
            Track back,lead;
            lead.start(s.p[0]);
            for(int i=1;i<=14;i++){
                auto p=lead.q[i-1];
                V a=i<=6?V{23,-dir*33}:V{40,-dir*5};
                if(abs(p.p.y-C)>1760)a={34,dir*22};
                if(bait==6)a=i<=5?V{40,0}:V{10,-dir*39};
                lead.add(i,a);
            }
            for(int angle:{0,6,10,14,18,22,26}){
                V a{int(sqrt(1680.-angle*angle)),dir*angle};back.start(s.p[1]);
                for(int i=1;i<=14;i++)back.add(i,a);
                if(Deadline::late(3400)&&res.n)return res;
                for(int ky=708;ky<=788;ky+=4){
                    Body b=s.b;b.v={0,ky*dir};
                    V path[15];
                    for(int i=1;i<=14;i++){
                        b.p=b.p+b.v;finish(b);path[i]=b.p;
                        if(i<10)continue;
                        auto q=back.q[i];V target=q.p;
                        if(abs(b.p.y-target.y)>440)continue;
                        for(int dx:{225,382,460}){
                            int kx=tab.inverse(i,target.x+dx-6000);
                            if(kx*kx+ky*ky>=641601)continue;
                            V at{6000-tab.advance[i][-kx],b.p.y};
                            if((at-target).size()>249900)continue;
                            int gap=dist(at,opp[0].free[i])-tab.radius[i];
                            double val=-270*abs(i-11)+.32*dx+.22*gap-abs(abs(at.y-C)-1180)*.57-abs(14-angle)*(12+opt.orient*30)+.6*ky;
                            if(val<=res.merit)continue;
                            bool good=true;
                            for(int j=1;j<i;j++){
                                V pt{6000-tab.advance[j][-kx],path[j].y};
                                if((pt-back.q[j].p).size()<202500||(pt-lead.q[j].p).size()<202500){good=false;break;}
                            }
                            if(!good)continue;
                            res.kick={kx,dir*ky};res.n=i;res.target=1;res.merit=val;
                            for(int j=1;j<=i;j++){
                                res.ball[j]={6000-tab.advance[j][-kx],path[j].y};
                                res.a[0][j]=lead.a[j];res.a[1][j]=back.a[j];
                                res.men[0][j]=lead.q[j].p;res.men[1][j]=back.q[j].p;
                            }
                        }
                    }
                }
            }
        }
        return res;
    }
    Duo shoot(int owner,Finish shot){
        Duo d;
        d.u[owner].k=shot.k;
        shots++;tag=3;flightUntil=t+shot.t;
        keepShot=opt.contactShot&&shot.worst>=9||opt.protectFlight&&(left<=opt.closing||opt.protectFlight>=2)&&shot.worst>=14;
        return d;
    }
    /// Test whether a pass gives up a finish or lets the passer deflect the return ball.
    // A return pass gives up an open angle. Prefer a controllable touch
    // on the same side of the pitch with a verified shot at the next touch.
    // A passer being hit can redirect their own bank pass. Moving without
    // contact is not a sufficient guarantee for the ball on its return.
    bool endDanger(const Route &r,int who,Finish shot)const{
        if(!opt.secure||delta>0||shot.t>left||shot.worst<32||r.at.x+830>=s.b.p.x)return false;
        int lead=left-shot.t;
        if(lead<10)return true;
        bool veryLate=delta<0&&left<opt.protectTime;
        if(veryLate&&shot.worst>=180&&min(r.sure,r.body)<opt.releasePad)return true;
        int off=1-r.target;
        int near=10000;
        for(int h=1;h<=min(7,r.n);h++){
            for(int j=0;j<2;j++){
                near=min(near,dist(opp[j].free[h],r.men[off][h])-600-tab.radius[h]);
            }
            if(near<55&&dist(r.men[off][h],r.ball[h])<opt.bankGap)return true;
        }
        if(opt.secure>=2&&near<0&&r.sure<145&&shot.worst>190)return true;
        if(opt.secure>=3&&r.sure<215&&s.b.p.x-r.at.x>2120&&shot.worst>240)return true;
        return false;
    }
    // Detect an empty goal independently of the intended pass.
    bool withdrawn(const Finish &shot,const Route &p)const{
        if(!opt.abandon||left<opt.openMin||left>opt.openMax||delta>0||shot.t>left||shot.t>=99)return false;
        bool retreat=p.at.x+opt.backStep<s.b.p.x;
        if(opt.offSide==1&&!delta||opt.offSide==2&&delta<0)return false;
        int nearest=15000;
        for(int j=2;j<4;j++)nearest=min(nearest,dist(s.p[j].p,{W,clip(s.p[j].p.y,3000,5000)}));
        bool vacant=nearest>=opt.farPost;
        bool clean=shot.worst>=opt.freeRisk;
        if(opt.abandon==1)return retreat&&clean&&vacant;
        if(opt.abandon==2)return retreat&&(clean||vacant&&shot.worst>=80);
        if(opt.abandon==3)return clean&&vacant&&(retreat||shot.t<=opt.instant);
        if(opt.abandon==4)return clean&&(shot.t<=opt.instant||vacant);
        if(opt.abandon==5)return clean&&(retreat||min(p.body,p.sure)<175);
        if(opt.abandon==6)return shot.worst>=64&&vacant;
        if(opt.abandon==7)return clean&&shot.t<=opt.instant;
        return false;
    }
    // A tackle may speed up the nearer defender. Recheck the pass against
    // both paths whenever they can collide before the receiver's touch.
    bool crossing(const Route &p)const{
        if(!opt.checkRelay||left<29||!p.n||p.sure>620||Deadline::late(3210))return false;
        int h=min(9,p.n);
        Relay zone;
        zone.generate(s,opp,h,opt.checkRelay);
        if(!zone.active)return false;
        for(int j=2;j<=h;j++)for(int k=0;k<2;k++){
                auto &z=zone.zone[k][j];
                if(z.extended&&z.gap(p.ball[j])<500+opt.contactCut)return true;
            }
        return false;
    }
    /// Before retreating, see whether the current shot or a short touch would preserve a useful angle.
    bool doorway(PlanSearch &control,Route &p,Finish &shot){
        if(!opt.keepAngle||delta>0||!p.n||Deadline::late(2970))return false;
        bool retreat=p.at.x+opt.backStep<s.b.p.x;
        int m=opt.keepAngle;
        if(!retreat&&m!=4&&m!=5&&m!=6&&m!=10)return false;
        if(s.b.p.x<5350||left<9)return false;
        if(max(s.p[2].p.x,s.p[3].p.x)>10200&&left>75&&s.b.p.x<8800)return false;
        GoalSearch now{s,opp,left};
        now.crossGuard=opt.contactLine;
        shot=now.run(false,1,opt.cover,opt.lineStyle);
        if(withdrawn(shot,p))return true;
        if(shot.t>=99||shot.t>left||shot.worst<opt.freeLine)return false;
        int spare=left-shot.t;
        if(spare<10)return true;
        if(m==3&&delta<0&&spare<15)return true;
        int width=clip(min({p.sure,p.body,790}),0,790);
        const Route *choice=nullptr;
        double score=-1e9;
        int sought=0;
        Route *possible[PlanSearch::SLOTS];int count=0;
        for(auto &v:control.pool){
            if(!v.n||v.at.x+430<s.b.p.x||v.n+2>left||min(v.sure,v.body)<max(75,width/4))continue;
            if(v.at.x>11340||min(v.at.y,H-v.at.y)<520)continue;
            possible[count++]=&v;
        }
        partial_sort(possible,possible+min(count,12),possible+count,[](auto a,auto b){return a->merit>b->merit;});
        for(int j=0;j<min(count,12);j++){
            if(Deadline::late(3770))break;
            auto &v=*possible[j];
            int worst=4096,room=4000;
            for(int kind:{0,4}){
                Future f;
                if(!f.build(s,opp,v,control.owner,kind,1)){worst=-BIG;break;}
                Opp pred[2];
                for(int k=0;k<2;k++){
                    pred[k].build(f.h.p[2+k],{});
                    room=min(room,dist(f.h.p[2+k].p,v.at));
                }
                GoalSearch test{f.h,pred,left-v.n};
                auto next=test.run(false,0,0,1);
                if(next.t>=99||next.t+v.n>left){worst=-BIG;break;}
                worst=min(worst,next.worst);
                if(worst<20)break;
            }
            if(worst<20)continue;
            ++sought;
            double merit=.3*v.merit+1.4*min(800,v.sure)+1.1*min(v.body,650)
            +1.3*min(600,worst)+.37*min(2400,room)-.42*abs(v.at.x-8860);
            if(m==2||m==5)merit+=50*v.n;
            if(m==6||m==7)merit-=.74*abs(v.at.x-s.b.p.x);
            if(merit>score){score=merit;choice=&v;}
        }
        if(choice){
            if(retreat||m==4||m==5||m==6||width<350)p=*choice;
            return false;
        }
        if(endDanger(p,control.owner,shot))return true;
        if(m==8||m==4)return retreat&&width<300&&left<=80;
        if(m==9)return retreat&&width<360&&spare<19;
        if(m==10)return retreat&&delta<0&&width<270&&spare<35;
        return false;
    }
    int lastPause=-10,pauses=0;
    bool layoff(int owner,Duo &out){
        if(!opt.layoff||left<=max(4,opt.freeClock)||Deadline::late(3500))return false;
        if(t-lastPause>2)pauses=0;
        if(pauses>=3)return false;
        int best=-BIG;
        V home{W,C};
        for(int k=0;k<36;k++){
            if((k%4)==0&&Deadline::late(4050))break;
            Cmd c[4]{};
            for(int i=0;i<2;i++){
                auto &p=s.p[i];V d=s.b.p-p.p;
                if(k<4)c[i].a=k==0?V{}:k==1?accel(-p.v):k==2?accel(d-p.v):accel(home-p.p);
                else c[i].a=tab.dirs[((k-4)*3+i*int((k-4)/8+1)*9)%48];
            }
            for(int j=0;j<12;j++){
                c[owner].k={};
                if(j>0){
                    if(s.p[1-owner].cd>1)continue;
                    auto &mate=s.p[1-owner];
                    V target=mate.p+mate.v+c[1-owner].a;
                    V kick=target+tab.dirs[(j*4)%48].scale(11.7)-s.b.p;
                    if(!kick.size()||kick.size()>641600)continue;
                    c[owner].k=kick;
                }
                Field v=s;
                if(step(v,c)||v.ready(2)||v.ready(3))continue;
                if(!v.ready(0)&&!v.ready(1))continue;
                int pad=4000,bumpGap=4000;
                for(int m=2;m<4;m++){
                    pad=min(pad,dist(s.p[m].p+s.p[m].v,v.b.p)-541);
                    for(int p=0;p<2;p++)
                        bumpGap=min(bumpGap,dist(s.p[m].p+s.p[m].v,v.p[p].p)-655);
                }
                if(pad<30||bumpGap<0||v.b.p.x<510&&abs(v.b.p.y-C)<1220)continue;
                int score=min(pad,800)+min(bumpGap,550)-abs(v.b.p.x-10300)/4
                +min(1200,dist(v.p[0].p,v.p[1].p))/4+(j?0:230);
                if(v.ready(0)&&v.ready(1))score+=90;
                if(score>best){best=score;out.u[0]=c[0];out.u[1]=c[1];}
            }
        }
        if(best==-BIG)return false;
        lastPause=t;++pauses;tag=26;return true;
    }
