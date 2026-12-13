/// Search a constrained set of quick opening moves with known contact times.
namespace tl {
struct FastStart {
    static Route run(const Field &s,int left,int id){
        Route result;
        if(id<1||id>60)return result;
        int sign=s.b.p.y>=s.p[2].p.y?1:-1;
        int second=s.b.p.y>=C?1:-1;
        int type=(id-1)%10,group=(id-1)/10;
        int timing=group<3?6+group:group==3?9:group==4?10:12;
        int dir=type%2==0?sign:-sign;
        int axis=type/2;
        if(axis==3)dir=type%2==0?second:-second;
        int angles[5]={4,8,11,8,14};
        int angle=angles[axis];
        int wing=s.p[1].p.y>C?1:-1;
        if(abs(s.p[1].p.y-C)<200)wing=-dir;
        V a[2][15];Body p[2]={s.p[0],s.p[1]};
        V center[2][15];
        for(int t=1;t<=timing;t++){
            int aim=angle;
            if(axis==4&&t>=5)aim=1;
            if(axis==3&&t>=4)aim=3;
            if(axis==2&&t>=6)aim=6;
            a[0][t]=tab.dirs[(48+dir*aim)%48];
            a[1][t]=t<=7?V{37,wing*17}:V{40,0};
            for(int j=0;j<2;j++){travel(p[j],a[j][t]);center[j][t]=p[j].p;}
        }
        V point=center[0][timing];
        double best=-1e20;
        for(int j=0;j<48;j++){
            V off=tab.dirs[j].scale(11.86);
            V toward=point+off;
            V kick=tab.pass(timing,toward-s.b.p);
            if(!kick.size()||kick.size()>641600)continue;
            Body b=s.b;b.v=kick;
            int risk=2200,clear=3000;
            V series[15];bool ok=true;
            for(int t=1;t<=timing;t++){
                b.p=b.p+b.v;
                if((b.p-center[0][t]).size()<202500||(b.p-center[1][t]).size()<202500){ok=false;break;}
                if(finish(b)){ok=false;break;}
                series[t]=b.p;
                int gap=dist(b.p,s.p[2].p)-tab.radius[t]-500;
                risk=min(risk,gap);clear=min(clear,dist(b.p,s.p[2].p));
            }
            if(!ok||dist(point,b.p)>499)continue;
            V z=b.p;int lo=1;
            while(lo<15&&tab.advance[lo][800]<=W-z.x)lo++;
            bool fits=lo+timing<=left;
            double value=.44*z.x+1.05*min(risk,160)+min(risk,0)*.45+.28*min(1300,clear);
            value+=dir*(z.y-C)*.12-.09*abs(z.y-C);
            if(!fits)value-=2200;
            if(axis==0)value+=off.x*.94;
            if(axis==1)value+=dir*off.y*.47;
            if(axis==2)value+=.86*min(740,risk)+dir*off.y*.21;
            if(axis==3)value+=.16*off.x;
            if(axis==4)value+=.48*off.x;
            if(value<=best)continue;
            best=value;result.merit=value;result.target=0;result.n=timing;result.kick=kick;
            result.sure=risk;result.safe=clear;result.at=z;
            for(int t=1;t<=timing;t++){
                result.ball[t]=series[t];
                for(int k=0;k<2;k++){result.a[k][t]=a[k][t];result.men[k][t]=center[k][t];}
            }
        }
        return result;
    }
};
}
/// Use early movements observed in this match to rank the 16 opening recipes.
// @model kickValue
namespace tl {
struct KickMemory {
    static constexpr int F=28,N=16;
    static constexpr int library[N]={0,1,3,7,11,13,17,23,27,37,8,5,2,6,19,29};
    float older[12]{},fresh[12]{};
    V origin[2]{};int samples=0,hand=1;
    void tick(const Field&s,int age){
        if(!age){
            for(int i=0;i<2;i++)origin[i]=s.p[i+2].p;
            hand=s.b.p.y>=C?1:-1;
        }else if(age==4||age==9||age==12){
            auto k=age==4?0:age==9?4:8;
            for(int j=0;j<2;j++){
                V v=s.p[j+2].p-origin[j];float unit=age==4?440:age==9?1500:2100;
                fresh[k+j*2]=v.x/unit;fresh[k+j*2+1]=v.y*hand/unit;
            }
            if(age==12){
                for(int i=0;i<12;i++)older[i]=fresh[i];
                ++samples;
            }
        }
    }
    void features(const Field&s,int left,int diff,float *x)const{
        int k=0;int b=s.b.p.y-C,a=s.p[2].p.y-C,c=s.p[1].p.y-C;
        auto add=[&](float z){x[k++]=clamp(z,-3.f,3.f);};
        add(b/600.f);add(a/600.f);add(c/600.f);add((b-a)/650.f);add((b-c)/650.f);
        add(abs(b-a)/600.f);add(abs(b-c)/600.f);add(abs(b)/520.f);add(b>=a);add(diff);
        add((left-20)/6.f);add(left<=15);add(left<=18);add(left<=21);add(left<=25);add(samples!=0);
        for(float z:older)add(z);
    }
    int choice(const Field&s,int left,int diff,int mode,int bias)const{
        float x[F],z[N];features(s,left,diff,x);kickValue.run(x,z);
        z[0]+=bias/1000.f;
        int count=mode==2?10:mode==3?7:N;
        return library[max_element(z,z+count)-z];
    }
};
}
