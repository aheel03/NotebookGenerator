vector<int> topoSort(int n, vector<vector<int>>& adj) {
    vector<int> indeg(n+1, 0), topo;
    queue<int> q;
    for(int u=1; u<=n; u++)
        for(int v : adj[u])
            indeg[v]++;
    for(int i=1; i<=n; i++)
        if(indeg[i]==0)
            q.push(i);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        topo.push_back(u);
        for(int v : adj[u]){
            indeg[v]--;
            if(indeg[v]==0)
                q.push(v);}}
    if(topo.size()!=n)
        return {}; // Cycle exists
    return topo;}