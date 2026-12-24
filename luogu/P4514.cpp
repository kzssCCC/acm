//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
	int n,m;
	vector<vector<array<ll,4>>> vec;

	fenwick(int _n,int _m){
		n = _n, m = _m;
		vec.assign(n+1,vector<array<ll,4>>(m+1,{0,0,0,0}));
	}

	void update(int x,int y,int val){
		for (int i=x;i<=n;i+=i&-i){
			for (int j=y;j<=m;j+=j&-j){
				vec[i][j][0] += val;
				vec[i][j][1] += (ll)x*val;
				vec[i][j][2] += (ll)y*val;
				vec[i][j][3] += (ll)x*y*val;
			}
		}
	}

	array<ll,4> query(int x,int y){
		array<ll,4> res = {0,0,0,0};
		for (int i=x;i>=1;i-=i&-i){
			for (int j=y;j>=1;j-=j&-j){
				for (int k=0;k<4;k++){
					res[k] += vec[i][j][k];
				}
			}
		}
		return res;
	}
};

void solve(){
    int n,m,x1,y1,x2,y2,v; char ch;
    cin >> ch >> n >> m;
    fenwick fw(n+1,m+1);

    auto f = [&](int x,int y){
    	auto temp = fw.query(x,y);
    	return (ll)(x+1)*(y+1)*temp[0]-(ll)(y+1)*temp[1]-(ll)(x+1)*temp[2]+temp[3];
    };

    while (cin >> ch >> x1 >> y1 >> x2 >> y2){
    	if (ch=='L'){
    		cin >> v;
    		fw.update(x1,y1,v);
    		fw.update(x2+1,y1,-v);
    		fw.update(x1,y2+1,-v);
    		fw.update(x2+1,y2+1,v);
    	}
    	else{
    		ll cur = f(x2,y2)-f(x2,y1-1)-f(x1-1,y2)+f(x1-1,y1-1);
    		cout << cur << "\n";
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