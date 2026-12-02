struct p3{
    T X, Y, Z;
    p3() : X(0), Y(0), Z(0) {}
    p3(T a,T b,T c):X(a),Y(b),Z(c){}
    p3 operator+(p3 p){return{X+p.X,Y+p.Y,Z+p.Z};}
    p3 operator-(p3 p){return{X-p.X,Y-p.Y,Z-p.Z};}
    p3 operator*(T d){return{X*d,Y*d,Z*d};}
    p3 operator/(T d){return{X/d,Y/d,Z/d};}
    bool operator==(p3 p){return tie(X,Y,Z)==tie(p.X,p.Y,p.Z);}
    bool operator!=(p3 p){return !operator==(p);}
    friend istream& operator>>(istream&in,p3 &p){return in>>p.X>>p.Y>>p.Z;}
    friend ostream& operator<<(ostream&os,p3 p){return os<<"("<<p.X<<","<<p.Y<<","<<p.Z<<")";}
    friend T operator|(p3 v,p3 w){return v.X*w.X+v.Y*w.Y+v.Z*w.Z;}
    friend p3 operator*(p3 v, p3 w) {
        return {v.Y*w.Z-v.Z*w.Y,
        v.Z*w.X-v.X*w.Z,
        v.X*w.Y-v.Y*w.X};}};
bool eq(double a, double b = 0) {return fabs(a - b) <= eps;}
bool isZero(p3 v) {return abs(v) <= eps;}
T sq(p3 v) {return v|v;}
double abs(p3 v) {return sqrt(sq(v));}
p3 unit(p3 v) {return v/abs(v);}
double angle(p3 v, p3 w) {
    double cosTheta=(v|w)/abs(v)/abs(w);
    return acos(max(-1.0,min(1.0,cosTheta)));}
T orient(p3 p,p3 q,p3 r,p3 s){
    return (q-p)*(r-p)|(s-p);}//+ve -> s above pqr
T orientByNormal(p3 p, p3 q, p3 r, p3 n) {return (q-p)*(r-p)|n;}
struct plane {
    p3 n; T d;
    // From normal n and offset d
    plane(p3 n, T d) : n(n), d(d) {}
    // From normal n and point P
    plane(p3 n, p3 p) : n(n), d(n|p) {}
    // From three non-collinear points P,Q,R
    plane(p3 p, p3 q, p3 r) : plane((q-p)*(r-p), p) {}
    // Will be defined later:
    // - these work with T = int
    T side(p3 p) {return (n|p)-d;}
    double dist(p3 p) {return abs(side(p))/abs(n);}
    plane translate(p3 t) {return {n, d+(n|t)};}
    // - these require T = double
    plane shiftUp(double dist) {return {n, d + dist*abs(n)};}
    p3 proj(p3 p) {return p - n*side(p)/sq(n);}
    p3 refl(p3 p) {return p - n*2*side(p)/sq(n);}
};
struct line3d {
    p3 d, o;
    line3d(p3 p, p3 q) : d(q-p), o(p) {}
    // From two planes p1, p2 (requires T = double)
    line3d(plane p1, plane p2) {
        d = p1.n*p2.n;
        o = (p2.n*p1.d - p1.n*p2.d)*d/sq(d);}
    double sqDist(p3 p) {return sq(d*(p-o))/sq(d);}
    double dist(p3 p) {return sqrt(sqDist(p));}
    bool cmpProj(p3 p, p3 q) {return (d|p) < (d|q);}
    // - these require T = double
    p3 proj(p3 p) {return o + d*(d|(p-o))/sq(d);}
    p3 refl(p3 p) {return proj(p)*2 - p;}
    p3 inter(plane p) {return o - d*p.side(o)/(p.n|d);}
};
p3 zero{0,0,0};
double dist(line3d l1, line3d l2) {
    p3 n = l1.d*l2.d;
    if (n == zero) // parallel
    return l1.dist(l2.o);
    return abs((l2.o-l1.o)|n)/abs(n);}
double smallAngle(p3 v, p3 w) {
    return acos(min(abs(v|w)/abs(v)/abs(w), 1.0));}
double angle(plane p1, plane p2) {
    return smallAngle(p1.n, p2.n);}
bool isParallel(plane p1, plane p2) {
    return p1.n*p2.n == zero;}
bool isPerpendicular(plane p1, plane p2) {
    return (p1.n|p2.n) == 0;}
double angle(line3d l1, line3d l2) {
    return smallAngle(l1.d, l2.d);}
bool isParallel(line3d l1, line3d l2) {
    return l1.d*l2.d == zero;}
bool isPerpendicular(line3d l1, line3d l2) {
    return (l1.d|l2.d) == 0;}
double angle(plane p, line3d l) {
    return M_PI/2 - smallAngle(p.n, l.d);}
bool isParallel(plane p, line3d l) {
    return (p.n|l.d) == 0;}
bool isPerpendicular(plane p, line3d l) {
    return p.n*l.d == zero;}
// centroid of a (possibly non-convex) polygon, 
// assuming that the coordinates are listed in a clockwise or
// counterclockwise fashion.  Note that the centroid is often known as
// the "center of gravity" or "center of mass".
pt centroid(vector<pt> &p) {
    int n = p.size(); pt c(0, 0);
    double sum = 0;
    for (int i = 0; i < n; i++) sum += cross(p[i], p[(i + 1) % n]);
    double scale = 3.0 * sum;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        c = c + (p[i] + p[j]) * cross(p[i], p[j]);}
    return c / scale;}
line3d perpThrough(plane p, p3 o) {return line3d(o, (p3)(o+p.n));}
plane perpThrough(line3d l, p3 o) {return plane(l.d, o);}
//POlygon surface area
p3 vectorArea2(vector<p3> p){ 
    // vector area * 2 (to avoid divisions)
    p3 S = zero;
    for (int i = 0, n = p.size(); i < n; i++)
        S = S + p[i] * p[(i + 1) % n];
    return S;}
double area(vector<p3> p){
    return abs(vectorArea2(p)) / 2.0;}
double volume(vector<vector<p3>> fs) {
    double vol6 = 0.0;
    for (vector<p3> f : fs)
        vol6 += (vectorArea2(f)|f[0]);
    return abs(vol6) / 6.0;}