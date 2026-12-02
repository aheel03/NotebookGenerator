// Description: Number theory utilities for computing GCD/LCM pair counts.
// Computes gp[i] = pairs with gcd=i, lp[i] = pairs with lcm=i.
// Time: $O(N \log N)$
const int MOD = 1e9 + 7;
struct NumberTheory {
    using ll = long long;
    vector<int> cnt;
    vector<ll> cm, cd, gp, lp;
    NumberTheory(int N) {
        cnt.resize(N + 1); cm.resize(N + 1); cd.resize(N + 1);
        gp.resize(N + 1); lp.resize(N + 1);}
    void compute(int n, const vector<int>& a) {
        for (int x : a) if (x <= n) cnt[x]++;
        for (int i = 1; i <= n; ++i) 
            for (int j = i; j <= n; j += i) 
                cm[i] += cnt[j], cd[j] += cnt[i];
        for (int i = n; i >= 1; --i) {
            gp[i] = (cm[i] * (cm[i] - 1)) / 2 % MOD;
            for (int j = 2 * i; j <= n; j += i) 
                gp[i] = (gp[i] - gp[j] + MOD) % MOD;}
        for (int i = 1; i <= n; ++i) 
            lp[i] = (cd[i] * (cd[i] - 1)) / 2 % MOD;
        for (int i = 1; i <= n; ++i) 
            for (int j = 2 * i; j <= n; j += i) 
                lp[j] = (lp[j] - lp[i] + MOD) % MOD;}
    void clear(int n) {
        for (int i = 1; i <= n; ++i) 
            cnt[i] = cm[i] = cd[i] = gp[i] = lp[i] = 0;}};