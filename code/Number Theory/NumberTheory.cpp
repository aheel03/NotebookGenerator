// Create NumberTheory nt(N), then call nt.compute(n, a) with 1 <= a[i] <= n <= N.
// cnt[d] counts values equal to d, cm[d] counts multiples, cd[d] counts divisors.
// gp[d] / lp[d] count unordered index pairs with GCD / LCM exactly d, modulo MOD.
// Results cover d = 1..n. Call clear(previous_n) before reusing.
// O(a.size() + n log n) time, O(N) space.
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
