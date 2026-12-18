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

void solve(){
    int n;
    cin>>n;
    vector<pair<int,int>>intervals(n);
    for(auto &[l,r]:intervals)cin>>l>>r;

    sort(all(intervals));
    dbg(intervals);

    priority_queue<int,vector<int>,greater<int>>pq;
    for(auto [l,r]:intervals){
        if(!pq.empty()&&pq.top()<=1){
            pq.pop();
        }
        pq.push(r);
        dbg(make_pair(l,r),pq);
    }
    cout<<sz(pq)<<"\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t; // Comment out for single-testcase problems
    while(t--){
        solve();
    }
}