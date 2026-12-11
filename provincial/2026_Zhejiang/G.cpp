//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    ll a,b,s; int n;
    cin >> a >> b >> n >> s;
    if (s%a){
    	cout << "YES\n";
    	for (int i=1;i<=n;i++){
    		cout << a << " \n"[i==n];
    	}
    	return;
    }
    if (s%b){
    	cout << "YES\n";
    	for (int i=1;i<=n;i++){
    		cout << b << " \n"[i==n];
    	}
    	return;
    }
    if (a>b) swap(a,b);
    if (s/a>n){
    	cout << "YES\n";
    	for (int i=1;i<=n;i++){
    		cout << a << " \n"[i==n];
    	}
    	return;
    }
   		
   	auto check = [&](vector<ll>& res){
		set<ll> st{0};
		ll pre = 0;
		for (int i=1;i<=n;i++){
			pre += res[i];
			if (st.count(pre-s)) return false;
			st.insert(pre);
		}
		return true;
	};

	for (int t=0;t<2;t++,swap(a,b)){
		vector<ll> res(n+1),cyc;
		int p = s/a;	
		for (int i=0;i<p-1;i++){
			cyc.push_back(a);
		}
		cyc.push_back(b);
		for (int i=1;i<=n;i++){
			res[i] = cyc[(i-1)%p];
		}
		if (check(res)){
			cout << "YES\n";
			for (int i=1;i<=n;i++){
				cout << res[i] << " \n"[i==n];
			}
			return;
		}
	}
	cout << "NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}