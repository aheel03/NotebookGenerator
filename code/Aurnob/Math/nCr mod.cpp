// call FACTMOD() in int main()
vll factm(N,1ll);
vll invf(N,1ll);
ll binpow(ll a,ll n,ll m){
    if(n==0) return 1ll;
    ll x=binpow(a,n/2,m);
    if(n&1ll) return (a*((x*x)%m))%m;
    else return (x*x)%m;}
void FACTMOD(ll n,ll m){
    loop(i,2,n)
        factm[i]=(factm[i-1]*i)%m;
    invf[n-1]=binpow(factm[n-1],m-2,m);
    for(ll i=n-1;i>=1;i--)
        invf[i-1]=(invf[i]*i)%m;}
ll nCr(ll n, ll r, ll m) {
    if(r<0 || r>n) return 0ll;
    return factm[n]*invf[r]%m*invf[n-r]%m;}