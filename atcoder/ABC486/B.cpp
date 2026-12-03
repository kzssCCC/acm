//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    while (m--){
        int x,y;
        cin >> x >> y;
        for (int i=1;i<=n;i++){
            if (a[i]==x){
                a[i] = y;
                break;
            }
        }
    }

    sort(a.begin()+1,a.end());
    for (int i=1;i<=n;i++){
        cout << a[i] << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}