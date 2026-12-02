void dfs2(int node, int par, vvi &g){
    vll childs;
    for (auto ch: g[node]){
        if (ch == par) continue;
        childs.pb(ch);}
    ll sz = childs.size();
    if (sz == 0) return;
    vll val(sz), suf(sz), pref(sz);
    FOR(i, 0, sz) val[i] = downDP[childs[i]] + 1;
    suf[sz - 1] = val[sz - 1]; pref[0] = val[0];
    FOR(i, 1, sz) pref[i] = max(val[i], pref[i - 1]);
    FORR(i, sz - 2, 0) suf[i] = max(val[i], suf[i + 1]); 
    FOR(i, 0, sz){
        ll mx = upDp[node];
        i == 0?  : mx = max(mx, pref[i - 1]);
        i == sz - 1? : mx = max(mx, suf[i + 1]);
        upDp[childs[i]] = max(upDp[childs[i]], 1 + mx);
        dfs2(childs[i], node, g);}}