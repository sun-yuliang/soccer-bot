/// Break a slow deadlock or repair an exposed flight before reverting to the normal defense.
namespace tl {
struct Unlock {
    int hand=1,index=0,age=0,last=-100;
    bool active(const Field&s,int t){
        V b=s.b.p;
        bool close=min({b.x,W-b.x,b.y,H-b.y})>575&&
                     dist(s.p[2].p,b)<490&&dist(s.p[3].p,b)<490&&dist(s.p[2].p,s.p[3].p)<760;
        if(!close||last+1!=t)age=0;
        last=t;if(!close)return false;
        ++age;
        if(age==1){
            index=dist(s.p[0].p,b)<dist(s.p[1].p,b)?0:1;
            V a=s.p[2].p-s.p[3].p;
            hand=V{-a.y,a.x}.dot(s.p[index].p-b)>0?1:-1;
        }
        return age>=3;
    }
    V approach(const Field&s,int i,int dir,int style)const{
        V b=s.b.p;
        Body p=s.p[i];
        V a=s.p[2].p-s.p[3].p;
        V n=V{-a.y,a.x}*dir;
        V flow=(s.p[2].v+s.p[3].v)/2;
        V v=p.p-b;
        int d=dist(p.p,b);
        int reach=clip(1+d/330,2,12);
        int side=int(v.dot(n)/max(1.,n.len()));
        int line=int(v.dot(a)/max(1.,a.len()));
        int offset=abs(line)>440?1080:abs(line)>215?800:0;
        if(style==2)offset=abs(line)>300?880:0;
        if(style==3)offset=abs(line)>370?1150:0;
        if(side<300&&abs(line)>500)offset=1430;
        if(side<0)offset=max(offset,1500);
        V target=b+flow*reach+n.unit(offset);
        if(offset&&d<1300&&abs(line)>600)target=target+a.unit(sign(line)*550.);
        if(!offset&&d<900)target=b+flow*2;
        V preferred=accel(target-p.p-p.v.scale(offset?3.1:1.1));
        if(style<4||d>1800)return preferred;
        double best=-1e20;V move=preferred;
        for(int k=0;k<25;k++){
            V first=k==24?preferred:tab.dirs[2*k];
            double worst=1e12;
            for(int h=0;h<3;h++){
                Field f=s;double utility=-1e5;
                for(int j=1;j<=7;j++){
                    Cmd cmd[4];
                    cmd[i].a=j<4?first:accel(f.b.p+flow-f.p[i].p-f.p[i].v);
                    for(int r=2;r<4;r++){
                        auto &p=f.p[r];
                        V u=f.p[r^1].p-p.p;
                        cmd[r].a=h==0?V{}:h==1?accel(u):accel(f.b.p-p.p+p.v);
                    }
                    int goal=step(f,cmd);if(goal){utility=goal*9000;break;}
                    int gap=dist(f.p[i].p,f.b.p);
                    int clear=min(dist(f.p[2].p,f.b.p),dist(f.p[3].p,f.b.p));
                    utility=max(utility,-double(gap)+.42*clear);
                    if(f.ready(i)){utility=(f.ready(2)||f.ready(3)?1500.:3700.)-115*j+.5*clear;break;}
                    if(clear>620)utility=max(utility,900.-75*j);
                }
                worst=min(worst,utility);
            }
            double score=worst+first.dot(preferred)*.12;
            if(score>best)best=score,move=first;
        }
        return move;
    }
    Duo plan(const Field&s,int style)const{
        Duo d;
        int i=index;
        d.u[i].a=approach(s,i,hand,style);
        d.u[i^1].a=arrive(s.p[i^1],{780,clip(C+(s.b.p.y-C)/6,3500,4500)});
        if(style==5&&age>=29)d.u[i^1].a=approach(s,i^1,-hand,4);
        return d;
    }
};
}
namespace tl {
/// Check short contact sequences for an emergency intervention.
struct Recovery {
    static bool cross(const Field &s,int t,int style){
        if(!style||t<=3||t>=99)return false;
        int limit=min(t-1,style==1?6:9);
        for(int i=0;i<2;i++)for(int j=2;j<4;j++){
                auto &a=s.p[i];auto &b=s.p[j];
                if((a.v-b.v).x<(style==1?92:32))continue;
                for(int h=1;h<=limit;h++){
                    V pa=drift(a,h),pb=drift(b,h);
                    if(dist(pa,pb)<=600+tab.radius[h]*(style==1?1:2)&&
                        max(pa.x,pb.x)<W-360)return true;
                }
            }
        return false;
    }
    struct Node {
        Field f;
        V a[2];
        int v=0;
    };
    static constexpr int WIDTH=12;
    static int potential(const Field &f,const Path &z,int i,int start){
        auto &p=f.p[i];int best=-BIG;
        for(int h=start+1;h<=z.n;h++){
            int near=h-start;
            V target=z.b[h].p;
            V loc=project(drift(p,near));
            int d=dist(loc,target);
            int margin=(h==z.n||p.cd>near?449:500)+tab.radius[near]-d;
            int s=margin*3-20*near;
            if(h==z.n&&target.x<0)s-=170;
            if(s>best)best=s;
        }
        return best;
    }
    static bool solve(const Field &s,const V *prev,Duo &out,int style){
        if(!style||s.b.v.x>=-92||s.ready(2)||s.ready(3))return false;
        Path z;z.trace(s.b,20);if(z.goal!=-1||z.n<2)return false;
        Chase their[2]={race(s.p[2],z,20),race(s.p[3],z,20)};
        int blocking=min(their[0].t,their[1].t);
        if(blocking+1<z.n)return false;
        Chase keep[2]={race(s.p[0],z,20,true),race(s.p[1],z,20,true)};
        bool easy=min(keep[0].t,keep[1].t)+1<z.n;
        int free=0;
        for(int j=0;j<2;j++){
            Body p=s.p[j];
            int t=1;
            for(;t<min(10,z.n);t++){
                V q=drift(p,t);
                bool contact=false;
                for(int i=0;i<4;i++)if(i!=j&&dist(q,drift(s.p[i],t))<615+2*tab.radius[t])contact=true;
                if(contact)break;
            }
            if(t==min(z.n,10))free++;
        }
        if(easy&&style<=1)return false;
        if(free==2&&(easy||max(potential(s,z,0,0),potential(s,z,1,0))< -115))return false;
        Node beam[WIDTH],children[WIDTH*30];
        beam[0].f=s;int count=1;
        int best=-BIG;Duo saved{};
        for(int k=1;k<=z.n;k++){
            if(Deadline::late(3110))break;
            int m=0;
            for(int l=0;l<count;l++){
                auto &node=beam[l];auto &f=node.f;
                V aimers[2][6];
                for(int i=0;i<2;i++){
                    auto &p=f.p[i];auto &q=f.p[i^1];
                    int jt=clip(z.n-k,1,15);
                    V dst=z.b[min(z.n,k+jt-1)].p;
                    V direct=accel(dst-drift(p,jt));
                    aimers[i][0]=direct;
                    aimers[i][1]=aim(p,dst,jt);
                    aimers[i][2]=accel(drift(q,2)-drift(p,2));
                    aimers[i][3]=accel(V{direct.x+direct.y/2,direct.y-direct.x/2});
                    aimers[i][4]=accel(V{direct.x-direct.y/2,direct.y+direct.x/2});
                    aimers[i][5]=k==1?out.u[i].a:accel(z.b[min(z.n,k+1)].p-drift(p,2));
                }
                for(int pick=0;pick<23;pick++){
                    int x=pick<15?pick%5:pick==15?5:pick==16?0:pick==17?1:pick==18?2:pick==19?0:pick==20?1:pick-18;
                    int y=pick<15?pick/5:pick==15?5:pick<19?3:pick<21?4:pick-18;
                    Cmd c[4]{};
                    c[0].a=aimers[0][x];c[1].a=aimers[1][y];
                    if(k<3)for(int i=2;i<4;i++)c[i].a=prev[i].scale(k==1?.77:.4).cap(40);
                    Node v=node;
                    if(k==1){v.a[0]=c[0].a;v.a[1]=c[1].a;}
                    int goal=step(v.f,c);
                    if(goal==-1)continue;
                    bool take=v.f.ready(0)||v.f.ready(1);
                    bool duel=v.f.ready(2)||v.f.ready(3);
                    bool change=v.f.b.p!=z.b[k].p||v.f.b.v!=z.b[k].v;
                    if(take||change||goal==1){
                        if(duel&&!take)continue;
                        int score=(take?5000:1700)+(take&&!duel?2500:0)+clip(v.f.b.v.x,-900,900)-k*33;
                        if(!take){
                            Path r;r.trace(v.f.b,17);if(r.goal<0)continue;
                        }
                        if(score>best){best=score;for(int i=0;i<2;i++)saved.u[i].a=v.a[i];}
                        continue;
                    }
                    if(k>=z.n||duel)continue;
                    int a=potential(v.f,z,0,k),b=potential(v.f,z,1,k);
                    v.v=max(a,b)+min(a,b)/12;
                    children[m++]=v;
                }
            }
            if(!m||best>5350)break;
            sort(children,children+m,[](const Node&x,const Node&y){return x.v>y.v;});
            count=0;
            for(int h=0;h<m&&count<(style==1?6:WIDTH);h++){
                auto &a=children[h];bool duplicate=false;
                for(int j=0;j<count;j++){
                    auto &b=beam[j];
                    if((a.f.p[0].p-b.f.p[0].p).size()+(a.f.p[1].p-b.f.p[1].p).size()<400)duplicate=true;
                }
                if(!duplicate)beam[count++]=a;
            }
            if(!count)break;
        }
        if(best<=0)return false;
        out=saved;return true;
    }
};
}
