#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Suffix Automaton (SAM) | SuffixAutomaton A(s); | Positions 1-indexed
// A.check_occur(t)              -> Does t occur in s?
// A.num_of_occur(t)             -> Number of occurrences (overlaps included)
// A.first_occur(t)              -> First starting position, -1 if absent
// A.all_occurrence_positions(t) -> All starting positions (unsorted)
// A.num_of_dif_substr()         -> Number of distinct non-empty substrings
// A.tot_len_of_dif_substr()     -> Sum of lengths of distinct substrings
// A.substr_by_len(s.size())     -> res[i] = # distinct substrings of length i
// A.kth_substring(k)            -> k-th lexicographically smallest distinct substring
// A.kth_substring(k,true)       -> k-th substring including duplicates (1-based)
// A.smallest_cyclic_shift(s)    -> Lexicographically smallest rotation
// A.lon_com_substr(t)           -> Longest common substring of s and t
// A.lon_com_substr_multiple(v)  -> LCS length of all strings (build SAM on v[0])
// A.longest_repeating_substring(s) -> Prints lexicographically smallest longest repeat or -1
// A.display()                   -> Debug states, suffix links and transitions
//
// st[v].len       = Maximum length of substrings represented by state v
// st[v].link      = Suffix link; min length = st[st[v].link].len+1 (v!=0)
// st[v].cnt       = Number of occurrences (endpos size)
// st[v].first_pos = First ending position (1-indexed)
// st[v].cnt_paths = Number of distinct paths including empty path
// order           = States sorted by increasing length
// Build: O(n log σ), Space: O(n), States <= 2n for n>=1
// n = text length, m = pattern length, σ = alphabet size

struct SuffixAutomaton {
    struct State {
        int len, link;
        map<char,int> next;
        int first_pos;
        ll cnt, cnt_paths;
        bool is_clone = false;
        ll cnt_dup = 0;
    };

    vector<State> st;
    vector<vector<int>> inv_link;
    vector<int> order;
    int last;

    SuffixAutomaton(const string &s) {
        st.reserve(2*s.size()+1);
        st.push_back({0,-1,{},0,0,0});
        last=0;

        for(char c:s){
            int cur=st.size();
            st.push_back({st[last].len+1,0,{},st[last].len+1,1,0});

            int p=last;
            while(p!=-1 && !st[p].next.count(c)){
                st[p].next[c]=cur;
                p=st[p].link;
            }

            if(p==-1) st[cur].link=0;
            else{
                int q=st[p].next[c];
                if(st[q].len==st[p].len+1)
                    st[cur].link=q;
                else{
                    // Clone q to split its equivalence class
                    int clone=st.size();
                    st.push_back({st[p].len+1,st[q].link,
                                  st[q].next,st[q].first_pos,0,0,true});

                    while(p!=-1 && st[p].next.count(c)
                          && st[p].next[c]==q){
                        st[p].next[c]=clone;
                        p=st[p].link;
                    }
                    st[q].link=st[cur].link=clone;
                }
            }
            last=cur;
        }

        // Counting sort states by increasing length
        int n=st.size();
        vector<int> cnt(n,0);
        order.resize(n);
        for(int i=0;i<n;i++) cnt[st[i].len]++;
        for(int i=1;i<n;i++) cnt[i]+=cnt[i-1];
        for(int i=n-1;i>=0;i--)
            order[--cnt[st[i].len]]=i;

        // Propagate occurrence counts through suffix links
        for(int i=n-1;i>0;i--){
            int v=order[i];
            st[st[v].link].cnt+=st[v].cnt;
        }

        // DP for k-th substring, distinct and with duplicates
        for(int i=n-1;i>=0;i--){
            int v=order[i];
            st[v].cnt_paths=1;
            st[v].cnt_dup=(v==0 ? 0 : st[v].cnt);
            for(auto [c,u]:st[v].next){
                st[v].cnt_paths+=st[u].cnt_paths;
                st[v].cnt_dup+=st[u].cnt_dup;
            }
        }

        // Inverse suffix link tree for occurrence positions
        inv_link.resize(n);
        for(int i=1;i<n;i++)
            inv_link[st[i].link].push_back(i);
    }

    // Find state representing t, -1 if absent | O(m log σ)
    int get_state(const string &t) const {
        int v=0;
        for(char c:t){
            auto it=st[v].next.find(c);
            if(it==st[v].next.end()) return -1;
            v=it->second;
        }
        return v;
    }

    // Check substring existence | O(m log σ)
    bool check_occur(const string &t) const {
        return get_state(t)!=-1;
    }

    // Number of occurrences including overlaps | O(m log σ)
    ll num_of_occur(const string &t) const {
        if(t.empty()) return st[last].len+1LL;
        int v=get_state(t);
        return v==-1 ? 0 : st[v].cnt;
    }

    // First starting position (1-indexed), -1 if absent
    // O(m log σ)
    int first_occur(const string &t) const {
        int v=get_state(t);
        if(v==-1) return -1;
        return st[v].first_pos-(int)t.size()+1;
    }

    // All 1-indexed starting positions (unsorted)
    // O(m log σ + number of occurrences)
    vector<int> all_occurrence_positions(const string &t) const {
        if(t.empty()){
            vector<int> pos(st[last].len+1);
            iota(pos.begin(),pos.end(),1);
            return pos;
        }
        int cur=get_state(t);
        if(cur==-1) return {};

        vector<int> pos,stk={cur};
        while(!stk.empty()){
            int v=stk.back();
            stk.pop_back();
            if(!st[v].is_clone)
                pos.push_back(st[v].first_pos-(int)t.size()+1);
            for(int u:inv_link[v]) stk.push_back(u);
        }
        // sort(pos.begin(),pos.end()); // If sorted positions needed
        return pos;
    }

