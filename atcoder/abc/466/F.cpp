//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    ll X;
    cin >> n >> X;

    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    map<ll,ll,greater<>> mp;
    mp[X+1]++;

    for (int i=1;i<=n;i++){
        while (!mp.empty() && mp.begin()->first>a[i]){
            auto it = mp.begin();
            ll p = it->first/a[i];
            ll q = it->first%a[i];
            mp[a[i]] += p*it->second;
            if (q){
                mp[it->first%a[i]] += it->second;
            }
            mp.erase(it);
        }
    }

    ll res = 0;
    for (auto& [v,c]:mp){
        res += c;
    }
    cout << res-1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    