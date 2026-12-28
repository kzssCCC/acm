//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
	int n;
	vector<array<ll,4>> vec;

	fenwick(int _n){
		n = _n;
		vec.assign(n+1,{0,0,0,0});
	}

	void update(int pos,array<int,3>& T){
		auto& [x,y,val] = T; 
		for (int i=pos;i<=n;i+=i&-i){
			vec[i][0] += val;
			vec[i][1] += val*y;
			vec[i][2] += val*x;
			vec[i][3] += (ll)val*x*y;
		}
	}

	array<ll,4> query(int pos){
		array<ll,4> res = {0,0,0,0};
		for (int i=pos;i>=1;i-=i&-i){
			for (int j=0;j<4;j++){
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
	vector<array<int,3>> upd;
	for (int i=1;i<=n;i++){
		cin >> L[i] >> R[i];
		upd.push_back({i,L[i],1});
		upd.push_back({i,R[i]+1,-1});
		upd.push_back({i+1,L[i],-1});
		upd.push_back({i+1,R[i]+1,1});
	}
	sort(upd.begin(),upd.end());
	vector<array<int,4>> que(q+1);
	vector<array<int,2>> vec;
	for (int i=1;i<=q;i++){
		int a,b,c,d;
		cin >> a >> b >> c >> d;
		que[i] = {a,b,c,d};
		vec.push_back({b,d});
		vec.push_back({a-1,d});
		vec.push_back({b,c-1});
		vec.push_back({a-1,c-1});
	}
	sort(vec.begin(),vec.end());
	map<array<int,2>,ll> mp;
	int j = 0;
	fenwick fw(m+5);
	for (auto& [x,y]:vec){
		while (j<upd.size() && upd[j][0]<=x){
			fw.update(upd[j][1],upd[j]);
			j++;
		}
		auto temp = fw.query(y);
		ll ans = (ll)(x+1)*(y+1)*temp[0]-(x+1)*temp[1]-(y+1)*temp[2]+temp[3];
		mp[{x,y}] = ans;
	}
	for (int i=1;i<=q;i++){
		auto& [a,b,c,d] = que[i];
		ll ans = mp[{b,d}]-mp[{a-1,d}]-mp[{b,c-1}]+mp[{a-1,c-1}];
		cout << ans << '\n';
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