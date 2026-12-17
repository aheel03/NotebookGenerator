// Finds LCS of s1 and s2 excluding vr as a substring (lowercase).
// Usage: compute_automaton(vr); memset(dp, -1, sizeof dp);
// mx = func(0, 0, 0); // LCS length
// print(0, 0, 0);    // Prints one valid LCS, modifies mx
// Time & Space: O(|s1| * |s2| * |vr|)
vector<int> prefix_function(string &s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) j++;
        pi[i] = j;}
    return pi;}
int aut[N][26];
void compute_automaton(string s) {
    s += '#';
    int n = (int)s.size();
    vector<int> pi = prefix_function(s);
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
            if (i > 0 && 'a' + c != s[i]) aut[i][c] = aut[pi[i-1]][c];
            else aut[i][c] = i + ('a' + c == s[i]);}}}
string s1, s2, vr;
int dp[N][N][N];
int func(int i, int j, int k){
    if(k == vr.size()) return -200;
    if(i == s1.size() || j == s2.size()) return 0;
    int &ret = dp[i][j][k];
    if(ret != -1) return ret;
    ret = 0;
    if(s1[i] == s2[j]) ret = max(ret, 1 + func(i + 1, j + 1, aut[k][s1[i] - 'a']));
    ret = max({ret, func(i + 1, j, k), func(i, j + 1, k)});
    return ret;}
int mx;
void print(int i, int j, int k){
    if(mx == 0) return;
    if(s1[i] == s2[j]){
        if(func(i + 1, j + 1, aut[k][s1[i] - 'a']) == mx - 1){
            cout << s1[i];
            mx--;
            print(i + 1, j + 1, aut[k][s1[i] - 'a']);return;}}
    if(func(i + 1, j, k) == mx) print(i + 1, j , k);
    else print(i, j + 1, k);}
