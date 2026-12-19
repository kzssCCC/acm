//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const vector<pair<int,int>> dir = {{-1,0},{0,1},{1,0},{0,-1}};
const ll INF = 9e18;

void solve(){
	int n,m,q;
	cin >> n >> m >> q;

	auto id = [&](int x,int y){
		return (x-1)*m+y;
	};
	auto pd = [&](int x,int y){
		return x>=1 && x<=n && y>=1 && y<=m; 
	};

	vector<int> p(n*m+1);
	iota(p.begin(),p.end(),0);
	vector<ll> mxv(n*m+1,-INF);
	vector<ll> a(n*m+1,INF);
	vector<int> sz(n*m+1,1);

	auto find = [&](int u){
		int v = u;
		stack<int> stk;
		while (p[v]!=v){
			stk.push(v);
			v = p[v];
		}

		ll mx = mxv[v];
		while (!stk.empty()){
			int cur = stk.top();
			stk.pop();
			mxv[cur] = max(mxv[cur],mx);
			mx = max(mx,mxv[cur]);
			p[cur] = v;
		}
		return v;
	};

	auto unite = [&](int x,int y){
		int rx = find(x);
		int ry = find(y);
		if (rx==ry) return;

		int tot = p.size();
		p.push_back(tot);
		a.push_back(max(a[rx],a[ry]));
		sz.push_back(sz[rx]+sz[ry]);
		mxv.push_back(-INF);
		p[rx] = p[ry] = tot;
		mxv[rx] = max(mxv[rx],a[tot]-sz[rx]+1);
		mxv[ry] = max(mxv[ry],a[tot]-sz[ry]+1);
	};

	vector<ll> ans(q+1);
	for (int tt=1;tt<=q;tt++){
		int op;
		cin >> op;
		if (op==1){
			int x,y;
			ll v;
			cin >> x >> y >> v;
			x^=ans[tt-1];
			y^=ans[tt-1];
			a[id(x,y)] = v;

			for (auto& [dx,dy]:dir){
				int nx = x+dx;
				int ny = y+dy;
				if (pd(nx,ny) && a[id(nx,ny)]!=INF){
					unite(id(x,y),id(nx,ny));
				}
			}

			ans[tt] = sz[find(id(x,y))]-1;
		}
		else{
			int x,y;
			cin >> x >> y;
			x^=ans[tt-1];
			y^=ans[tt-1];
			find(id(x,y));
			ans[tt] = max(0ll,mxv[id(x,y)]-a[id(x,y)]);	
		}
	}

	for (int i=1;i<=q;i++){
		cout << ans[i] << '\n';
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int t = 1;
	// cin >> t;
	while (t--) solve();

	return 0;
}
    