    // Number of distinct non-empty substrings | O(1)
    ll num_of_dif_substr() const {
        return st[0].cnt_paths-1;
    }

    // Sum of lengths of all distinct substrings | O(n)
    ll tot_len_of_dif_substr() const {
        ll ans=0;
        for(int i=1;i<(int)st.size();i++){
            ll l=st[st[i].link].len+1;
            ll r=st[i].len;
            ans+=(r-l+1)*(l+r)/2;
        }
        return ans;
    }

    // k-th lexicographically smallest substring (1-indexed)
    // dup=false: distinct, dup=true: include duplicates
    // O(|answer| * σ)
    string kth_substring(ll k,bool dup=false) const {
        ll total=dup ? st[0].cnt_dup : st[0].cnt_paths-1;
        if(k<1 || k>total) return "No such line.";

        string ans;
        int cur=0;
        while(k>0){
            for(auto [c,v]:st[cur].next){
                ll paths=dup ? st[v].cnt_dup : st[v].cnt_paths;
                if(k>paths) k-=paths;
                else{
                    ans+=c;
                    k-=dup ? st[v].cnt : 1;
                    cur=v;
                    break;
                }
            }
        }
        return ans;
    }

    // Lexicographically smallest cyclic rotation | O(n log σ)
    static string smallest_cyclic_shift(const string &s){
        SuffixAutomaton sa(s+s);
        string ans;
        int cur=0;
        for(int i=0;i<(int)s.size();i++){
            auto [c,v]=*sa.st[cur].next.begin();
            ans+=c;
            cur=v;
        }
        return ans;
    }

    // Longest common substring of s and t | O(m log σ)
    string lon_com_substr(const string &t) const {
        int v=0,l=0,best=0,pos=0;
        for(int i=0;i<(int)t.size();i++){
            while(v && !st[v].next.count(t[i])){
                v=st[v].link;
                l=st[v].len;
            }
            auto it=st[v].next.find(t[i]);
            if(it!=st[v].next.end()){
                v=it->second;
                l++;
            }
            if(l>best){
                best=l;
                pos=i;
            }
        }
        return best ? t.substr(pos-best+1,best) : "";
    }

    // Longest common substring LENGTH among all strings
    // Build SAM on str[0], preferably the shortest string
    // O(sum(|str[i]|) log σ + k*n), k = number of strings
    int lon_com_substr_multiple(const vector<string> &str) const {
        if(str.empty()) return 0;
        int n=st.size();
        vector<int> mn(n),mx(n);
        for(int i=0;i<n;i++) mn[i]=st[i].len;

        for(int i=1;i<(int)str.size();i++){
            fill(mx.begin(),mx.end(),0);
            int v=0,l=0;

            for(char c:str[i]){
                while(v && !st[v].next.count(c)){
                    v=st[v].link;
                    l=st[v].len;
                }
                auto it=st[v].next.find(c);
                if(it!=st[v].next.end()){
                    v=it->second;
                    l++;
                }
                mx[v]=max(mx[v],l);
            }

            // Propagate matches to suffix links in decreasing length
            for(int j=n-1;j>0;j--){
                int u=order[j],p=st[u].link;
                mx[p]=max(mx[p],min(mx[u],st[p].len));
            }

            // Keep lengths common to every string processed so far
            for(int j=1;j<n;j++)
                mn[j]=min(mn[j],mx[j]);
        }
        return *max_element(mn.begin(),mn.end());
    }

    // res[i] = number of distinct substrings of length i
    // Pass original string length | O(n)
    vector<ll> substr_by_len(int len) const {
        vector<ll> res(len+2,0);
        for(int i=1;i<(int)st.size();i++){
            int l=st[st[i].link].len+1;
            int r=st[i].len;
            if(l>len) continue;
            res[l]++;
            res[min(r,len)+1]--;
        }
        for(int i=1;i<=len;i++) res[i]+=res[i-1];
        return res;
    }

    // Prints lexicographically smallest longest repeating substring
    // Overlaps allowed, prints -1 if none | O(n)
    void longest_repeating_substring(const string &s) const {
        int n=st.size();
        vector<int> dp(n,0);

        // Longest path using states with frequency >= 2
        for(int i=n-1;i>=0;i--){
            int v=order[i];
            for(auto [c,u]:st[v].next)
                if(st[u].cnt>=2)
                    dp[v]=max(dp[v],1+dp[u]);
        }

        if(!dp[0]){
            cout<<-1;
            return;
        }

        // Greedily reconstruct lexicographically smallest answer
        int v=0;
        while(dp[v]){
            for(auto [c,u]:st[v].next){
                if(st[u].cnt>=2 && dp[v]==dp[u]+1){
                    cout<<c;
                    v=u;
                    break;
                }
            }
        }
    }

    // Debug: state, suffix link, maximum length, transitions
    void display() const {
        cout<<"State : Link, Length, Transitions\n";
        for(int i=0;i<(int)st.size();i++){
            cout<<i<<" : "<<st[i].link<<", "<<st[i].len<<", ";
            for(auto [c,v]:st[i].next)
                cout<<c<<"->"<<v<<" ";
            cout<<'\n';
        }
    }
};
