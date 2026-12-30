//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    int s = 0, mask = 0;
    for (int j=19;j>=0;j--){
    	map<int,int> mp;
    	mask |= 1<<j;
    	for (int i=1;i<=n;i++){
    		mp[a[i]&mask]++;
    	}
    	bool ok = false;
    	for (auto& [v,c]:mp){
    		if (c>=k){
    			ok = true;
    			break;
    		}
    	}
    	if (!ok){
    		s ^= 1<<j;
    		mask ^= 1<<j;
    	}
    }
    cout << s << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}