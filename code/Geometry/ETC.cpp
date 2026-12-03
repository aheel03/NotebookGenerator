//segment-point distance
double segPoint(pt a, pt b, pt p){
    if (a != b){
        line l(a, b);
        if (l.cmpProj(a,p) && l.cmpProj(p,b)) return l.dist(p);}
    return min(abs(p-a),abs(p-b));}
// segment-segment proper intersection
bool properInter(pt a, pt b, pt c, pt d, pt &out){
    double oa = orient(c, d, a),
           ob = orient(c, d, b),
           oc = orient(a, b, c),
           od = orient(a, b, d);
    if (oa*ob<0 && oc*od<0){
        // ** caution!!!
        out = (a*(T)ob-b*(T)oa)/(T)(ob-oa); 
        return true;}
    return false;}
//segment-segment distance
double segSeg(pt a, pt b, pt c, pt d){
    pt dummy;
    if (properInter(a, b, c, d, dummy)) return 0;
    return min({segPoint(a, b, c), segPoint(a, b, d),
                segPoint(c, d, a), segPoint(c, d, b)});}
//slope between two points
pair<ll,ll> gib_slope(pt A,pt B){
    ll up=A.y-B.y;
    ll down=A.x-B.x;
    ll g=__gcd(abs(up),abs(down));
    if(down<0){
        up*=-1;
        down*=-1;}
    return make_pair(up/g,down/g);}
bool in_rect(ll L,ll W,pt p){
    if(p.x<L && p.x>0 && p.y<W && p.y>0) return true;
    else return false;}