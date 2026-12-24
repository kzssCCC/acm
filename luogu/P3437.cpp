//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct SegmentTree{
	int n;
	vector<int> seg,lazy;

	SegmentTree(int _n){
		n = _n;
		seg.assign(4*n+1,0);
		lazy.assign(4*n+1,0);
	}

	void update(int x,int y,int val){
		update(1,1,n,x,y,val);
	}

	void update(int rt,int l,int r,int x,int y,int val){
		if (r<x || l>y) return;
		if (x<=l && r<=y){
			seg[rt] = max(seg[rt],val);
			lazy[rt] = max(lazy[rt],val);
			return;
		}
		int mid = l+r >> 1;
		update(rt<<1,l,mid,x,y,val);
		update(rt<<1|1,mid+1,r,x,y,val);
		seg[rt] = max({seg[rt<<1],seg[rt<<1|1],lazy[rt]});
	}

	int query(int x,int y){
		return query(1,1,n,x,y,0);
	}

	int query(int rt,int l,int r,int x,int y,int pre){
		if (r<x || l>y) return 0;
		if (x<=l && r<=y) return max(seg[rt],pre);
		int mid = l+r >> 1;
		pre = max(pre,lazy[rt]);
		return max(query(rt<<1,l,mid,x,y,pre),query(rt<<1|1,mid+1,r,x,y,pre));
	}
};

struct SegmentTree2D{
	int n,m;
	vector<SegmentTree> seg,lazy;

	SegmentTree2D(int _n,int _m){
		n = _n, m = _m;
		seg.assign(4*n+1,SegmentTree(m));
		lazy.assign(4*n+1,SegmentTree(m));
	}		

	void update(int x1,int y1,int x2,int y2,int val){
		update(1,1,n,x1,x2,y1,y2,val);
	}

	void update(int rt,int l,int r,int x1,int x2,int y1,int y2,int val){
		if (r<x1 || l>x2) return;
		if (x1<=l && x2>=r){
			seg[rt].update(y1,y2,val);
			lazy[rt].update(y1,y2,val);
			return;
		}
		int mid = l+r >> 1;
		update(rt<<1,l,mid,x1,x2,y1,y2,val);
		update(rt<<1|1,mid+1,r,x1,x2,y1,y2,val);
		seg[rt].update(y1,y2,val);
	}

	int query(int x1,int y1,int x2,int y2){
		return query(1,1,n,x1,x2,y1,y2,0);
	}

	int query(int rt,int l,int r,int x1,int x2,int y1,int y2,int pre){
		if (r<x1 || l>x2) return 0;
		if (x1<=l && r<=x2) return max(pre,seg[rt].query(y1,y2));
		int mid = l+r >> 1;
		pre = max(pre,lazy[rt].query(y1,y2));
		return max(query(rt<<1,l,mid,x1,x2,y1,y2,pre),query(rt<<1|1,mid+1,r,x1,x2,y1,y2,pre));
	}
};

void solve(){
	int D,S,n;
	cin >> D >> S >> n;
	SegmentTree2D sg(D,S);
	for (int i=1;i<=n;i++){
		int d,s,w,x,y;
		cin >> d >> s >> w >> x >> y;
		int cur = sg.query(x+1,y+1,x+d,y+s);
		sg.update(x+1,y+1,x+d,y+s,cur+w);
	}
	int res = sg.query(1,1,D,S);
	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}