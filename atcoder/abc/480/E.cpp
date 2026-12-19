//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lll = __int128;

const int N = 19;
const ll INF = 9e18;

void solve(){
    ll n;
    cin >> n;
    ll res = 0;
    for (int len=3;len<=N;len++){
        for (ll s=1;1;s++){
            auto check = [&](ll d){
                ll mul = 1;
                for (int i=1;i<=len;i++){
                    ll v = s+(i-1)*d;
                    if (mul>n/v) return false;
                    mul *= v;
                }
                return mul<=n;
            };

            ll l = 1, r = n/s-s;
            while (l<=r){
                ll mid = l+(r-l>>1);
                if (check(mid)) l = mid+1;
                else r = mid-1;
            }
            if (r<1) break;
            res += r;
        }
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}