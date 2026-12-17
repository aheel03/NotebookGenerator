// Directed Euler path from 1 to n. Input: n m, then m edges u v (1-indexed).
// Call solve() once. Prints the vertex path using every edge once, or IMPOSSIBLE.
// O(n + m) time. Reset globals before reusing.
const int N = 200005;
ll num, edges;
vector<vector<ll>> adj(N);
vector<ll> circuit;
vector<bool> visited(N);
vector<ll> from(N), to(N), outdegree(N), indegree(N);
void eulerpathdirected(ll start){
    vector<ll> path;
    path.push_back(start);
    ll current = start;
    while (!path.empty()){
    if (outdegree[current]){
        path.push_back(current);
        while (visited[adj[current].back()])
            adj[current].pop_back();
        ll edge = adj[current].back(), next = to[edge];
        visited[edge] = 1;
        outdegree[current]--, indegree[next]--;
        current = next;}
    else{
        circuit.push_back(current);
        current = path.back();
        path.pop_back();}}
    reverse(circuit.begin(), circuit.end());}
void solve(){
    cin >> num >> edges;
    for (ll i = 0; i < edges; i++){
        ll u, v;
        cin >> u >> v;
        from[i] = --u;
        to[i] = --v;
        adj[u].push_back(i);
        // adj[v].push_back(i);
        outdegree[u]++;
        indegree[v]++;}
    bool pos = (outdegree[0] == indegree[0] + 1 && indegree[num - 1] == outdegree[num - 1] + 1);
    for (ll i = 1; i < num - 1; i++){
        if (indegree[i] != outdegree[i]){
            pos = 0;}}
    eulerpathdirected(0);
    if (!pos || circuit.size() != edges + 1){
        cout << "IMPOSSIBLE";
        return;}
    for (auto it : circuit)
        cout << it + 1 << " ";
    cout << endl;}
