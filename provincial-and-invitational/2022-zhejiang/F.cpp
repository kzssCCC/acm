//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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

struct node{
	int left,right,v1,v2,cnt;
	node(int left=-1,int right=-1,int v1=0,int v2=0,int cnt=0):left(left),right(right),v1(v1),v2(v2),cnt(cnt){}
	node operator+(const node& o)const{
		return {-1,-1,v1+o.v1,v2+o.v2,cnt+o.cnt};
	}
	node operator-(const node& o)const{
		return {-1,-1,v1-o.v1,v2-o.v2,cnt-o.cnt};
	}
};

void solve(){
    int n;
    cin >> n;
    vector<int> p(n+1),A(n+1),B(n+1),d(n+1);
    fenwick fw(n);
    ll res = 0;
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    	A[i] = fw.query(p[i]-1);
    	B[i] = p[i]-A[i]-1;
    	res += min(A[i],B[i]);
    	d[i] = A[i]-B[i];
    	fw.update(p[i],1);
    }

    vector<int> root(n+1);
    vector<node> seg;
    {
    	function<int(int,int)> build = [&](int l,int r){
    		seg.emplace_back();
    		int rt = seg.size()-1;
    		if (l==r) return rt;
    		int mid = l+r >> 1;
    		seg[rt].left = build(l,mid);
    		seg[rt].right = build(mid+1,r);
    		return rt;
    	};
    	root[0] = build(1,n);

    	function<int(int,int,int,int)> update = [&](int rt,int l,int r,int i){
    		seg.push_back(seg[rt]);
    		int nrt = seg.size()-1;
    		if (l==r){
    			int c1,c2;
    			if (d[i]<=0) c1 = -1;
    			else if (d[i]==1) c1 = 0;
    			else c1 = 1;
    			if (d[i]<=-2) c2 = 1;
    			else if (d[i]==-1) c2 = 0;
    			else c2 = -1;
    			seg[nrt].v1 += c1;
    			seg[nrt].v2 += c2;
    			seg[nrt].cnt++;
    			return nrt;
    		}
    		int mid = l+r >> 1;
    		if (p[i]<=mid) seg[nrt].left = update(seg[rt].left,l,mid,i);
    		else seg[nrt].right = update(seg[rt].right,mid+1,r,i);
    		seg[nrt].v1 = seg[seg[nrt].left].v1+seg[seg[nrt].right].v1;
    		seg[nrt].v2 = seg[seg[nrt].left].v2+seg[seg[nrt].right].v2;
    		seg[nrt].cnt = seg[seg[nrt].left].cnt+seg[seg[nrt].right].cnt;
    		return nrt;
    	};

    	for (int i=1;i<=n;i++){
    		root[i] = update(root[i-1],1,n,i);
    	}
    }

    function<node(int,int,int,int,int,int)> query = [&](int rtl,int rtr,int l,int r,int x,int y)->node{
    	if (x>y || r<x || l>y) return {};
    	if (x<=l && y>=r) return seg[rtr]-seg[rtl]; 
    	int mid = l+r >> 1;
    	return query(seg[rtl].left,seg[rtr].left,l,mid,x,y)+query(seg[rtl].right,seg[rtr].right,mid+1,r,x,y);
    };

    int q;
    cin >> q; 
    while (q--){
    	int u,v;
    	cin >> u >> v;
    	if (u==v){
    		cout << res << "\n";
    		continue;
    	}
    	if (u>v) swap(u,v);
    	ll cur = res;
    	auto T = query(root[u],root[v-1],1,n,min(p[u],p[v])+1,max(p[u],p[v])-1);
    	cur += p[u]<p[v]?T.v1:T.v2;
    	{
    		auto temp = query(root[u],root[v],1,n,1,p[u]-1);
    		cur -= min(A[u],B[u]);
    		cur += min(A[u]+temp.cnt,B[u]-temp.cnt);
    	}
    	{
    		auto temp = query(root[u-1],root[v-1],1,n,1,p[v]-1);
    		cur -= min(A[v],B[v]);
    		cur += min(A[v]-temp.cnt,B[v]+temp.cnt);
    	}
    	cout << cur << "\n";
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