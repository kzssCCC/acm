//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

struct SegmentTree{
	int n;
	vector<set<int>> seg;

	SegmentTree(int _n){
		n = _n;
		seg.assign(4*n+1,{});
	} 

	void update(int x,int y,int val,int op){
		update(1,1,n,x,y,val,op);
	}

	void update(int rt,int l,int r,int x,int y,int val,int op){
		if (r<x || l>y) return;
		if (x<=l && y>=r){
			if (op==0) seg[rt].insert(val);
			else seg[rt].erase(val);
			return;
		}
		int mid = l+r >> 1;
		update(rt<<1,l,mid,x,y,val,op);
		update(rt<<1|1,mid+1,r,x,y,val,op);
	}

	vector<array<int,2>> getans(){
		vector<array<int,2>> res(n+1);
		dfs(1,1,n,inf,-inf,res);
		return res;
	}

	void dfs(int rt,int l,int r,int mn,int mx,vector<array<int,2>>& res){
		if (!seg[rt].empty()){
			mn = min(mn,*seg[rt].begin());
			mx = max(mx,*seg[rt].rbegin());
		}
		if (l==r){
			res[l][0] = mn;
			res[l][1] = mx;
			return;
		}
		int mid = l+r >> 1;
		dfs(rt<<1,l,mid,mn,mx,res);
		dfs(rt<<1|1,mid+1,r,mn,mx,res);
	}
};

struct fenwick{
	int n;
	vector<int> vec;

	fenwick(int _n){
		n = _n;
		vec.assign(n+1,0);
	}

	void update(int pos,int val){
		for (int i=pos;i<=n;i+=i&-i){
			vec[i] += val;
		}
	}

	int query(int pos){
		int res = 0;
		for (int i=pos;i>=1;i-=i&-i){
			res += vec[i];
		}
		return res;
	}
};

struct Q{
	int s,t,id,ans;
	Q(int s=0,int t=0,int id=0,int ans=0):s(s),t(t),id(id),ans(ans){}
};

const int N = 2000;

void solve(){
    int n,q;
    cin >> n >> q;
    vector<array<int,4>> a(n+1);
    for (int i=1;i<=n;i++){
    	for (int j=0;j<4;j++){
    		cin >> a[i][j];
    	}
    	auto& [x1,y1,x2,y2] = a[i];
    	x1++, y1++;
    }
    vector<vector<int>> L(N+1,vector<int>(N+1,inf)),R(N+1,vector<int>(N+1,-inf));
    {
    	vector<vector<pair<int,int>>> ev(N+2);
    	for (int i=1;i<=n;i++){
    		ev[a[i][0]].push_back({0,i});
    		ev[a[i][2]+1].push_back({1,i});
    	}
    	SegmentTree sg(N);
    	for (int i=1;i<=N;i++){
    		for (auto& [op,id]:ev[i]){
    			sg.update(a[id][1],a[id][3],id,op);
    		}
    		auto vec = sg.getans();
    		for (int j=1;j<=N;j++){
    			L[i][j] = vec[j][0];
    			R[i][j] = vec[j][1];
    		}
    	}
    }

    vector<vector<pair<int,int>>> ev(n+1);
    int cur = 0;
    fenwick fw(n);

    auto rev = [&](int x){
    	return n+1-x;
    };

    for (int i=1;i<=N;i++){
    	for (int j=1;j<=N;j++){
    		if (L[i][j]!=inf){
    			ev[L[i][j]].push_back({i,j});
    			fw.update(rev(R[i][j]),1);
    		}
    	}
    }
    vector<Q> que(q+1);
    for (int i=1;i<=q;i++){
    	int s,t;
    	cin >> s >> t;
    	que[i] = {s,t,i};
    }
    sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
    	return p1.s < p2.s;
    });

    auto query = [&](int x){
    	if (x<1 || x>n) return 0;
    	return fw.query(rev(x));
    };

    int j = 1;
    for (int tt=1;tt<=q;tt++){
    	while (j<que[tt].s){
    		for (auto& [x,y]:ev[j]){
    			cur++;
    			fw.update(rev(R[x][y]),-1);
    		}
    		j++;
    	}
    	que[tt].ans = cur+query(que[tt].t+1);
    }
    sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
    	return p1.id < p2.id;
    });
    for (int i=1;i<=q;i++){
    	cout << que[i].ans << '\n';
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