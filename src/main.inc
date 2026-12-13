/// Both processes plan for both players but emit only their own command. The message field stays zero.
#ifndef LOCAL_MATCH
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    string line;
    for(int i=0;i<7;i++)if(!getline(cin,line))return 0;
    soccer::Obs o{};istringstream(line)>>o.idx;
    tl::Team team;
    while(cin>>o.t>>o.left>>o.my_score>>o.opp_score>>o.mate_msg>>o.bx>>o.by>>o.bvx>>o.bvy){
        for(auto &p:o.pl)if(!(cin>>p.x>>p.y>>p.vx>>p.vy>>p.cd))return 0;
        auto a=tl::output(team.act(o).u[o.idx]);
        cout<<a.ax<<' '<<a.ay<<' '<<a.kx<<' '<<a.ky<<" 0\n"<<flush;
    }
}
#endif
