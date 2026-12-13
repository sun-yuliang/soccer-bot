    /// Classify who can kick now. Otherwise try a reception repair, the saved route and defensive fallbacks in order.
    Duo act(const soccer::Obs &o){
        Deadline::begin();s=Field::read(o);left=o.left;t=o.t;delta=o.my_score-o.opp_score;tag=0;
        bool fresh=kickoff();
        if(fresh){
            if(lastEpoch<0)natural=opt;
            opt=natural;lastEpoch=t;decideTempo=s.p[0].p.x==5500;
            epoch=t;side=s.p[0].p.x==5500;role=s.p[0].p.y<s.p[1].p.y?0:1;
            launch=-100;parked=0;phase=0;
        }
        opt.goalDeficit=delta<0;
        if(s.b.v.size()<sq(74)&&!fresh)++parked;else parked=0;
        for(int i=0;i<4;i++)prev[i]=fresh?V{}:(s.p[i].p-old.p[i].p-old.p[i].v).cap(40);
        if(!side&&t==epoch+1&&s.b.p.x>6000&&s.b.v.x>105&&s.b.v.x<420&&
            abs(s.b.v.y)>170&&abs(s.b.v.y)<420&&s.p[2].v.x>0&&sign(s.b.v.y)*s.p[3].v.y>=opt.slidePower)
            towardsWall=epoch;
        if(!fresh){
            chooseContinuation();
            if(side&&shifted!=epoch){
                if(s.ready(2)||s.ready(3))shifted=epoch;
                else if(opt.enterAt&&left<=opt.enterAt&&left>opt.enterAt-36&&
                         left+t-epoch>=opt.enterSpan&&delta<=0&&delta>=-1&&(s.ready(0)||s.ready(1))){
                    shifted=epoch;
                    int off=s.ready(0)?1:0;
                    V p=s.p[off].p;
                    if(!opt.enterGate||min(dist(p,s.p[2].p),dist(p,s.p[3].p))<=opt.enterGate)
                        resetAttack(opt,pace,opt.enterMode);
                }
            }
        }
        watchRail(fresh);old=s;
        if(side&&t-epoch<=12)memory.tick(s,t-epoch);
        watchCenter(fresh);
        pulse.read(s,t-epoch);
        pace.tick(s,t,left,delta,fresh,opt);
        timing.observe(s,fresh,t);
        adjustScreen();
        opening.tick(s,t-epoch,delta,left,opt);
        if(opt.hold>=8&&fresh&&side)pace.armed=timing.keep(left,delta,opt);
        if(fresh||s.ready(0)||s.ready(1))regain=-1;
        if(fresh){flightUntil=commit=-1;link=0;}
        if(s.ready(2)||s.ready(3))decideTempo=false;
        if((opt.lockshot||keepShot)&&t<flightUntil){
            Path z;z.trace(s.b,min(flightUntil-t,30));
            if(z.goal==1&&!(s.ready(2)||s.ready(3)))return {};
            flightUntil=-1;
        }
        if(s.ready(0)||s.ready(1)){
            int i=s.ready(0)?0:1;
            if(s.ready(2)||s.ready(3)){
                tag=7;
                auto b=s.b.p;
                bool rail=min(b.y,H-b.y)<400&&min(b.x,W-b.x)>=opt.clashNear;
                bool post=min(b.x,W-b.x)<400;
                if(opt.endLine&&b.x<opt.endRange&&max(dist(b,s.p[2].p),dist(b,s.p[3].p))<opt.endPair)
                    return EndLine::decide(s,opt.endLine,opt.endWeight);
                bool pair=max(dist(b,s.p[2].p),dist(b,s.p[3].p))<=max(500,opt.clashFar);
                if(opt.clashFar==0||opt.clashFar>0&&pair){
                    int version=opt.fight;
                    if(opt.clashSide==2&&side)version=0;
                    if(opt.clashWall==1&&!rail)version=0;
                    if(opt.clashWall==2&&!post)version=0;
                    if(opt.clashWall==3&&(!rail&&!post))version=0;
                    if(version>=10)return Contest::option(s,version-10);
                    if(version)return Contest::option(s,Contest::choose(s,version,opt.clashDepth,opt.clashRisk));
                }
                return Contest::plain(s);
            }
            planTempo(i);
            if(fresh)lastKickoff();
            Duo quick;
            if(nudge(i,fresh,quick))return quick;
            bool paused=pace.stand>=0;
            return attack(i,fresh||paused);
        }
        if(!s.ready(2)&&!s.ready(3)&&launch>=0&&t-launch<=route.n+2){
            Duo corrected;
            if(collectBall(t-launch,corrected)){tag=25;return corrected;}
        }
        if(route.valid(s,t-launch)&&!s.ready(2)&&!s.ready(3)){
            tag=8;return stayClear(route.cmd(t-launch,0),t-launch,0,opt);
        }
        if(t-launch>0&&t-launch<=route.n){loses++;launch=-100;}
        Duo block;
        if(toBall(block)){tag=35;return block;}
        if(baitShot(t-epoch,block)){tag=31;return block;}
        if(contactSave.plan(s,t,opt.pushSave,block)){tag=30;return block;}
        auto action=defend();
        if(tag==9)shade(s,opt,left,action);
        if(!side&&opt.sweepAt&&burst.act(s,t-epoch,t,left,delta,opt,action))tag=46;
        if(opt.rescue&&Recovery::solve(s,prev,action,opt.rescue))tag=18;
        return action;
    }
};
soccer::Action output(const Cmd &a){return {a.a.x,a.a.y,a.k.x,a.k.y,0};}
}
