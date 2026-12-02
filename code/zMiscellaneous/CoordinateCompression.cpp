//2-line version:
sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());


//faisal:
sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    auto compress = [&](ll val) -> ll {
        return lower_bound(v.begin(), v.end(), val) - v.begin();
    };


// kivabe kaj koray
struct Compression{
    vector<ll> vals;
    void build(const vector<ll>& a){
        vals=a;
        sort(vals.begin(),vals.end());
        vals.erase(unique(vals.begin(),vals.end()),vals.end());}
    int get(ll x){
        return lower_bound(vals.begin(),vals.end(),x)-vals.begin();}
    ll rev(int i){
        return vals[i];}
    vector<int> compress_array(const vector<ll>& a){
        vector<int> res(a.size());
        for(int i=0;i<a.size();i++)
            res[i]=get(a[i]);
        return res;}
    pair<int,int> get_range(ll l,ll r){
        int L=lower_bound(vals.begin(),vals.end(),l)-vals.begin();
        int R=upper_bound(vals.begin(),vals.end(),r)-vals.begin()-1;
        if(L>R) return {-1,-1};
        return {L,R};}};