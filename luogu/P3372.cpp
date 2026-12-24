//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
	int n;
	vector<array<ll,2>> vec;
	fenwick(int _n){
		n = _n;
		vec.assign(n+1,{0,0});
	}

	void update(int pos,ll val){
		for (int i=pos;i<=n;i+=i&-i){
			vec[i][0] += val;
			vec[i][1] += pos*val;
		}
	}

	array<ll,2> query(int pos){
		if (pos<1 || pos>n) return {0,0};
		array<ll,2> res = {0,0};
		for (int i=pos;i>=1;i-=i&-i){
			res[0] += vec[i][0]; 
			res[1] += vec[i][1]; 
		}
		return res;
	}
};

void solve(){
    int n,q;
    cin >> n >> q;
    vector<ll> a(n+1),d(n+2);
    fenwick fw(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	d[i] = a[i]-a[i-1];
    	fw.update(i,d[i]);
    }

    auto S = [&](int x){
    	auto T = fw.query(x);
    	return (x+1)*T[0]-T[1];
    };

    while (q--){
    	int op;
    	cin >> op;
    	if (op==1){
    		int x,y; ll k;
    		cin >> x >> y >> k;
    		fw.update(x,k);
    		fw.update(y+1,-k);
    	}
    	else{
    		int x,y;
    		cin >> x >> y;
    		ll ans = S(y)-S(x-1);
    		cout << ans << '\n';
    	}
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}