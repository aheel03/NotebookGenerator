 // Description: DSU with parity tracking. Maintains distance parity (even/odd) from root.
 // Useful for bipartite checking and edge parity problems.
 // Time: $O(lpha(N))$ per operation
struct DSUParity {
    vector<int> par, siz, len;
    DSUParity(int n) : par(n + 1), siz(n + 1, 1), len(n + 1, 0) {
        for(int i = 0; i <= n; i++) par[i] = i;}
    pii find(int x) { 
        if(par[x] == x) return {x, 0};
        auto px = find(par[x]);
        par[x] = px.first;
        len[x] = (len[x] + px.second) % 2;
        return {par[x], len[x]};}
    void unite(int x, int y) {
        auto px = find(x);
        auto py = find(y);
        if(siz[px.first] < siz[py.first]) swap(px, py);
        par[py.first] = px.first;
        len[py.first] = (py.second + px.second + 1) % 2;
        siz[px.first] += siz[py.first];}};