#include <bits/stdc++.h>
using namespace std;

#define int long long

using ll = long long;
using lld = long double;

const lld pi = acos(-1.0);
const ll INF = 4e18;
const ll mod = 1e9 + 7;

using pll = pair<int,int>;
using vll = vector<int>;
using vpll = vector<pair<int, int>>;
using vvll = vector<vector<int>>;
using mll = map<int,int>;
using hashmap = unordered_map<int,int>;

#define ff first
#define ss second
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define all(v) (v).begin(), (v).end()
#define rall(v) (v).rbegin(), (v).rend()
#define print(v) for(auto &x:v) cout<<x<<' '; cout<<endl
#define sz(v) (int)(v).size()
#define endl '\n'
#define py cout<<"YES"<<endl
#define pn cout<<"NO"<<endl

#ifndef ONLINE_JUDGE
#define dbg(x) cerr << #x << " = " << x << '\n'
#else
#define dbg(x)
#endif


int powerM(int a, int b, int m) {a %= m;int res = 1;while (b > 0) {if (b & 1)res = res * a % m;a = a * a % m;b >>= 1;}return res;}//log(n)

ll inv(ll a){return powerM(a, mod - 2, mod);}

int plusM(int a, int b){return ((a % mod) + (b % mod)) % mod;}
int intoM(int a, int b){return ((a % mod) * (b % mod)) % mod;}
int minusM(int a, int b){return ((a % mod) - (b % mod) + mod) % mod;}
int divideM(int a, int b){return ((a % mod) * inv(b) % mod) % mod;}


/*---------------------------------------------------------------------------
                             _D-One_
---------------------------------------------------------------------------*/

void D_One()
{
    function<return_type(types)> function_name = [&]( parameters ) -> return_type {
        
    };
}

// Main
int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while(t--) D_One();

    return 0;
}