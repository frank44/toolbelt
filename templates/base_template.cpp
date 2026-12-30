// github.com/frank44/toolbelt — prewritten template
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using i64 = long long;
using i128 = __int128;
using u32 = unsigned;
using u64 = unsigned long long;
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...)
#define trace(...)
#define tret(...)
#define trace_depth(k)
#endif
mt19937_64 mt(chrono::steady_clock::now().time_since_epoch().count());
i64 rng(i64 a, i64 b) { return a + mt()%(b-a+1); } // uniform in [a, b]
template<class T> bool ckmin(T& a, const T& b) { return b < a ? a = b, true : false; }
template<class T> bool ckmax(T& a, const T& b) { return a < b ? a = b, true : false; }

const double PI = acos(-1.0);
const i64 MOD = 1e9 + 7;
const i64 INF = 1e18;

void solve() {

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int numTests = 1;
    //cin >> numTests;
    while (numTests--) {
        solve();
    }
    return 0;
}
