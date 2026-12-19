#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

const ll INF = 9e18;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    vector<int> use;
    vector<bool> V(31,false);

    int res = 0;
    vector<int> b(n+1);
    for (int k=30;k>=0;k--){
        for (int i=0;i<=30;i++) V[i] = false;
        for (auto& v:use) V[v] = true;

        for (int i=1;i<=n;i++){
            b[i] = a[i]>>k<<k;
            for (auto& v:use){
                if (b[i]>>v&1) b[i]^=(1<<v);
            }
        }

        bool ok = true;
        for (int i=2;i<=n;i++){
            ll minn = INF;
            ll x = b[i-1]-1;

            if (b[i-1]==0) continue;

            for (int j=30;j>=0;j--){
                if ((b[i]>>j&1)==0 && (x>>j&1)==0){
                    if (V[j]){
                        minn = min(minn,(ll)b[i]^(1<<j));
                    }
                }
                else if ((b[i]>>j&1)==1 && (x>>j&1)==0){
                    minn = min(minn,(ll)b[i]);
                    break;
                }
                else if ((b[i]>>j&1)==0 && (x>>j&1)==1){
                    if (!V[j]) break;
                    b[i] ^= 1<<j;
                }
            }

            if (minn==INF){
                ok = false;
                break;
            }
            else{
                b[i] = minn;
            }
        }

        if (!ok){
            use.push_back(k);
            res += 1<<k;
        }
    }

    cout << res << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt