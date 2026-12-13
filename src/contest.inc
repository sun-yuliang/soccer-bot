/// When both sides can kick now, the referee combines the vectors. Search joint responses near the board.
namespace tl {
struct Contest {
    static Duo plain(const Field &s){
        Duo d;
        for(int i=0;i<2;i++){
            if(s.ready(i))d.u[i].k=V{W-s.b.p.x,C-s.b.p.y}.unit(800);
            else d.u[i].a=arrive(s.p[i],{s.b.p.x+1300,C});
        }
        return d;
    }
    static Duo option(const Field&s,int index){
        if(!index)return plain(s);
        int foot=s.ready(0)?0:1,other=foot^1;
        V ball=s.b.p;
        int way=ball.y<C?1:-1;
        Duo d;
        auto &p=s.p[other];
        V kick;
        if(index==1)kick={};
        else if(index==2)kick=(drift(p,1)-ball).unit(800);
        else if(index==3)kick=V{0,800*way};
        else if(index==4)kick=V{800,0};
        else{
            int id=index-5;
            kick=tab.dirs[(id%24)*2].unit(id>=24?465:800);
            kick.y*=way;
        }
        d.u[foot].k=kick;
        V target=project(ball+kick);
        d.u[other].a=accel(target-drift(p,2));
        if(s.ready(other))d.u[other].k=kick;
        return d;
    }
    static Duo counter(const Field &s,int k){
        Duo q;
        int lead=s.p[2].p.x<=s.p[3].p.x?2:3;
        if(!s.ready(lead))lead^=1;
        if(k==0){
            auto a=plain(s.mirror());
            for(auto &d:a.u){d.k.x*=-1;d.a.x*=-1;}
            return a;
        }
        int way=s.b.p.y<C?1:-1;
        int j=lead-2;
        V kick;
        if(k<10){
            kick=tab.dirs[(48+3*(k-5))%48].unit(800);
            kick.y*=way;
            q.u[j^1].a=V{16,37*way};
            q.u[j].k=kick;
        }else if(k==10||k==11){
            kick=V{-122,-way*790};
            q.u[j].k=kick;if(k==11)q.u[j^1].k=kick;
        }else if(k==12){
            q.u[j].k={-800,0};
        }else if(k==13){
            q.u[j^1].a=V{0,40*way};
            q.u[j].k=(s.p[lead^1].p-s.b.p+V{0,370*way}).cap(800);
        }else if(k==14){
            q.u[j].k=V{0,-way*800};
        }else if(k==15){
            q.u[j].k=V{-390,way*696};
        }else if(k==16){
            q.u[j].k=V{-760,way*245};
        }
        return q;
    }
    static double assess(Field s,const Duo &d,const Duo &q,int depth){
        Cmd c[4]={d.u[0],d.u[1],q.u[0],q.u[1]};
        int goal=step(s,c);if(goal)return goal*1800.;
        int closest[2]={99,99};double pad[2]={0,0};
        V initial=s.b.p,area=initial;
        int age=0;
        for(;age<=depth;age++){
            for(int i=0;i<4;++i){
                auto &p=s.p[i];int j=i/2;
                if(closest[j]<age)continue;
                int margin=500+tab.radius[age]-dist(p.p,s.b.p);
                bool foot=!p.cd;
                if(margin>=0&&foot){
                    closest[j]=age;pad[j]=max(pad[j],.475*min(240,margin));
                }else if(age>0&&margin>=50)pad[j]=max(pad[j],32.);
            }
            if(min(closest[0],closest[1])+3<=age)break;
            if(age==depth)break;
            s.b.p=s.b.p+s.b.v;goal=finish(s.b);
            if(goal){
                if(closest[0]>age&&closest[1]>age)return goal*1540.;
                break;
            }
            if(min(closest[0],closest[1])>age)area=s.b.p;
            for(auto &p:s.p)travel(p,{});
        }
        int l=closest[0],r=closest[1];
        double bonus=.013*(area.x-6000)+.007*(initial.x-6000);
        if(l==r)return bonus+pad[0]-pad[1];
        int t=min(l,r);
        double w=t==0?860:t==1?661:t<4?487:t<8?359:255;
        return (l<r?1.:-1.)*(w+min(3,abs(r-l))*52)+.6*(pad[0]-pad[1])+bonus;
    }
    static int choose(const Field &s,int style,int depth,int risk){
        Duo enemy[18];
        for(int k=0;k<18;k++)enemy[k]=counter(s,k);
        int best=0;double high=-1e9;
        for(int i=0;i<53;i++){
            if(i&&Deadline::late(2870))break;
            auto d=option(s,i);
            double score=0,worst=1e6,total=0;
            for(int k=0;k<18;k++){
                double value=assess(s,d,enemy[k],depth);
                double weight=k==0?7:k<10?1:k<12?4:2;
                if(style==2)weight=k==0?2:k<6?4:k<10?1:k==14?2:1;
                if(style==3)weight=k==0||k==10||k==11?7:1;
                if(style==4)weight=1;
                if(style==5)weight=k==0?4:k<=5?3:k==11?6:k<10?1:1.5;
                if(style==6)weight=k==0?2:k<6?3:k<=11?1:k>=15?3:2;
                worst=min(worst,value);score+=weight*value;total+=weight;
            }
            score=score/total+.01*risk*worst;
            if(!i)score+=26;
            if(score>high){high=score;best=i;}
        }
        return best;
    }
};
}
