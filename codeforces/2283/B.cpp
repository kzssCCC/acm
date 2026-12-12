//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    int minn = inf;
    for (int i=1;i<=n;i++){
        int cnt = 0;
        for (int j=1;j<=n;j++){
            if (i==j) continue;
            if (a[j]%a[i]){
                cnt++;
            }
        }

        minn = min(minn,cnt);
    }

    cout << minn << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}