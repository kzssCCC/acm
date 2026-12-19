#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

void solve() {
    int n;
    cin >> n;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    vector<vector<int>> cnt(31,vector<int>(4));
    for (int i=1;i<=n;i++){
        for (int j=0;j+1<30;j++){
            int b1 = a[i]>>(j+1)&1;
            int b2 = a[i]>>j&1;
            int v = (b1<<1)|b2;
            cnt[j][v]++;
        }
        if (a[i]>>29&1){
            cnt[29][1]++;
        }
        else{
            cnt[29][0]++;
        }
    }

    int m;
    cin >> m;
    while (m--){
        int op,x;
        cin >> op >> x;
        for (int j=0;j+1<30;j++){
            int b1 = x>>(j+1)&1;
            int b2 = x>>j&1;
            int v = (b1<<1)|b2;
            vector<int> temp(4);
            for (int u=0;u<4;u++){
                int nu;
                if (op==1){
                    nu = u&v;
                }
                else if (op==2){
                    nu = u|v;
                }
                else{
                    nu = u^v;
                }
                temp[nu] += cnt[j][u];
            }
            cnt[j] = temp;
        }
        {
            int v = x>>29&1;
            vector<int> temp(4);
            for (int u=0;u<=1;u++){
                int nu;
                if (op==1){
                    nu = u&v;
                }
                else if (op==2){
                    nu = u|v;
                }
                else{
                    nu = u^v;
                }
                temp[nu] += cnt[29][u];
            }
            cnt[29] = temp;
        }

        int res = 0;
        for (int j=0;j+1<30;j++){
            res -= cnt[j][3];
            for (int u=0;u<4;u++){
                if (u&1){
                    res += cnt[j][u];
                }
            }
        }
        res += cnt[29][1];
        cout << res << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(true);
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