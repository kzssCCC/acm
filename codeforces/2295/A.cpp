//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1);
    int minn = inf;
    int pos = -1;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        int x = (a[i]-1)%3+1;
        if (x==1 || x==3){
            if (a[i]<minn){
                minn = a[i];
                pos = a[i];
            }
        }
    }
    cout << pos << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}