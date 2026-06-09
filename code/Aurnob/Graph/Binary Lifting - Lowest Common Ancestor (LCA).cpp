const ll MAXN=2e5+5;
const ll LOG=log2(1e6);
vector<ll> par(MAXN,-1);
vector<ll> depth(MAXN,0);
vector<vector<ll>> anc(MAXN,vector<ll>(LOG,1));
ll kthanc(ll node, ll k){
    if(depth[node]<k){return -1;}
    loop(i,0,LOG){
        if(k&(1<<i)){node=anc[node][i];}}
    return node;}

void Buildanc(ll root,ll end_node){
    par[root]=root;
    loop(i,0,LOG){
        loop(node,root,end_node+1){
            if(i==0){
                anc[node][i]=par[node];continue;}
            if(node!=root) depth[node]=depth[par[node]]+1;
            anc[node][i]=anc[anc[node][i-1]][i-1];}}}

ll LCA(ll a,ll b){
    if(depth[a]<depth[b]){swap(a,b);}
    ll k=depth[a]-depth[b];
    a=kthanc(a,k);
    if(a==b) return a;
    for(ll i=LOG-1;i>=0;i--){
        if(anc[a][i]!=anc[b][i]){
            a=anc[a][i];b=anc[b][i];}}
    return anc[a][0];}
