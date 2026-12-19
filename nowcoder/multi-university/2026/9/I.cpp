#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;

#define endl '\n'
#define LL long long

void solve() {
    ll x,a,b;
    cin >> x >> a >> b;

    if (a==1){
        cout << (x+b-1)/b << '\n';
        return;
    }

    auto check = [&](ll lim){
        ll l=1,r=lim;
        auto cal = [&](ll mid){
            ll A = mid*(a-1);
            ll last = min(lim-mid,A);
            i128 res = (i128)(1+mid)*mid/2*a-(i128)mid*(mid-1)/2+((i128)2*A-last+1)*last/2+(i128)b*(lim-mid);
            return res;
        };

        for (int i=0;i<=lim;i++){
            if (cal(i)>=x) return true;
        }
        return false;
    };

    ll l=1,r=1e9;
    while (l<=r){
        ll mid = l+r >> 1;
        if (check(mid)){
            r = mid-1;
        }
        else{
            l = mid+1;
        }
    }

    cout << l << '\n';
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