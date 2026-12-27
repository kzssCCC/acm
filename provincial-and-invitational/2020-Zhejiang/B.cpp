//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

struct node{
	int mx;
	node(int mx=0):mx(mx){}
	node operator+(const node& o)const{
		return {max(mx,o.mx)};
	}
};

struct SegmentTree{
	int n;
	vector<node> seg;

	SegmentTree(int _n){
		n = _n;
		seg.assign(4*n+1,{});
	}

	void assign(int pos,node val){
		assign(1,1,n,pos,val);
	}

	void assign(int rt,int l,int r,int pos,node val){
		if (l==r){
			seg[rt] = val;
			return;
		}
		int mid = l+r >> 1;
		if (pos<=mid) assign(rt<<1,l,mid,pos,val);
		else assign(rt<<1|1,mid+1,r,pos,val);
		seg[rt] = seg[rt<<1]+seg[rt<<1|1];
	}

	int find(int val){
		if (seg[1].mx<val) return inf;
		return find(1,1,n,val);
	}

	int find(int rt,int l,int r,int val){
		if (l==r) return l;
		int mid = l+r >> 1;
		if (seg[rt<<1].mx>=val) return find(rt<<1,l,mid,val);
		else return find(rt<<1|1,mid+1,r,val);
	}
};

void solve(){
    int n,C;
    cin >> n >> C;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    int res1 = 0, res2 = 0;
   	{
   		vector<int> rem(1);
   		SegmentTree sg(n);
   		for (int i=1;i<=n;i++){
   			int pos = sg.find(a[i]);
   			if (pos==inf){
   				res1++;
   				rem.push_back(C-a[i]);
   				sg.assign(res1,C-a[i]);
   			}
   			else{
   				rem[pos] -= a[i];
   				sg.assign(pos,rem[pos]);
   			}
   		}
   	}
    {
    	multiset<int> st;
    	for (int i=1;i<=n;i++){
    		auto it = st.lower_bound(a[i]);
    		if (it==st.end()){
    			res2++;
    			st.insert(C-a[i]);
    		}
    		else{
    			int rem = *it-a[i];
    			st.erase(it);
    			if (rem>0) st.insert(rem);
    		}
    	}
    }
    cout << res1 << ' ' << res2 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}