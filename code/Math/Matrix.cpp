const ll N = 2e5 + 1;
using Matrix = vector<vector<ll>>;
ll binpow(ll a,ll n,ll m){
    if(n==0) return 1ll;
    ll x=binpow(a,n/2,m);
    if(n&1ll) return (a*((x*x)%m))%m;
    else return (x*x)%m;}
ll modInverse(ll n,ll m){
    return binpow(n,m-2,m);}
//optional MOD
Matrix multiply(const Matrix &A, const Matrix &B, ll MOD = -1) {
    // A = n x p
    // B = p x m
    int n = A.size();
    int m = B[0].size();
    int p = B.size();
    Matrix C(n, vector<ll>(m, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
        for (int k = 0; k < p; k++) {
        C[i][j] += A[i][k] * B[k][j];
        if (MOD != -1) C[i][j] %= MOD;}}}
    return C;}
// Identity matrix of size n
Matrix identity(ll n) {
    Matrix I(n, vector<ll>(n, 0));
    for (ll i = 0; i < n; i++) I[i][i] = 1;
    return I;}
// Fast exponentiation of matrix A^power with optional modulo
Matrix matrix_power(Matrix A, ll power, ll MOD=-1){
    ll n = A.size();
    Matrix result = identity(n);
    while(power>0) {
        if(power&1){
            result = multiply(result, A, MOD);}
        A = multiply(A, A, MOD);
        power/=2;}
    return result;}
// Computes the determinant of matrix A under modulo MOD
ll determinant(Matrix A, ll MOD) {
    int n = A.size();ll det = 1;
    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int j = i + 1; j < n; j++) {
            if (A[j][i] != 0) {
                pivot = j;
                break;}}
        if (pivot != i) {
            swap(A[i], A[pivot]);
            det = (MOD - det) % MOD; }
        if (A[i][i] == 0) return 0;
        det = (det * A[i][i]) % MOD;
        ll inv = modInverse(A[i][i], MOD);
        for (int j = i + 1; j < n; j++) {
            ll factor = (A[j][i] * inv) % MOD;
            for (int k = i; k < n; k++) {
                A[j][k] = (A[j][k] - factor * A[i][k]) % MOD;
                if (A[j][k] < 0) A[j][k] += MOD;}}}
    return (det % MOD + MOD) % MOD;}
// Computes the inverse of matrix A under modulo MOD
// Returns an empty matrix if A is not invertible (singular)
Matrix inverse(Matrix A, ll MOD) {
int n = A.size();
Matrix inv = identity(n);
for (int i = 0; i < n; i++) {
    int pivot = i;
    for (int j = i + 1; j < n; j++) {
        if (A[j][i] != 0) {
            pivot = j;
            break;}}
    if (A[pivot][i] == 0) return {}; 
    if (pivot != i) {
        swap(A[i], A[pivot]);
        swap(inv[i], inv[pivot]);}
    ll invPivot = modInverse(A[i][i], MOD);
    for (int j = 0; j < n; j++) {
        A[i][j] = (A[i][j] * invPivot) % MOD;
        inv[i][j] = (inv[i][j] * invPivot) % MOD;}
    for (int j = 0; j < n; j++) {
        if (i != j) {
        ll factor = A[j][i];
        for (int k = 0; k < n; k++) {
            A[j][k] = (A[j][k] - factor * A[i][k]) % MOD;
            if (A[j][k] < 0) A[j][k] += MOD;
            inv[j][k] = (inv[j][k] - factor * inv[i][k]) % MOD;
            if (inv[j][k] < 0) inv[j][k] += MOD;}}}}
return inv;}