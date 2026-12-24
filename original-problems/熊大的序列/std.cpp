//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

struct SegmentTree{
	int n;
	vector<int> seg;
	vector<multiset<int>> lazy;

	SegmentTree(int _n){
		n = _n;
		seg.assign(4*n+1,inf);
		lazy.assign(4*n+1,{});
	}

	void build(const vector<int>& a){
		build(1,1,n,a);
	}

	void build(int rt,int l,int r,const vector<int>& a){
		if (l==r){
			seg[rt] = a[l];
			lazy[rt].insert(a[l]);
			return;
		}
		int mid = l+r >> 1;
		build(rt<<1,l,mid,a);
		build(rt<<1|1,mid+1,r,a);
		seg[rt] = min(seg[rt<<1],seg[rt<<1|1]);
	}

	void update_range(int x,int y,int val){
		update_range(1,1,n,x,y,val);
	}

	void update_range(int rt,int l,int r,int x,int y,int val){
		if (r<x || l>y) return;
		if (x<=l && r<=y){
			seg[rt] = max(seg[rt],val);
			lazy[rt].insert(val);
			return;
		}
		int mid = l+r >> 1;
		update_range(rt<<1,l,mid,x,y,val);
		update_range(rt<<1|1,mid+1,r,x,y,val);
		seg[rt] = min(seg[rt<<1],seg[rt<<1|1]);
		if (!lazy[rt].empty()) seg[rt] = max(seg[rt],*lazy[rt].rbegin());
	}

	int query_range(int x,int y){
		return query_range(1,1,n,x,y,-inf);
	}

	int query_range(int rt,int l,int r,int x,int y,int pre){
		if (r<x || l>y) return inf;
		if (x<=l && y>=r) return max(pre,seg[rt]);
		int mid = l+r >> 1;
		if (!lazy[rt].empty()) pre = max(pre,*lazy[rt].rbegin());
		return min(query_range(rt<<1,l,mid,x,y,pre),query_range(rt<<1|1,mid+1,r,x,y,pre));
	}

	void rollback(int x,int y,int val){
		rollback(1,1,n,x,y,val);
	}

	void rollback(int rt,int l,int r,int x,int y,int val){
		if (r<x || l>y) return;
		if (x<=l && y>=r){
			lazy[rt].extract(val);
			if (l==r){
				seg[rt] = *lazy[rt].rbegin();
			}
			else{
				seg[rt] = min(seg[rt<<1],seg[rt<<1|1]);
				if (!lazy[rt].empty()) seg[rt] = max(seg[rt],*lazy[rt].rbegin());
			}
			return;
		}
		int mid = l+r >> 1;
		rollback(rt<<1,l,mid,x,y,val);
		rollback(rt<<1|1,mid+1,r,x,y,val);
		seg[rt] = min(seg[rt<<1],seg[rt<<1|1]);
		if (!lazy[rt].empty()) seg[rt] = max(seg[rt],*lazy[rt].rbegin());
	}
};

void solve(){
    int n,q;
    cin >> n >> q;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    SegmentTree sg(n);
    sg.build(a);
    vector<array<int,3>> que(q+1);
    int lastans = 0;
    for (int t=1;t<=q;t++){
    	int op;
    	cin >> op;
    	if (op==1){
    		int l,r,x;
    		cin >> l >> r >> x;
    		l ^= lastans;
    		r ^= lastans;
    		x ^= lastans;
    		sg.update_range(l,r,x);
    		que[t] = {l,r,x};
    	}
    	else if (op==2){
    		int k;
    		cin >> k;
    		k ^= lastans;
    		auto& [l,r,x] = que[k];
    		sg.rollback(l,r,x);
    	}
    	else{
    		int l,r;
    		cin >> l >> r;
    		l ^= lastans;
    		r ^= lastans;
    		int ans = sg.query_range(l,r);
    		cout << ans << '\n';
    		lastans = ans;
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