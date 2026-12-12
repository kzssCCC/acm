//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> p(n+1),ref(n+1);
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    	ref[p[i]] = i;
    }
    ll res = ref[n]-1;
    for (int i=n;i>=2;i--){
    	res += abs(ref[i]-ref[i-1]);
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}