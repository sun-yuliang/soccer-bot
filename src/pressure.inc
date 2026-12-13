/// Compare the first reachable ball positions for all four players before assigning pressure.
namespace tl {
namespace press {
constexpr int dim=104,actions=17;
inline V decode(int i){return i==16?V{}:tab.dirs[i*3];}
inline int encode(V v){
    if(v.size()<400)return 16;
    double a=atan2(v.y,v.x)*(8./acos(-1.));
    return ir(a)&15;
}
struct Situation {
    Chase c[4]; Path path;
    int ours,them,a,b;
    bool force=false;
    void scan(const Field&s){
        path.trace(s.b,30);
        for(int i=0;i<4;i++){
            if(s.ready(i))c[i]={0,{},s.b.p,0,true};
            else c[i]=race(s.p[i],path,30,i<2);
        }
        ours=c[0].t<=c[1].t?0:1;
        them=c[2].t<=c[3].t?2:3;
        a=c[ours].t;b=c[them].t;
        force=(a<=b&&a<100&&b>0)||(path.goal<0&&b>=path.n);
    }
    void intercept(const Field &s,Duo &d)const{
        if(!force)return;
        if(a<100){
            d.u[ours].a=c[ours].a;
            if(c[ours^1].t<100&&path.goal<0&&a>=path.n-2)d.u[ours^1].a=c[ours^1].a;
        }else for(int i=0;i<2;i++)d.u[i].a=accel(path.b[path.n].p-drift(s.p[i],path.n));
    }
    void features(const Field&s,const V*prev,int age,int flip,float*x)const{
        int n=0;
        auto v=[&](V z,float m){x[n++]=z.x/m;x[n++]=z.y*flip/m;};
        V base{6000,C};v(s.b.p-base,4800);v(s.b.v,680);
        x[n++]=min(50,age)*.04f-1;
        x[n++]=min(1.f,age*.09f);
        x[n++]=path.goal;
        x[n++]=(clip(b,0,18)-clip(a,0,18))/10.f;
        for(int i=0;i<4;i++){
            auto &p=s.p[i];V d=s.b.p-p.p;
            v(p.p-base,4300);v(p.v,310);
            x[n++]=p.cd*.4f-1;
            v(d,5000);v(s.b.v-p.v,660);
            x[n++]=clamp((d.len()-500)*.001,-1.,1.);
            x[n++]=d.len()*.0002;
            v(prev[i],40);
            x[n++]=min(20,c[i].t)*.1f-1;
            x[n++]=s.ready(i);
        }
        for(int i=0;i<2;i++)for(int j=2;j<4;j++){
                V d=s.p[j].p-s.p[i].p;
                v(d,4700);x[n++]=d.len()*.0002;x[n++]=min(1.,(d.len()-600)/1750.);
            }
        V contact=b<31?c[them].dst:path.b[min(9,path.n)].p;
        v(contact-base,4400);
        v(path.b[min(5,path.n)].p-base,4400);
        v(path.b[min(10,path.n)].p-base,4400);
        for(int i=0;i<2;i++){
            V q=drift(s.p[i],min(b,10));
            V d=contact-q;
            v(d,4700);x[n++]=clamp((d.len()-500-tab.radius[min(b,14)])*.0006,-1.,1.);
            x[n++]=s.p[i].p.x/3000.f;
            x[n++]=(s.p[i].p.y-C)*flip/1900.f;
            v(V{300,C}-drift(s.p[i],6),5000);
        }
        assert(n==dim);
    }
};
}
}
/// Each of the two players gets 32 movement scores. Mirrored evaluations must unflip the direction indices.
// @model pressing
namespace tl::press {
constexpr int endingDim=120;
inline void timedFeatures(const Situation&info,const Field&s,const V*prev,int age,int sign,int left,float *x){
    info.features(s,prev,age,sign,x);
    int t=clip(left,0,100);
    x[104]=t/50.f-1;
    x[105]=clip(t-22,-10,20)/14.f;
    x[106]=t<14;
    x[107]=t<25;
    x[108]=t<40;
    x[109]=t+age<38;
    x[110]=min(age+t,75)/37.5f-1;
    x[111]=clip(t-clip(info.b,0,22)-s.b.p.x/800,-12,24)/12.f;
}
}
/// The late defense has separate weights and additional time and cover features.
// @model countdown
namespace tl::press {
struct Intent {
    V center,contact,owner,other,one,two;
    int wait=1,runner=2;
    void prepare(const Field &s,const Situation &z,const V *prev){
        runner=z.them;
        wait=clip(z.b,0,13);
        int t=min(z.path.n,wait);
        contact=z.path.b[t].p;
        if(z.b>15)runner=dist(s.p[2].p,contact)<=dist(s.p[3].p,contact)?2:3;
        int u=clip(t+2,2,9);
        auto forecast=[&](int j,int h){
            return project(drift(s.p[j],h)+prev[j].scale(.42*tab.thrust[h]));
        };
        one=forecast(runner,3);two=forecast(runner^1,3);
        owner=forecast(runner,u);other=forecast(runner^1,u);
        V block=contact+accel(V{0,C}-contact)*17;
        center=project((owner+block)/2);
    }
    void more(const Field&s,int flip,float *x)const{
        int n=104;
        auto put=[&](double v){x[n++]=clamp(v,-3.,3.);};
        auto vec=[&](V d,double scale){put(d.x/scale);put(d.y*flip/scale);};
        int t=clip(wait+2,3,9);
        for(int i=0;i<2;i++){
            V q=project(drift(s.p[i],t));V a=drift(s.p[i],3);
            vec(center-q,1850);vec(other-q,1950);vec(one-a,1100);vec(two-a,1400);
            put((dist(owner,q)-600-tab.radius[t])/1650.);
            put((dist(other,q)-600-tab.radius[t])/1650.);
            put((dist(one,a)-845)/1450.);
            put((dist(two,a)-845)/1450.);
        }
        assert(n==128);
    }
    V move(const Field&s,int j,int k,int flip=1)const{
        if(k<17){V d=decode(k);d.y*=flip;return d;}
        auto &p=s.p[j];
        int h=clip(wait+2,3,9);
        switch(k){
        case 17:return accel(center-drift(p,h));
        case 18:return accel(other-drift(p,h));
        case 19:return accel(one-drift(p,3));
        case 20:return accel(two-drift(p,3));
        case 21:return arrive(p,{510,clip(C+(contact.y-C)/5,3370,4630)});
        case 22:return accel(contact-drift(p,clip(wait,2,12)));
        default:return aim(p,project((other+contact)/2+V{-530,0}),h);
        }
    }
};
}
namespace tl::press {
/// Accumulate short-term evidence about the current possession only.
struct Pulse {
    int still=0,held=0,last=-2,carry=0,since=0,issued=0,turns=0,delay=-1;
    V change{},start{},point{};bool possession=false;
    void read(const Field&s,int age){
        if(!age||age!=last+1){
            *this=Pulse{};start=point=s.b.p;
        }
        last=age;
        bool now=s.ready(2)||s.ready(3);
        if(now!=possession){turns+=now;since=0;}
        else ++since;
        if(s.b.v.size()<sq(48))++still;else still=0;
        if(now)++held;else held=0;
        if(now&&s.b.v.size()>sq(80))carry++;
        if(s.p[2].cd==5||s.p[3].cd==5){issued++;if(delay<0)delay=age-1;}
        change=(change*3+s.b.p-point)/4;point=s.b.p;possession=now;
    }
    void extra(const Field&s,const Situation&z,const Intent&i,int left,int diff,int flip,float*x)const{
        int k=128;
        auto put=[&](double v){x[k++]=clamp(v,-3.,3.);};
        put(diff>0);put(max(-1,min(1,diff)));put((left-280.)/240.);put((left-460.)/370.);
        put(issued>0);put(issued/4.);put(delay>=0?delay/5.:-1.);put(still/5.);
        put(carry/6.);put(held/4.);put(since/10.);put(turns/6.);
        put(change.x/370.);put(change.y*flip/370.);
        put((s.b.p.y-start.y)*flip/2600.);put((s.b.p.x-start.x)/3000.);
        for(int j=2;j<=3;j++){
            const Body &p=s.p[j];V d=s.b.p-p.p;
            put((d.len()-475)/105.);put((d.x-p.v.x+s.b.v.x)/850.);
            put((d.y-p.v.y+s.b.v.y)*flip/850.);put((p.v-s.b.v).dot(d)/max(1.,d.len())/105.);
            put((dist(project(drift(p,1)),s.b.p+s.b.v)-465)/155.);
            put((p.p.y-C)*flip/2300.);
        }
        put((dist(s.p[0].p,s.p[1].p)-2740.)/1700.);
        put((dist(s.p[2].p,s.p[3].p)-3850.)/1900.);
        put((dist(i.contact,{0,C})-3200.)/2600.);put((z.a-z.b)/9.);
        assert(k==160);
    }
    V command(const Field&s,const Intent&i,int j,int action,int flip)const{
        if(action<24)return i.move(s,j,action,flip);
        auto &p=s.p[j];auto &man=s.p[i.runner];
        V contact=i.contact;
        V front=project(man.p+change*4+V{-385,0});
        int t=clip(i.wait,2,8);
        if(action==24)return accel(front-drift(p,4));
        if(action==25)return accel(project(drift(man,4))-drift(p,4));
        if(action==26)return accel(project(contact+V{-475,0})-drift(p,t));
        if(action==27)return aim(p,project((contact+i.owner)/2),t);
        if(action==28)return arrive(p,{370,clip(C+(contact.y-C)/8,3500,4500)});
        if(action==29)return accel(project(i.other+V{392,0})-drift(p,t+1));
        if(action==30)return accel(project(contact+V{180,0})-drift(p,clip(t-1,1,8)));
        return (-p.v).cap(40);
    }
};
}
namespace tl::press {
Duo anticipate(const Field &s,const V *prev,int age,int style,int scale=100,const Pulse *memory=nullptr,int left=1200,int diff=0){
    Pulse local;
    if(!memory){local.read(s,age);memory=&local;}
    auto &pulse=*memory;
    Situation info;info.scan(s);
    Intent intent;intent.prepare(s,info,prev);
    float logits[2][32]{};
    for(int m=0;m<((style&1)?1:2);m++){
        int flip=m?-1:1;float x[160],y[64];
        info.features(s,prev,age,flip,x);intent.more(s,flip,x);pulse.extra(s,info,intent,left,diff,flip,x);
        pressing.run(x,y);
        for(int i=0;i<2;i++)for(int j=0;j<32;j++){
                int k=m==0||j>=16?j:(16-j)%16;
                logits[i][j]+=y[i*32+k];
            }
    }
    Duo d;
    for(int i=0;i<2;i++){
        float *z=logits[i];int k=max_element(z,z+32)-z;
        V a=pulse.command(s,intent,i,k,1);
        if(style&2){
            double x=0,y=0,total=0;
            for(int j=0;j<32;j++){
                double p=exp((z[j]-z[k])*(style&1?1.7:.85)*.01*scale);
                auto v=pulse.command(s,intent,i,j,1);
                x+=v.x*p;y+=v.y*p;total+=p;
            }
            a=V{ir(1.16*x/total),ir(1.16*y/total)}.cap(40);
        }
        d.u[i].a=a;
    }
    info.intercept(s,d);
    return d;
}
}
namespace tl::press {
/// Project passes and shots to form joint pressing and goalkeeper features.
struct Coverage {
    Intent intent;
    V goal[2],ball;int count=1,team=0;
    void prepare(const Field&s,const Situation&z,const V*prev){
        intent.prepare(s,z,prev);
        ball=intent.contact;count=min(14,z.b);
        team=drift(s.p[0],4).y>drift(s.p[1],4).y;
        int turn=clip((ball.y-C)*225/max(1250,ball.x),-235,235);
        for(int i=0;i<2;i++){
            int dir=i==team?-1:1;
            int gap=clip(462+count*24,466,630);
            goal[i]={475,C+dir*gap+turn};
        }
    }
    void features(const Field&s,const Situation&z,const V*prev,int age,int left,int diff,int flip,float*x)const{
        timedFeatures(z,s,prev,age,flip,left,x);
        int n=112;
        auto emit=[&](double v){x[n++]=clamp(v,-3.,3.);};
        emit(diff>0);emit(clamp((left+age-60)/65.f,-1.f,2.f));
        emit(clamp((left-75)/48.f,-1.f,2.f));emit(clamp((left-13)/5.f,-1.f,1.f));
        emit(left<10);emit(left>38);emit(age>=40);emit(clamp((left+min(age,14)-35)/22.f,-1.f,1.f));
        for(int j=0;j<2;j++){
            auto &p=s.p[j];
            V d=goal[j]-p.p;int sign=j==team?-1:1;
            emit(d.x/500.);emit(flip*d.y/560.);
            emit((p.p.x-300.)/129.);emit((p.p.y-C-sign*515.)*flip/210.);
            emit(p.v.x/107.);emit(p.v.y*flip/98.);
            d=goal[j]-drift(p,4);emit(d.x/461.);emit(flip*d.y/410.);
            V t=drift(p,clip(count,1,9));
            emit((dist(t,ball)-490-tab.radius[clip(count,1,9)])/950.);
            emit((dist(t,intent.other)-600.)/1250.);
            emit((p.p.y-C)*double(flip)/max(500,p.p.x*2));
            emit((p.p.y-ball.y)*flip/1200.);
        }
        emit((dist(s.p[0].p,s.p[1].p)-1070.)/800.);
        emit((s.p[0].p.y+s.p[1].p.y-2*C)*flip/690.);
        emit((s.p[0].v.y-s.p[1].v.y)*flip/170.);
        emit((ball.x-1910)/1380.);emit((ball.y-C)*flip/1700.);
        emit((ball.y-C)*double(flip)/max(500,ball.x));
        emit((count-3.)/4.);emit((left-count-7.)/5.);
        for(int h:{16,24,34,49,91,157,242,317})emit((left-h)/(h<50?9.:42.));
        emit((left+age-204.)/97.);
        emit((age-35.)/49.);
        emit(left<34&&diff>0);
        emit(left<34&&diff<=0);
        for(int k=0;k<2;k++){
            auto &p=s.p[k];
            double d=max(10.,(ball-V{0,C}).len());
            V e=project(drift(p,clip(count+2,2,12)));
            int sy=e.y>=C?1:-1;
            double r=clip((ball.x-310)/710,1,15);
            double y=C+clamp((ball.y-C)*e.x/max(300.,double(ball.x)),-950.,950.);
            emit((e.y-y)*flip/515.);
            emit((e.y-C-sy*750)*flip/246.);
            emit((abs(e.y-C)-740)/230.);
            emit((e.x-400)/510.);
            emit((d/762.+count-left)/9.);
            emit((r+count-6.)/5.);
        }
        assert(n==176);
    }
    V move(const Field&s,int i,int k,int flip=1)const{
        if(k<24)return intent.move(s,i,k,flip);
        auto &p=s.p[i];int dir=i==team?-1:1;
        auto ctl=[&](V target,int xrate,int yrate){
            V e=target-p.p;
            return (V{e.x*xrate/100,e.y*yrate/100}.cap(349)-p.v).cap(40);
        };
        if(k==24)return ctl(goal[i],49,34);
        if(k==25)return ctl({300,C+dir*478},68,42);
        if(k==26)return ctl({495,C+dir*566},51,26);
        if(k==27)return aim(p,goal[i],clip(count+1,2,9));
        if(k==28)return ctl({658,C+dir*620+clip((ball.y-C)/7,-250,250)},32,41);
        if(k==29)return arrive(p,{322,C+dir*459+clip((ball.y-C)*310/max(920,ball.x),-382,382)});
        if(k==30)return accel(ball-drift(p,clip(count+1,2,10)));
        return (-p.v).cap(40);
    }
};
}
namespace tl::press {
Duo policy(const Field &s,const V *prev,int age,int style,int group=0,int left=1200,int blend=0){
    if(!blend)return anticipate(s,prev,age,style);
    Situation info;info.scan(s);
    Coverage shape;shape.prepare(s,info,prev);
    float logits[2][32]{};
    int n=style&1?1:2;
    for(int m=0;m<n;m++){
        float x[176],z[64];
        shape.features(s,info,prev,age,left,group,m?-1:1,x);
        countdown.run(x,z);
        for(int j=0;j<2;j++)for(int i=0;i<32;i++){
                int k=m&&i<16?(16-i)%16:i;
                logits[j][i]+=z[32*j+k];
            }
    }
    Duo d;
    for(int j=0;j<2;j++){
        auto l=logits[j];int top=max_element(l,l+32)-l;
        V v=shape.move(s,j,top);
        if(style&2){
            double x=0,y=0,total=0;
            for(int i=0;i<32;i++){
                double p=exp((l[i]-l[top])*(.017*blend/n));
                auto u=shape.move(s,j,i);
                x+=p*u.x;y+=p*u.y;total+=p;
            }
            v=V{ir(1.16*x/total),ir(1.16*y/total)}.cap(40);
        }
        d.u[j].a=v;
    }
    info.intercept(s,d);
    return d;
}
}
