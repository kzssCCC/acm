//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,k;
    cin >> n >> k;
    vector<ll> X(n+1),H(n+1),f(n+1);
    map<ll,set<int>> mp;
    for (int i=1;i<=n;i++){
    	cin >> X[i] >> H[i];
        f[i] = X[i]+H[i];
        mp[f[i]].insert(i);
    }
    if (f[1]>=f[n]){
        cout << 0 << "\n";
        return;
    }
    if (f[1]+1>=f[n]){
        cout << 1 << '\n';
        return;
    }
    if (f[n]-f[1]>n-1){
        cout << -1 << '\n';
        return;
    }
    vector<int> vec(mp[f[1]+1].begin(),mp[f[1]+1].end());
    for (ll x=f[1]+2;x<f[n];x++){
        auto it = mp.find(x);
        if (it==mp.end()){
            cout << -1 << '\n';
            return;
        }
        auto& st = it->second;
        vector<int> next;
        for (auto& i:vec){
            auto it2 = st.upper_bound(i);
            if (it2!=st.end()){
                next.push_back(*it2);
                st.erase(it2);
            }
        }
        swap(vec,next);
    }
    if (vec.size()>k) cout << f[n]-f[1] << '\n';
    else cout << -1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}