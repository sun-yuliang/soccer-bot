/// Use a local frame along the wall. Map the chosen recovery moves back into pitch coordinates.
namespace tl {
struct Wall {
    V n,t;
    bool post;
    Wall(const Field &s){
        auto b=s.b.p;
        post=min(b.x,W-b.x)<min(b.y,H-b.y);
        n=post?V{b.x<6000?1:-1,0}:V{0,b.y<4000?1:-1};
        t=post?V{0,1}:V{1,0};
    }
    bool active(const Field&s,int radius=740)const{
        auto b=s.b.p;
        return min({b.x,W-b.x,b.y,H-b.y})<380&&dist(b,s.p[2].p)<radius&&dist(b,s.p[3].p)<radius;
    }
    int coord(V p)const{
        if(post)return n.x>0?p.x:W-p.x;
        return n.y>0?p.y:H-p.y;
    }
    V frame(int x,int y)const{return n*x+t*y;}
    V position(int x,int y)const{return (post?(n.x>0?V{}:V{W,0}):(n.y>0?V{}:V{0,H}))+frame(x,y);}
    V align(const Body&p,int at,int speed,int goal=300)const{
        int gap=goal-coord(p.p);
        int dx=clip(gap/2,-345,345)-p.v.dot(n);
        int dy=clip((at-t.dot(p.p))*36/100+speed,-350,350)-p.v.dot(t);
        return frame(dx,dy).cap(40);
    }
};
}
namespace tl {
namespace presswall {
constexpr int dim=48;
struct Axis {
    Wall w;
    int sign;
    int mid;
    int order[4];
    Axis(const Field &s):w(s){
        sign=w.post?(s.b.p.y<4000?1:-1):-1;
        mid=w.post?(sign>0?2510:5490):6000;
        int i=dist(s.p[0].p,s.b.p)<=dist(s.p[1].p,s.b.p)?0:1;
        if(w.post)i=(s.p[0].p.y-s.p[1].p.y)*sign>0?0:1;
        int j=(s.p[2].p-s.p[3].p).dot(w.t)*sign>0?2:3;
        order[0]=i;order[1]=1-i;order[2]=j;order[3]=j^1;
    }
    V convert(V v)const{return {v.dot(w.n),v.dot(w.t)*sign};}
    V unflip(V v)const{return w.frame(v.x,v.y*sign);}
    void features(const Field&s,int left,float*x)const{
        int n=0;
        auto vec=[&](V a,float k){V v=convert(a);x[n++]=v.x/k;x[n++]=v.y/k;};
        x[n++]=w.post?1.f:-1.f;
        x[n++]=clamp((w.coord(s.b.p)-150)/300.f,-1.f,2.f);
        x[n++]=clamp(sign*(w.t.dot(s.b.p)-mid)/(w.post?630.f:5200.f),-3.f,3.f);
        x[n++]=clamp((left-20)/20.f,-1.f,1.f);
        vec(s.b.v,250);
        for(int i=0;i<4;i++){
            const auto &p=s.p[order[i]];
            V delta=p.p-s.b.p;
            vec(delta,i<2?2200:560);vec(p.v,290);
            x[n++]=p.cd/5.f;
            x[n++]=clamp((dist(p.p,s.b.p)-500)/450.f,-1.f,3.f);
            auto r=convert(delta);
            x[n++]=clamp(r.x/600.f,-2.f,2.f);x[n++]=clamp(r.y/600.f,-2.f,2.f);
        }
        V d=s.p[order[1]].p-s.p[order[0]].p;
        vec(d,2400);vec(s.p[order[0]].v-s.p[order[1]].v,370);
        for(int i=0;i<2;i++)for(int j=2;j<4;j++){
                x[n++]=clamp((dist(s.p[order[i]].p,s.p[order[j]].p)-600)/1100.f,-1.f,2.f);
            }
        for(int j=0;j<2;j++)x[n++]=clamp((w.coord(s.p[order[j]].p)-300)/4000.f,-1.f,2.f);
        assert(n==dim);
    }
};
}
}
/// The 17 choices per player are 16 directions and no acceleration.
// @model splitter
namespace tl::presswall {
Duo recover(const Field&s,int left,int mode){
    Axis ax(s);
    float x[dim],z[34];ax.features(s,left,x);splitter.run(x,z);
    Duo out;
    for(int j=0;j<2;j++){
        auto q=z+17*j;int best=max_element(q,q+17)-q;
        V v=best==16?V{}:tab.dirs[3*best];
        if(mode>0){
            double sum=0,dx=0,dy=0;
            for(int i=0;i<17;i++){
                double p=exp((q[i]-q[best])*(mode==1?1.:2.));
                V a=i==16?V{}:tab.dirs[i*3];
                sum+=p;dx+=a.x*p;dy+=a.y*p;
            }
            v=V{ir(dx*1.2/sum),ir(dy*1.2/sum)}.cap(40);
        }
        out.u[ax.order[j]].a=ax.unflip(v);
    }
    return out;
}
}
