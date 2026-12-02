// rotate the polygon such that the (bottom, left)-most point is at the first position
void reorder_polygon(vector<pt> &p) {
    int pos = 0;
    for (int i = 1; i < p.size(); i++) {
        if (p[i].y < p[pos].y || (sign(p[i].y - p[pos].y) == 0 && p[i].x < p[pos].x)) pos = i;}
    rotate(p.begin(), p.begin() + pos, p.end());}