//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> b[i];
    }
    int mx = 0;
    auto ck = [&](int x){
    	return (x-1+n)%n+1;
    };
    for (int d=0;d<n;d++){
    	int cur = 0;
    	for (int i=1;i<=n;i++){
    		cur += a[i]==b[ck(i+d)];
    	}
    	mx = max(mx,cur);
    }
    cout << mx << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}