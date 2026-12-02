const ll Mlog = 20;
const ll maxn = (1LL << Mlog);
void forward1(ll dp[]){ //subsets are added in supersets
    for(ll bit = 0; bit < Mlog; bit++){
    for(ll mask = 0; mask < maxn; mask++){
    if(mask & (1 << bit)){
        dp[mask] += dp[mask ^ (1 << bit)];
        dp[mask] %= M;}}}}
void forward2(ll dp[]){ //supersets are added in subsets
    for(ll bit = 0; bit < Mlog; bit++){
    for(ll mask = maxn - 1; mask >= 0; mask--){
    if(mask & (1LL << bit)){
        dp[mask ^ (1LL << bit)] += dp[mask];
        dp[mask ^ (1LL << bit)] %= M;}}}}
// how many non-empty subsets of these numbers have a union of bits that exactly matches a specified binary target
forward1(freq1);  
for(int i = 0; i < maxn; i++){
    ll numsets = bigmod(2, freq1[i]) % M;
    freq1[i] = (numsets - 1 + M) % M;}
backward1(freq1); // Reverse inner loop of forward1 and subtract instead of adding
cout << freq1[req] << "";