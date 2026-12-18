#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#if (defined(_MSVC_LANG) && _MSVC_LANG >= 202002L) || __cplusplus >= 202002L
#include "debug.h"
#else
#define dbg(...)
#define dbg2d(...)
#endif
#else
#define dbg(...)
#define dbg2d(...)
#endif

using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

void solve() {
    vector<vector<int>>dp={{0,1,2},{1,2,3}};
    dbg2d(dp);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
   // cin >> t; // Comment out for single-testcase problems
    while (t--) {
        solve();
    }
    return 0;
}
