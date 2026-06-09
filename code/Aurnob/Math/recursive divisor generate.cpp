vector<ll> SPF(N,0ll);
vector<ll> primes;
void BuildSPF(){
    for(ll i=2;i<N;i++){
        if(SPF[i]==0){
            SPF[i]=i;
            primes.push_back(i);}
        for(ll j=0;i*primes[j]<N;j++) {
            SPF[i*primes[j]]=primes[j];
            if (primes[j]==SPF[i]) break;}}}
bool is_prime(ll n){
    if(n==0) return false;
    return (SPF[n]==n);}
void divisor_generate(ll idx, ll current_divisor,
                    vector<pair<ll,ll>>& factors,
                    vector<ll>& result){
    if(idx==factors.size()){
        result.push_back(current_divisor);return;}
    auto [p,exp]=factors[idx];
    ll p_pow=1;
    for(ll i=0;i<=exp;i++){
        divisor_generate(idx+1,p_pow*current_divisor,factors,result);
        p_pow*=p;}}
vector<ll> get_divisors(ll n){
    if(n==1) return {1};
    vector<ll> divisors;
    vector<pair<ll,ll>> factors;
    while(n>1){
        ll p=SPF[n];ll cnt=0;
        while(n%p==0){n/=p;cnt++;}
        factors.push_back({p,cnt});}
    divisor_generate(0,1,factors,divisors);
    sort(divisors.begin(),divisors.end());
    return divisors;}