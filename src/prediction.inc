/// Read 19 bits per Unicode scalar, reconstruct the canonical code and expand each layer once at startup.
namespace tl {
struct Unpack{
    vector<unsigned char> bytes;size_t at=0;
    Unpack(const char32_t*s,size_t n){
        unsigned cache=0;int bits=0;
        auto readBit=[&](){
            if(!bits){
                unsigned u=unsigned(*s++)-0x40000;
                cache=u-2*(u>>16);bits=19;
            }
            return int(cache>>(--bits)&1U);
        };
        int lengths[256]{},edges[512][2]{},nodes=1;
        for(int &len:lengths)for(int k=0;k<5;k++)len=len*2+readBit();
        unsigned word=0;
        for(int len=1;len<=30;len++){
            word<<=1;
            for(int value=0;value<256;value++)if(lengths[value]==len){
                    int at=0;
                    for(int pos=len-1;pos>=0;pos--){
                        int &next=edges[at][(word>>pos)&1U];
                        if(!pos)next=~value;
                        else if(!next)next=nodes++;
                        at=next;
                    }
                    ++word;
                }
        }
        bytes.reserve(n);
        while(bytes.size()<n){
            int k=0;
            do{k=edges[k][readBit()];}while(k>0);
            bytes.push_back((unsigned char)~k);
        }
    }
    void get(void *v,size_t n){memcpy(v,bytes.data()+at,n);at+=n;}
};
template<int N,int H>struct Linear {
    alignas(32) float w[N][H],b[H];
    void read(Unpack &raw){
        float s[H];raw.get(s,sizeof(s));raw.get(b,sizeof(b));
        for(int j=0;j<H;j++)for(int i=0;i<N;i++){
                signed char k;raw.get(&k,1);w[i][j]=s[j]*k;
            }
    }
    void apply(const float *__restrict x,float *__restrict y,bool relu)const{
        copy_n(b,H,y);
        for(int i=0;i<N;i++){
            if(x[i]==0)continue;
            for(int j=0;j<H;j++)y[j]+=w[i][j]*x[i];
        }
        if(relu)for(int j=0;j<H;j++)y[j]=max(y[j],0.f);
    }
};
}
/// Predict both opponents in their own coordinate system. Convert acceleration and 4/8/12-step knots back.
// @model tracking
namespace tl {
void tracker(const Field &s,const V *prev,Opp *opp){
    Field a=s.mirror();
    float x[68],z[16];int n=0;
    auto vec=[&](V p,double r){x[n++]=p.x/r;x[n++]=p.y/r;};
    V off{6000,C};
    vec(a.b.p-off,4000);vec(a.b.v,500);
    for(auto p:a.p){x[n++]=(p.p.x-6000)/5000.f;x[n++]=(p.p.y-C)/4000.f;vec(p.v,350);}
    for(auto p:a.p)x[n++]=p.cd*.2f;
    for(int i=0;i<4;i++)vec({-prev[i^2].x,prev[i^2].y},40);
    for(auto p:a.p)vec(p.p-a.b.p,4000);
    for(auto p:a.p)vec(p.v-a.b.v,700);
    for(auto p:a.p)x[n++]=(p.p-a.b.p).len()/5000;
    for(auto p:a.p)x[n++]=clamp(((p.p-a.b.p).len()-500)/800.,-1.,1.);
    for(int u=0;u<2;u++)for(int i=0;i<4;i++)for(int j=i+1;j<4;j++){
                double d=(a.p[i].p-a.p[j].p).len();
                x[n++]=u?clamp((d-600)/1000.,-1.,1.):d/5000;
            }
    tracking.run(x,z);
    for(int j=0;j<2;j++){
        V next{-ir(40*z[2*j]),ir(40*z[2*j+1])};
        opp[j].build(s.p[j+2],next.cap(40));
        V knot[4]={s.p[j+2].p};
        for(int i=1;i<=3;i++){
            double d=40*tab.thrust[4*i];
            knot[i]=project(drift(s.p[j+2],4*i)+V{-ir(z[4*i+2*j]*d),ir(z[4*i+2*j+1]*d)});
        }
        for(int t=1;t<=DEPTH;t++){
            int i=min((t-1)/4,2);
            opp[j].guess[t]=project(knot[i]+(knot[i+1]-knot[i]).scale(t-4*i,4));
        }
    }
}
}
