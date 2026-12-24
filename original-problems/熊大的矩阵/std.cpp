//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

struct SegmentTree2D{
	int n,m;
	vector<vector<int>> seg;

	SegmentTree2D(int _n,int _m){
		n = _n, m = _m;
		seg.assign(4*n+1,vector<int>(4*m+1,-inf));
	}

	void build(const vector<vector<int>>& a){
		buildX(1,1,n,a);
	}

	void buildX(int rt,int l,int r,const vector<vector<int>>& a){
		if (l==r){
			buildY(rt,1,1,m,l,l,a);
			return;
		}
		int mid = l+r >> 1;
		buildX(rt<<1,l,mid,a);
		buildX(rt<<1|1,mid+1,r,a);
		buildY(rt,1,1,m,l,r,a);
	}

	void buildY(int fa,int rt,int l,int r,int x1,int x2,const vector<vector<int>>& a){
		if (l==r){
			if (x1==x2) seg[fa][rt] = a[x1][l];
			else seg[fa][rt] = max(seg[fa<<1][rt],seg[fa<<1|1][rt]);
			return;
		}
		int mid = l+r >> 1;
		buildY(fa,rt<<1,l,mid,x1,x2,a);
		buildY(fa,rt<<1|1,mid+1,r,x1,x2,a);
		seg[fa][rt] = max(seg[fa][rt<<1],seg[fa][rt<<1|1]);
	}

	void assign(int x,int y,int val){
		assignX(1,1,n,x,y,val);
	}

	void assignX(int rt,int l,int r,int x,int y,int val){
		if (l==r){
			assignY(rt,1,1,m,l,l,y,val);
			return;
		}
		int mid = l+r >> 1;
		if (x<=mid) assignX(rt<<1,l,mid,x,y,val);
		else assignX(rt<<1|1,mid+1,r,x,y,val);
		assignY(rt,1,1,m,l,r,y,val);
	}

	void assignY(int fa,int rt,int l,int r,int x1,int x2,int pos,int val){
		if (l==r){
			if (x1==x2) seg[fa][rt] = val;
			else seg[fa][rt] = max(seg[fa<<1][rt],seg[fa<<1|1][rt]);
			return;
		}
		int mid = l+r >> 1;
		if (pos<=mid) assignY(fa,rt<<1,l,mid,x1,x2,pos,val);
		else assignY(fa,rt<<1|1,mid+1,r,x1,x2,pos,val);
		seg[fa][rt] = max(seg[fa][rt<<1],seg[fa][rt<<1|1]);
	}

	int query(int x1,int y1,int x2,int y2){
		return queryX(1,1,n,x1,x2,y1,y2);
	}

	int queryX(int rt,int l,int r,int x1,int x2,int y1,int y2){
		if (r<x1 || l>x2) return -inf;
		if (x1<=l && r<=x2) return queryY(rt,1,1,m,y1,y2);
		int mid = l+r >> 1;
		return max(queryX(rt<<1,l,mid,x1,x2,y1,y2),queryX(rt<<1|1,mid+1,r,x1,x2,y1,y2));
	}

	int queryY(int fa,int rt,int l,int r,int y1,int y2){
		if (r<y1 || l>y2) return -inf;
		if (y1<=l && r<=y2) return seg[fa][rt];
		int mid = l+r >> 1;
		return max(queryY(fa,rt<<1,l,mid,y1,y2),queryY(fa,rt<<1|1,mid+1,r,y1,y2));
	}
};

void solve(){
    int n,m,q;
    cin >> n >> m >> q;
    vector<vector<int>> a(n+1,vector<int>(m+1));
    for (int i=1;i<=n;i++){
    	for (int j=1;j<=m;j++){
    		cin >> a[i][j];
    	}
    }
    SegmentTree2D sg(n,m);
    sg.build(a);
    while (q--){
    	int op;
    	cin >> op;
    	if (op==1){
    		int x,y,v;
    		cin >> x >> y >> v;
    		sg.assign(x,y,v);
    	}
    	else{
    		int x1,y1,x2,y2;
    		cin >> x1 >> y1 >> x2 >> y2;
    		cout << sg.query(x1,y1,x2,y2) << "\n";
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