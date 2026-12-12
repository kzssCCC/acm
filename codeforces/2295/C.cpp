//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; ll x;
    cin >> n >> x;
    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    string res;
    for (int i=1;i<=n;i++){
    	if (a[i]>=a[i-1]){
    		res += "-";
    		continue;
    	}
    	char op1,op2;
    	ll v1,v2;
    	if (a[i]*x>a[i]+x){
    		op1 = '+';
    		op2 = '*';
    		v1 = a[i]+x;
    		v2 = a[i]*x;
    	}
    	else{
    		op2 = '+';
    		op1 = '*';
    		v2 = a[i]+x;
    		v1 = a[i]*x;
    	}
    	if (v1>=a[i-1]){
    		a[i] = v1;
    		res += op1;
    	}
    	else if (v2>=a[i-1]){
    		a[i] = v2;
    		res += op2;
    	}
    	else{
    		cout << -1 << '\n';
    		return;
    	}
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