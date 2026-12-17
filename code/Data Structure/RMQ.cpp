// Sparse Table | 0/1-indexed (same as input) | Inclusive [l,r]
// RMQ<ll> st(a); st.query(l,r);
// combine must be associative & idempotent (min, max, gcd, AND, OR)
// Does NOT support sum, XOR or product with overlapping queries.
// Static array | Build & Space O(n log n), Query O(1)
// for index: a[i]={arr[i],i};
template<class T> struct RMQ{
    vector<vector<T>> st;

    T combine(const T &a,const T &b) const {
        return min(a,b);}

    RMQ(const vector<T> &a):st(1,a){
        int n=a.size();
        for(int k=1;(1<<k)<=n;k++){
            st.emplace_back(n-(1<<k)+1);
            for(int i=0;i<(int)st[k].size();i++)
                st[k][i]=combine(st[k-1][i],st[k-1][i+(1<<(k-1))]);
        }
    }

    T query(int l,int r) const {
        int k=31-__builtin_clz(r-l+1);
        return combine(st[k][l],st[k][r-(1<<k)+1]);
    }
};
