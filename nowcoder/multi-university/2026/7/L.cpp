#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long
using i128 = __int128;

void solve() {
    ll n;
    cin >> n;

    ll res = 0;
    for (ll b=1;b*b<=n;b++){
        ll i = (n/b+1)/(b+1);
        res += max(i-1,0ll)*b;
        res += min(b*(b*i+i-1)+b-1,n)-(b*(b*i+i-1))+1;
    }

    cout << res << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt