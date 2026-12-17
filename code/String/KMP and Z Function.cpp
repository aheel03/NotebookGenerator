// KMP(s) returns pi[i], the longest proper prefix of s[0..i] that is also its suffix.
// z_function(s) returns z[i], the length of the match between s and s[i..] (z[0] = 0).
// For pattern matching, run either on pattern + '#' + text (separator must be unique).
// KMP reports match ends (pi[i] == pattern.size()), Z reports starts (z[i] == pattern.size()).
// Both use O(n) time and space, where n = s.size().
vector<ll> KMP(string&s){
    ll n=(ll)s.size();vector<ll> pi(n);
    for (int i=1;i<n;i++) {
        int j=pi[i-1];
        while(j>0 && s[i]!=s[j]) j=pi[j-1];
        if(s[i]==s[j])j++;
        pi[i]=j;
    }return pi;}
vector<ll> z_function(string&s){
    ll n=s.size();
    vector<ll> z(n);
    ll l=0,r=0;
    for(ll i=1;i<n;i++){
        if(i<r) z[i]=min(r-i,z[i-l]);
        while(i+z[i]<n && s[z[i]]==s[i+z[i]]) z[i]++;
        if(i+z[i]>r){l=i;r=i+z[i];}
    }return z;}
