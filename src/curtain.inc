/// Recognize two opponents carrying the ball against a board. Keep a second line of cover near the post.
namespace tl {
struct Curtain {
    int last=-40,guard=1,reach=0,near=0,hand=0,tie=0;
    bool attached=false;
    static int gap(const Field &s){
        return max(dist(s.p[2].p,s.b.p),dist(s.p[3].p,s.b.p));
    }
    static V screen(const Body &p,V b,int style,int offset){
        int len=clip(b.x,1500,10400);
        int x=clip((6000-len)/4+760,410,1720);
        if(style==1)x=nearbyint(len*.22);
        if(style==2)x=400;
        if(style==3)x=clip((7700-len)/3+500,520,1850);
        if(style==4)x=clip(len*37/100,520,3060);
        x=clip(x+offset,300,min(3400,len-380));
        int y=C+(b.y-C)*x/len;
        int bias=clip((6000-len)/4,0,790)*sign(b.y-C);
        if(style==1||style==3)y+=bias/2;
        if(style==4)y-=bias/3;
        V aim{x,clip(y,840,H-840)};
        return arrive(p,aim);
    }
    static V lunge(const Field&s,int lead,int,int){
        auto &r=s.p[lead];
        int along=clip((s.p[2].v.x+s.p[3].v.x+s.b.v.x)/3,-255,265);
        return accel(s.b.p+V{along*5,0}-r.p-r.v.scale(2.1));
    }
    static V arc(const Field &s,int who,V b,const Options&o){
        const auto &p=s.p[who];
        int signy=b.y<C?1:-1;
        int x=o.bendX,y=o.bendY;
        int ahead=clip(b.x-2100,-1200,3900);
        if(o.bendStyle==2)y=clip(o.bendY+ahead/3,1250,3650);
        if(o.bendStyle==3)y=clip(o.bendY+ahead/5,1200,3690);
        if(o.bendStyle==4){x=clip(o.bendX+ahead/4,300,1500);y=clip(o.bendY+ahead/5,1120,3840);}
        if(o.bendStyle==5)y=clip(o.bendY+max(0,ahead)/2,1320,3770);
        V target{x,signy>0?y:H-y};
        if(o.bendStyle==6)return accel(target-drift(p,5));
        if(o.bendStyle==7)return aim(p,target,clip((b.x-1730)/144,2,10));
        return arrive(p,target);
    }
    int settled=0,lastSlow=-2000,brake=0;
    V anchor(const Field&s,int k,const Options&o,int left)const{
        V b=s.b.p;const auto&p=s.p[k];
        if(o.cornerGuard&&b.x>=o.cornerStart&&b.x<=o.cornerStop){
            int x=o.cornerX;
            int y=C+clip((b.y-C)*x/b.x,-1500,1500)*o.cornerAngle/100;
            return arrive(p,{x,clip(y,1760,H-1760)});
        }
        int x=o.securePost;
        if(o.sleeping==2)x=clip(b.x/6,330,1120);
        if(o.sleeping==3)x=clip(b.x*2/9+90,525,1630);
        int slope=clip((b.y-C)*x/max(1300,b.x),-1500,1500);
        int y=C+slope*o.secureGain/100;
        if(o.sleeping==4)y=C+sign(b.y-C)*max(463,abs(slope)-210);
        if(o.sleeping==5)y=C;
        V dst={x,clip(y,1800,H-1800)};
        return arrive(p,dst);
    }
    int pressAt=-1,pressLast=-500,pressRound=0,pressActive=0,pressBegin=0;
    bool runIn(const Field&s,int time,int left,int lead,const Options&o,Duo&d){
        if(time-pressLast>6){pressAt=-1;pressRound=0;pressActive=0;pressBegin=time;}
        pressLast=time;
        if(left<o.gapReturn||time-pressBegin<o.gapWait)return false;
        int dir=s.b.p.y<C?1:-1;
        int center=(s.p[2].p.x+s.p[3].p.x+2*s.b.p.x)/4;
        int driftV=(s.p[2].v.x+s.p[3].v.x)/2;
        int speed=clip((s.b.v.x+2*driftV)/3,-110,110);
        auto height=[&](const Body&p){return dir>0?p.p.y:H-p.p.y;};
        if(!pressActive){
            if(abs(speed)>o.gapSlow||center<o.gapFront||center>o.gapBack)return false;
            pressActive=1;pressAt=-1;
        }
        if(o.cornerGuard&&center>=o.cornerStart&&center<=o.cornerStop&&reach>=o.cornerAge&&
            (!o.cornerWait||time-lastSlow<=o.cornerWait)){
            if(o.cornerGuard==1)return false;
            if(o.cornerGuard==2&&pressRound)return false;
            if(o.cornerGuard==3&&abs(speed)<32)return false;
        }
        int scheme=o.gapPlay;
        if(scheme==3)scheme=pressRound%2?2:1;
        if(scheme==4)scheme=pressRound?2:1;
        int i=scheme==2?1-lead:lead;
        auto &p=s.p[i];int y=height(p),vy=dir*p.v.y;
        auto &ahead=s.p[lead];
        int extra=o.gapX;
        if(o.gapShift)extra+=((pressRound%3)-1)*o.gapShift;
        int pos=scheme==2?height(ahead)+o.gapPair:o.gapAim;
        pos=clip(pos,755,1660);
        int aimX=scheme==2?ahead.p.x+ahead.v.x:center;
        if(scheme==2){
            int x=clip(center+2*speed+o.gapLean-ahead.p.x-ahead.v.x,-31,31);
            d.u[lead].a={x,-dir*int(sqrt(1680.-x*x))};
        }
        if((pressAt>0&&time>=pressAt+2)||(pressAt>time+7&&y<1115&&vy> -88)){
            ++pressRound;pressAt=-1;pressActive=0;return false;
        }
        if(pressAt<0){
            int target=o.gapDepth;
            int px=clip(center+speed*18,1250,10950);
            if(y<target-73||abs(vy)>120||abs(p.p.x-px)>710){
                V want{clip(speed+(px-p.p.x)/3,-316,316),dir*clip((target-y)/2,-290,315)};
                d.u[i].a=(want.cap(328)-p.v).cap(40);
                return true;
            }
            int h=0;int yy=y,w=vy;
            while(h<30&&yy>pos){
                w-=39;yy+=w;w=w*9/10;++h;
            }
            pressAt=time+max(1,h);
        }
        int n=pressAt-time;
        int aimX0=aimX+speed*max(1,n+1)+extra;
        double dx=aimX0-drift(p,max(1,n+1)).x;
        int limit=n>5?o.gapWide:o.gapNear;
        int ax=clip(ir(dx/tab.thrust[max(1,n+1)]),-limit,limit);
        int high=int(sqrt(1680.-ax*ax)),ay=-high;
        if(n>0){
            int best=BIG;
            for(int a=-high;a<=high;a++){
                int velocity=vy+a;
                int at=y+velocity;
                velocity=velocity*9/10;
                for(int j=1;j<n;j++){
                    velocity-=39;at+=velocity;velocity=velocity*9/10;
                }
                int loss=abs(at-pos)+(at<pos?pos-at:0);
                if(loss<best){ay=a;best=loss;}
            }
        }
        d.u[i].a={ax,ay*dir};return true;
    }
    bool plan(const Field &s,int tick,int age,int left,const Options &o,Duo &d){
        if(!age||tick-last>2){attached=false;near=reach=tie=0;hand=0;settled=0;lastSlow=-2000;brake=0;}
        last=tick;
        V b=s.b.p,v=s.b.v;int edge=min(b.y,H-b.y),size=gap(s);
        bool trapped=edge<380&&size<=730;
        bool gathering=false;
        if(o.wallEarly&&age>=1&&age<23&&b.x>5920&&v.x>=0&&v.x<400&&abs(v.y)<430){
            int vy=b.y<C?-v.y:v.y;
            if(vy>70&&edge-150<vy*19){
                int t=clip((edge-120)/vy,1,18);
                V point={b.x+v.x*t,b.y<C?180:H-180};
                int width=0;
                for(int j=2;j<4;j++)width=max(width,dist(point,drift(s.p[j],t))-tab.radius[t]);
                gathering=width<1430&&s.p[2].p.x>5600&&s.p[3].p.x>6000;
            }
        }
        if(trapped||gathering){
            if(!attached){
                guard=dist(s.p[0].p,{450,C})<dist(s.p[1].p,{450,C})?0:1;
                reach=near=0;
            }
            hand=b.y<C?1:-1;attached=true;
        }else if(edge>=870||size>1320||b.x<1400||abs(v.y)>385){
            attached=false;return false;
        }
        bool close=o.bendStyle&&b.x<o.bendAt&&(o.bendSlow||abs(v.x)>=50||tie<4);
        if(!attached||b.x<(close?o.bendOff:o.wallExit)||left<=o.wallStop)return false;
        int runner=guard^1;
        if(o.patrol){
            bool slow=trapped&&abs(v.x)<o.patrolSpeed&&abs(s.p[2].v.x+s.p[3].v.x)<2*o.patrolSpeed;
            tie=slow?tie+1:0;
            if(tie>=o.patrol&&reach>=o.patrolAge&&(!o.launchKind||o.launchKind==2))return false;
        }
        ++reach;
        if(gathering&&!trapped){
            if(o.wallEarly==1){
                d=press::policy(s,history,age,o.style);
            }else{
                int vy=max(75,abs(v.y)),t=clip((edge-120)/vy+2,2,18);
                int x=clip(b.x+v.x*t*83/100-100,1650,10850);
                d.u[runner].a=accel(V{x,hand>0?360:7640}-drift(s.p[runner],t));
            }
        }else{
            if(o.wallRunner==0)d=presswall::recover(s,left,o.wall-1);
            else d.u[runner].a=lunge(s,runner,o.wallRunner,o.wallOffset);
            if(dist(s.p[runner].p,b)<1050)++near;
        }
        d.u[guard].a=close?arc(s,guard,b,o):screen(s.p[guard],b,o.wallScreen,o.wallDepth);
        if(trapped&&abs(v.x)<42&&abs(s.p[2].v.x+s.p[3].v.x)<109)settled++;
        else settled=max(0,settled-2);
        if(settled>=o.secureSlow)lastSlow=tick;
        if(o.sleeping&&tick-lastSlow<=o.keepWide&&b.x>=o.secureMin&&(!o.secureTime||left<=o.secureTime))
            d.u[guard].a=anchor(s,guard,o,left);
        if(o.gapPlay&&trapped&&age>22){
            if(runIn(s,tick,left,runner,o,d))return true;

        }
        return true;
    }
    V history[4]{};
};
}
