#include<bits/stdc++.h>
using namespace std;

#define ll long long

mt19937_64 rng(0); // seed is overwritten in main()
inline ll   randi(ll l, ll r)   { return uniform_int_distribution<ll>(l, r)(rng); }
inline double randf(double l, double r) { return uniform_real_distribution<double>(l, r)(rng); }
vector<int> randPerm(int n) {
    vector<int> p(n); iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}
vector<ll> randSorted(int n, ll lo, ll hi) {
    vector<ll> a(n);
    for (auto& x : a) x = randi(lo, hi);
    sort(a.begin(), a.end());
    return a;
}

const int  N    = 10;        // array / string length
const ll   MAXV = 10;       // max element value

// Single array of integers
int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    int n = randi(1, N);
    cout << n << "\n";
    for (int i = 0; i < n; ++i)
        cout << randi(-MAXV, MAXV) << " \n"[i==n-1];
}
//Sorted array 
int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    int n = randi(1, N);
    auto a = randSorted(n, 1, MAXV);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i==n-1];
}
//2-D grid
int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    int R = randi(1, N), C = randi(1, N);
    cout << R << " " << C << "\n";
    for (int i = 0; i < R; ++i) {
    for (int j = 0; j < C; ++j)
    cout << randi(0, MAXV) << " \n"[j==C-1];
    //cout << randi(0, 1); // for binary
    }
}
// Random string over small alphabet {a, b, c}
int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    int n = randi(1, N);
    string s(n, ' ');
    for (char& c : s) c = 'a' + randi(0, 2); // 25 for all
    cout << n << "\n" << s << "\n";
}

// — Random permutation (next permutation, inversion count, etc.)
int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    int n = randi(1, N);
    auto p = randPerm(n);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << p[i] << " \n"[i==n-1];
}

int main(int argc, char* argv[]) {
    rng.seed(atoll(argv[1]));
    // TODO: replace with your problem's input format
    int n = randi(1, N);
    cout << 1 << endl;
    cout << n << "\n";
    for (int i = 0; i < n; ++i)
        cout << randi(1, MAXV) << " \n"[i == n-1];
}