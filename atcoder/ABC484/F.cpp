//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct node{
	int x; bool ok;
	node(int x=-1,bool ok=true):x(x),ok(ok){}
	node operator+(const node& o)const{
		node res;
		if (!ok || !o.ok || x!=-1 && o.x!=-1 && x!=o.x) res.ok = false;
		if (x!=-1) res.x = x;
		else res.x = o.x;
		return res;
	}
};

struct segmentTree{ 
    int n;
    vector<node> seg;

    segmentTree(int _n){
        n = _n;
        seg.assign(4*n+1,{});
    }

    void build(int rt,int l,int r,vector<node>& a){
        if (l==r){
            seg[rt] = a[l];
            return;
        }   

        int mid = l+r >> 1;
        build(rt<<1,l,mid,a);
        build(rt<<1|1,mid+1,r,a);

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];           
    }

    void build(vector<node>& a){
        build(1,1,n,a);
    } 

    void update(int rt,int l,int r,int pos,node val){
        if (l==r){
            seg[rt] = seg[rt]+val;
            return;
        }       

        int mid = l+r >> 1;
        if (pos<=mid){
            update(rt<<1,l,mid,pos,val);
        }
        else{
            update(rt<<1|1,mid+1,r,pos,val);
        }

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void update(int pos,node val){
        if (pos<1 || pos>n) return;
        update(1,1,n,pos,val);
    }

    void assign(int rt,int l,int r,int pos,node val){
        if (l==r){
            seg[rt] = val;
            return;
        }       

        int mid = l+r >> 1;
        if (pos<=mid){
            assign(rt<<1,l,mid,pos,val);
        }
        else{
            assign(rt<<1|1,mid+1,r,pos,val);
        }

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void assign(int pos,node val){
        if (pos<1 || pos>n) return;
        assign(1,1,n,pos,val);
    }

    node query(int rt,int l,int r,int pos){
        if (l==r){
            return seg[rt];
        }       

        int mid = l+r >> 1;
        if (pos<=mid){
            return query(rt<<1,l,mid,pos);
        }
        else{
            return query(rt<<1|1,mid+1,r,pos);
        }
    }

    node query(int pos){
        if (pos<1 || pos>n) return {};
        return query(1,1,n,pos);
    }

    node query_range(int rt,int l,int r,int x,int y){
        if (r<x || l>y){
            return {};
        }

        if (x<=l && y>=r){
            return seg[rt];
        }

        int mid = l+r >> 1;
        return query_range(rt<<1,l,mid,x,y)+query_range(rt<<1|1,mid+1,r,x,y);
    }

    node query_range(int l,int r){
        if (l<1 || l>n || r<1 || r>n || l>r) return {};
        return query_range(1,1,n,l,r);
    }   
};


void solve(){
   	int n,q;
   	cin >> n >> q;
   	vector<int> a(n+1);
   	for (int i=1;i<=n;i++){
   		cin >> a[i];
   	}

   	segmentTree sg(n);
   	{
   		vector<node> b(n+1);
   		for (int i=1;i<=n;i++){
   			b[i] = {a[i],true};
   		}
   		sg.build(b);
   	}

   	while (q--){
   		int op;
   		cin >> op;
   		if (op==1){
   			int i,x;
   			cin >> i >> x;
   			sg.assign(i,{x,true});
   		}
   		else{
   			int l,r;
   			cin >> l >> r;
   			auto res = sg.query_range(l,r);
   			if (res.ok) cout << "Yes\n";
   			else cout << "No\n";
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