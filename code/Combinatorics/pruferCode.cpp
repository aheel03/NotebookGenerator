vector<int> g[N];
int parent[N], degree[N];
// 0-indexed
void dfs(int v) {
    for (int i = 0; i < g[v].size(); i++) {
        int to = g[v][i];
        if (to != parent[v]) {
            parent[to] = v;
            dfs(to);}}}
vector<int> prufer_code(int n) {
    parent[n - 1] = -1;
    dfs(n - 1);
    int ptr = -1;
    for (int i = 0; i < n; i++) {
        degree[i] = (int)g[i].size();
        if (degree[i] == 1 && ptr == -1)
            ptr = i;}
    vector<int> result;
    int leaf = ptr;
    for (int iter = 0; iter < n - 2; iter++) {
        int next = parent[leaf];
        result.push_back(next);
        --degree[next];
        if (degree[next] == 1 && next < ptr)
            leaf = next;
        else {
            ++ptr;
            while (ptr < n && degree[ptr] != 1)
                ++ptr;
            leaf = ptr;}}
    return result;}