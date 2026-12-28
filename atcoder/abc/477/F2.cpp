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

	void update(int pos,int val){
		for (int i=pos;i<=n;i+=i&-i){
			vec[i][0] += val;
			vec[i][1] += (ll)pos*val;
		}
	}

	array<ll,2> query(int pos){
		array<ll,2> res = {0,0};
		for (int i=pos;i>=1;i-=i&-i){
			for (int j=0;j<2;j++){
				res[j] += vec[i][j];
			}
		}
		return res;
	}
};

void solve(){
    int n,m,q;
    cin >> n >> m >> q;
    vector<int> L(n+1),R(n+1);
    for (int i=1;i<=n;i++){
    	cin >> L[i] >> R[i];
    }
    vector<array<int,4>> que(q+1);
    vector<ll> res(q+1);
    vector<vector<array<int,4>>> ev(n+1);
    for (int i=1;i<=q;i++){
    	int a,b,c,d;
    	cin >> a >> b >> c >> d;
    	que[i] = {a,b,c,d};
    	ev[a-1].push_back({c,d,i,-1});
    	ev[b].push_back({c,d,i,1});
    }
    fenwick fw(m+5);

    auto cal = [&](int x){
    	auto temp = fw.query(x);
    	ll ans = (ll)(x+1)*temp[0]-temp[1];
    	return ans;
    };

    for (int i=1;i<=n;i++){
    	fw.update(L[i],1);
    	fw.update(R[i]+1,-1);
    	for (auto& [x,y,id,op]:ev[i]){
    		ll ans = cal(y)-cal(x-1);
    		res[id] += op*ans;
    	}
    }
    for (int i=1;i<=q;i++){
    	cout << res[i] << "\n";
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