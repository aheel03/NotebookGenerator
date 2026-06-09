#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// Template for ordered set (acts like set but with additional functions)
template <class T> 
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// For ordered multiset (allows duplicates)
template <class T> 
using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
// For ordered set of pairs
ordered_set<pair<int, int>> osp;
// For ordered set with custom comparator
struct custom_compare {
    bool operator() (const pair<int, int>& a, const pair<int, int>& b) const {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;}};
tree<pair<int, int>, null_type, custom_compare, rb_tree_tag, tree_order_statistics_node_update> custom_ordered_set;
//  KEY FUNCTIONS
    os.insert(5);  // Insert element
    os.erase(5);                    // Erase element
    os.find(2)
    *os.find_by_order(0)
    os.order_of_key(2)
    s.erase(s.lower_bound(val), s.upper_bound(val));
gp_hash_table<int, int> fast_map;
gp_hash_table<int, null_type> fast_set;