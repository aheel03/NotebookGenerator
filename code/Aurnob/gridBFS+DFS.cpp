bool vis[1005][1005];
ll level[1005][1005];
vector<pair<ll,ll>> nodelist;
vector<ll> dx={0,0,1,-1}, dy={-1,1,0,0};
vector<vector<char>> grid(1005,vector<char>(1005,'#')); 
void dfs(ll i, ll j, ll n, ll m){
    if(i<0 || i>=n || j<0 || j>=m) return;
    if(grid[i][j]!='.') return;
    if(vis[i][j]) return;
    vis[i][j]=true;
    loop(k,0,4){
    dfs(dx[k]+i,dy[k]+j,n,m);}}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    pll source_node, dest_node;
    ll n,m;cin>>n>>m;
    loop(i,0,n){
        loop(j,0,m){
        cin>>grid[i][j];
        //if(grid[i][j]=='.') nodelist.pb({i,j});
        if(grid[i][j]=='A') source_node={i,j};
        if(grid[i][j]=='B') dest_node={i,j};}}
    queue<pll> q;
    q.push(source_node);
    while(!q.empty()){
        pll curr_node=q.front();
        q.pop();
        loop(k,0,4){
        ll x=dx[k]+curr_node.ft;
        ll y=dy[k]+curr_node.sc;
        if(x>=0 && x<n && y>=0 && y<m){
        if(!vis[x][y] && (grid[x][y]=='.' || grid[x][y]=='B')){
        q.push({x,y});vis[x][y]=1;
        level[x][y]=level[curr_node.ft][curr_node.sc]+1;}}}}
    ll totallev=level[dest_node.ft][dest_node.sc];
    if(totallev==0){No;return 0;}
    Yes;cout<<totallev<<endl;}
