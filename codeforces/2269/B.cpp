//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    auto cal = [&](int x){
        int res = 0;
        while (x){
            int d = x%10;
            x/=10;
            res += d*d;
        }
        return res;
    }; 

    vector<bool> vis(n+1,false);
    map<int,int> mp;

    for (int i=1;i<=n;i++){
        int x = a[i];
        for (int t=0;t<1000;t++){
            x = cal(x); 
        }

        mp[x]++;
    }

    ll res = 0;
    for (auto& [v,c]:mp){
        res += (ll)c*(c-1)/2;
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
