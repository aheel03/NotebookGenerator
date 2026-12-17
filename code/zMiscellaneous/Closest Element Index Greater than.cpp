// for each element, first index j to the right such that 
// a[j] > a[i]+x in nlogn
vector<int> ans(n, -1);
priority_queue<pair<ll, int>,
               vector<pair<ll, int>>,
               greater<pair<ll, int>>> pq;
for (int i = 0; i < n; i++) {
    while (!pq.empty() && pq.top().first < a[i]) {
        ans[pq.top().second] = i;
        pq.pop();}
    pq.push({a[i] + x, i});}
