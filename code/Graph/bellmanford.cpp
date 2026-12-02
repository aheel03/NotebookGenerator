struct Edge{
    ll from, to, cost;};
ll vertex, edges;         // no. of vertex and edges in the graph
vector<Edge> vec(200005); // store the edges from,to and cost.
vector<ll> dist(200005, INF);
vector<ll> parent(200005, -1);
void Bellman_Ford(){
    dist[1] = 0;
    for (ll i = 1; i < vertex; i++){
    for (Edge it : vec){
    if (dist[it.from] < INF){
    if (dist[it.from] + it.cost < dist[it.to]){
        dist[it.to] = max(dist[it.from] + it.cost, -INF);
        parent[it.to] = it.from;}}}}}
void retrieve_shortest_path(vector<ll> &path){
    if (dist[vertex] == INF)
        return; // NO Path Exist
    for (ll current = vertex; current != -1; current = parent[current]){
        path.push_back(current);}
    reverse(path.begin(), path.end());}
void find_negative_cycle(vector<ll> &path){
    // run this after bellman ford has been run
    ll start = -1;
    for (Edge it : vec){
        if (dist[it.from] < INF){
            if (dist[it.from] + it.cost < dist[it.to]){
                dist[it.to] = dist[it.from] + it.cost;
                start = it.to;
                parent[it.to] = it.from;}}}
    if (start == -1)
            return; // no Negative cycle found so, path is empty
        for (ll times = 0; times < vertex; times++)
            start = parent[start];
        path.push_back(start);
        for(ll current=parent[start];;current=parent[current]){
            path.push_back(current);
            if(current==start)break;}
        reverse(path.begin(),path.end());}