//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;
    int lim = n+1;
    if (k>lim){
    	cout << "NO\n";
    	return;
    }
    vector<ll> res;
	for (int i=0;i<=n;i++){
		res.push_back((1ll<<i)|((1ll<<i)>>1));
	}    
	cout << "YES\n";
	cout << res.size() << "\n";
	for (auto& v:res){
		cout << v << " ";
	}
	cout << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}