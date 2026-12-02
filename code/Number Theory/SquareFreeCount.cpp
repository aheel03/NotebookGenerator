//Description: Count square-free integers up to n using Mobius inversion.
//Time: $O(\sqrt{n})$
//Usage: ll cnt = squarefree_count(n, presum); // presum[i] = prefix sum of mobius
ll squarefree_count(ll n, vector<ll>& presum) {
    ll ans = 0, r = 0;
    for (ll l = 1; l * l <= n; l = r + 1) {
        r = sqrt(n / (l * l));
        ans+=(n/(l*l))*(presum[r]-presum[l-1]);}
    return ans;}