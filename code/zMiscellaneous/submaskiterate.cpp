// Description: Iterate through all submasks of each mask from 0 to $2^n-1$.
// For each mask m, iterates through all s where s is a subset of m (s AND m = s).
// Time: $O(3^n)$
for (int m=0; m<(1<<n); ++m)
    for (int s=m; s; s=(s-1)&m)
 ... s and m ...