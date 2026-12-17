//#define x first #define y second
pair<int, int> extendedEuclid(int a, int b) { // returns x, y | ax + by = gcd(a,b)
    if(b == 0) return pair<int, int>(1, 0);
    else {
        pair<int, int> d = extendedEuclid(b, a % b);
        return pair<int, int>(d.y, d.x - d.y * (a / b));}} 
