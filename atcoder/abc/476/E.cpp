//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

struct node{
	int mx,mxp,mn,mnp;
	node(int mx=-inf,int mxp=0,int mn=inf,int mnp=inf):mx(mx),mxp(mxp),mn(mn),mnp(mnp){}
	node operator+(const node& o)const{
		node res;
		if (mx>o.mx){
			res.mx = mx;
			res.mxp = mxp;
		}
		else{
			res.mx = o.mx;
			res.mxp = o.mxp;
		}
		if (mn<o.mn){
			res.mn = mn;
			res.mnp = mnp;
		}
		else{
			res.mn = o.mn;
			res.mnp = o.mnp;
		}
		return res;
	}
};

struct SegmentTree{
	int n;
	vector<node> seg;
	SegmentTree(int _n){
		n = _n;
		seg.assign(4*n+1,{});
	}
	void build(const vector<int>& p){
		return build(1,1,n,p);
	} 
	void build(int rt,int l,int r,const vector<int>& p){
		if (l==r){
			seg[rt].mx = seg[rt].mn = p[l];
			seg[rt].mxp = seg[rt].mnp = l;
			return;
		}
		int mid = l+r >> 1;
		build(rt<<1,l,mid,p);
		build(rt<<1|1,mid+1,r,p);
		seg[rt] = seg[rt<<1]+seg[rt<<1|1];
	}
	void assign(int pos,int val){
		assign(1,1,n,pos,val);
	}
	void assign(int rt,int l,int r,int pos,int val){
		if (l==r){
			seg[rt].mx = seg[rt].mn = val;
			seg[rt].mxp = seg[rt].mnp = pos;
			return;
		}
		int mid = l+r >> 1;
		if (pos<=mid) assign(rt<<1,l,mid,pos,val);
		else assign(rt<<1|1,mid+1,r,pos,val);
		seg[rt] = seg[rt<<1]+seg[rt<<1|1];
	}
	node query(int l,int r){
		return query(1,1,n,l,r);
	}
	node query(int rt,int l,int r,int x,int y){
		if (r<x || l>y) return {};
		if (x<=l && y>=r) return seg[rt];
		int mid = l+r >> 1;
		return query(rt<<1,l,mid,x,y)+query(rt<<1|1,mid+1,r,x,y);
 	}
	vector<int> dfs(){
		vector<int> p(n+1);
		dfs(1,1,n,p);
		return p;
	}
	void dfs(int rt,int l,int r,vector<int>& p){
		if (l==r){
			p[l] = seg[rt].mx;
			return;
		}
		int mid = l+r >> 1;
		dfs(rt<<1,l,mid,p);
		dfs(rt<<1|1,mid+1,r,p);
	}
};

void solve(){
    int n,m;
    cin >> n >> m;
    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    }
    SegmentTree sg(n);
    sg.build(p);
    while (m--){
    	int l,r;
    	cin >> l >> r;
    	auto temp = sg.query(l,r);
    	sg.assign(temp.mxp,temp.mn);
    	sg.assign(temp.mnp,temp.mx);
    }
    auto res = sg.dfs();
    for (int i=1;i<=n;i++){
    	cout << res[i] << " \n"[i==n];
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