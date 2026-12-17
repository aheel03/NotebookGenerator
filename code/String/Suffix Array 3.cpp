// Suffix Array + Kasai LCP + Sparse Table + Pattern Search
// 0-indexed. All ranges are [l,r) (r excluded).
// SuffixArray A(s);                       // O(n log n)
// A.sa[i]   = starting position of i-th smallest suffix
// A.rank[i] = rank of suffix starting at i
// A.lcp[i]  = LCP of sa[i] and sa[i+1], lcp[n-1]=0
// A.common(i,j)                           // LCP of suffixes i,j, O(1)
// auto [l,r] = A.range(pos,len);          // Find s.substr(pos,len), O(log n)
// auto [l,r] = A.range("abc");            // External pattern, O(m log n)
// Count = r-l; Exists = l<r; First/Last SA rank = l,r-1
// for(int i=l;i<r;i++) cout<<A.sa[i]<<" "; // All occurrence positions
// Distinct substrings = 1LL*n*(n+1)/2 - accumulate(A.lcp.begin(),A.lcp.end(),0LL)
// Longest repeated substring length = *max_element(A.lcp.begin(),A.lcp.end())
// Build: O(n log n) time & space. Supports arbitrary byte strings.
// QUICK USAGE:
// string s="banana";
// SuffixArray A(s);

// cout<<A.common(1,3)<<endl; // 3 ("ana")

// auto [l,r]=A.range("ana");
// cout<<r-l<<endl;           // 2 occurrences

// for(int i=l;i<r;i++)
//     cout<<A.sa[i]<<" ";    // 3 1

// auto [x,y]=A.range(1,3);  // Same as searching "ana"
// cout<<y-x<<endl;           // 2

// auto [a,b]=A.range("xyz");
// cout<<(a<b)<<endl;         // 0 (doesn't exist)
struct SuffixArray {
    string s;
    int n;
    vector<int> sa, rank, lcp;
    vector<vector<int>> st;

    SuffixArray(string t): s(move(t)), n(s.size()),
        sa(n+1), rank(n+1), lcp(n) {

        // Build SA: doubling + counting sort, sentinel at n
        int N=n+1, m=257;
        vector<int> p(N), r(N), cnt(max(N,m));
        for(int i=0;i<n;i++) rank[i]=(unsigned char)s[i]+1;
        iota(p.begin(),p.end(),0);

        for(int h=0;h<N;h=h?2*h:1){
            fill(cnt.begin(),cnt.begin()+m,0);
            for(int x:rank) cnt[x]++;
            partial_sum(cnt.begin(),cnt.begin()+m,cnt.begin());
            for(int i=N-1;i>=0;i--)
                sa[--cnt[rank[p[i]]]]=p[i];

            // Assign new ranks
            m=1; r[sa[0]]=0;
            for(int i=1;i<N;i++){
                int a=sa[i-1], b=sa[i];
                m+=rank[a]!=rank[b] ||
                   rank[(a+h)%N]!=rank[(b+h)%N];
                r[b]=m-1;
            }
            rank.swap(r);
            if(m==N) break;
            int d=h?2*h:1;
            for(int i=0;i<N;i++) p[i]=(sa[i]+N-d)%N;
        }
        sa.erase(sa.begin()); // Remove sentinel
        rank.resize(n);
        for(int i=0;i<n;i++) rank[sa[i]]=i;

        // Kasai LCP: O(n)
        for(int i=0,k=0;i<n;i++){
            int a=rank[i];
            if(a==n-1){k=0; continue;}
            int j=sa[a+1];
            while(i+k<n && j+k<n && s[i+k]==s[j+k]) k++;
            lcp[a]=k;
            if(k) k--;
        }

        // Sparse table for range minimum
        st.push_back(lcp);
        for(int h=1;2*h<=n;h*=2){
            vector<int> v(n-2*h+1);
            auto &u=st.back();
            for(int i=0;i+2*h<=n;i++)
                v[i]=min(u[i],u[i+h]);
            st.push_back(move(v));
        }
    }

    // LCP of suffixes starting at ORIGINAL positions i,j
    int common(int i,int j) const {
        if(i==j) return n-i;
        int a=rank[i], b=rank[j];
        if(a>b) swap(a,b);
        int k=31-__builtin_clz(b-a);
        return min(st[k][a],st[k][b-(1<<k)]);
    }

    // Occurrences of s.substr(pos,len), 1 <= len <= n-pos
    pair<int,int> range(int pos,int len) const {
        int l=rank[pos], r=l;
        for(int k=(int)st.size()-1;k>=0;k--){
            int d=1<<k;
            if(l>=d && st[k][l-d]>=len) l-=d;
            if(r+d<n && st[k][r]>=len) r+=d;
        }
        return {l,r+1};
    }

    // Occurrences of external pattern p
    pair<int,int> range(const string &p) const {
        auto bound=[&](int upper){
            int l=0,r=n;
            while(l<r){
                int m=(l+r)/2;
                if(s.compare(sa[m],p.size(),p)<upper) l=m+1;
                else r=m;
            }
            return l;
        };
        return {bound(0),bound(1)};
    }
};
