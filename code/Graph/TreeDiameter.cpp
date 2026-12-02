void dfs(int u, int p){
    int mx1 = 0, mx2 = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);int d = f[v] + 1;
        if (d > mx1) swap(d, mx1);
        if (d > mx2) swap(d, mx2);}
    f[u] = mx1;
    diameter = max(diameter, mx1 + mx2);}