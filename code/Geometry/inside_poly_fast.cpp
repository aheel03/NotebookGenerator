vector<pt> seq;
pt translation;int n;
//int sgn(long long val) { return val > 0 ? 1 : (val == 0 ? 0 : -1); }
bool lexComp(const pt &l, const pt &r) {
    if (sign(l.x - r.x) != 0)return l.x < r.x;
    return l.y < r.y;}
bool pointInTriangle(pt a, pt b, pt c, pt point) {
    T s1 = abs(cross3(a, b, c));
    T s2 = abs(cross3(point, a, b)) + abs(cross3(point, b, c)) + abs(cross3(point, c, a));
    return sign(s1 - s2) == 0;}
void prepare(vector<pt> &points) {
    n = points.size();
    int pos = 0;
    for (int i = 1; i < n; i++) {
        if (lexComp(points[i], points[pos])) pos = i;}
    rotate(points.begin(), points.begin() + pos, points.end());
    n--;seq.resize(n);
    for (int i = 0; i < n; i++)
        seq[i] = points[i + 1] - points[0];
    translation = points[0];}
bool pointInConvexPolygon(pt point) {
    point = point - translation;
    if (sign(cross(seq[0], point)) != 0 &&
    sign(cross(seq[0], point)) != sign(cross(seq[0], seq[n - 1])))
        return false;
    if (sign(cross(seq[n - 1], point)) != 0 &&
    sign(cross(seq[n - 1], point)) != sign(cross(seq[n - 1], seq[0])))
        return false;
    if (sign(cross(seq[0], point)) == 0)
        return NORM(seq[0]) >= NORM(point);
    int l = 0, r = n - 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        int pos = mid;
        if (sign(cross(seq[pos], point)) >= 0) l = mid;
        else r = mid;}
    int pos = l;
    return pointInTriangle(seq[pos], seq[pos + 1], pt(0, 0), point);}