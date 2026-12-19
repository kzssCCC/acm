//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k,x;
    cin >> n >> k >> x;
    
    vector<int> p(n),ref(n);
    for (int i=0;i<n;i++){
        cin >> p[i];
        ref[p[i]] = i;
    }

    int diff = k-ref[x];
    auto ck = [&](int x){
        return (x+n)%n;
    };

    vector<int> res(n);
    for (int i=0;i<n;i++){
        res[ck(i+diff)] = p[i];
    }

    for (int i=0;i<n;i++){
        cout << res[i] << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}