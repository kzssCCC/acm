//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,M;
    cin >> n >> M;
 	vector<ll> a(n+1),b(n+1);
 	for (int i=1;i<=n;i++){
 		cin >> a[i];
 	}   
 	for (int i=1;i<=n;i++){
 		cin >> b[i];
 	}
 	unordered_map<int,vector<pair<int,int>>> mp1,mp2;
 	unordered_map<int,vector<ll>> pre1,pre2; 
 	for (int i=1;i<=n;i++){
 		for (int j=1;j<=n;j++){
 			mp1[i+j].push_back({i,j});
 			mp2[i-j].push_back({i,j});
 		}
 	}
 	for (auto& [p,vec]:mp1){
 		vec.insert(vec.begin(),{0,p});
 		int len = vec.size()-1;
 		vector<ll> pre(len+1);
 		for (int i=1;i<=len;i++){
 			auto& [x,y] = vec[i];
 			pre[i] = pre[i-1]+a[x]*b[y]%M;
 		}
 		pre1[p] = pre;
 	}
 	for (auto& [p,vec]:mp2){
 		vec.insert(vec.begin(),{0,-p});
 		int len = vec.size()-1;
 		vector<ll> pre(len+1);
 		for (int i=1;i<=len;i++){
 			auto& [x,y] = vec[i];
 			pre[i] = pre[i-1]+a[x]*b[y]%M;
 		}
 		pre2[p] = pre;
 	}
    auto cal = [&](int x,int y,int op,int t){
        int p = op==1?x+y:x-y;
        auto& mp = op==1?mp1[p]:mp2[p];
        auto& pre = op==1?pre1[p]:pre2[p];
        pair<int,int> pr = {x,y};
        int pos = lower_bound(mp.begin()+1,mp.end(),pr)-mp.begin();
        assert(pos<mp.size() && pos<pre.size());
        if (t==1) return pre[pos];
        else return pre.back()-pre[pos-1];
    };
 	vector<vector<ll>> L(n+2,vector<ll>(n+2));
 	auto R = L;
 	auto U = L;
 	auto D = L;
 	for (int i=1;i<=n;i++){
 		for (int j=n;j>=1;j--){
            R[i][j] = R[i][j+1]+cal(i,j,1,1)+cal(i,j,2,2)-a[i]*b[j]%M;
 		}
 		for (int j=1;j<=n;j++){
            L[i][j] = L[i][j-1]+cal(i,j,1,2)+cal(i,j,2,1)-a[i]*b[j]%M;
 		}
 	}
 	for (int j=1;j<=n;j++){
 		for (int i=1;i<=n;i++){
            U[i][j] = U[i-1][j]+cal(i,j,1,1)+cal(i,j,2,1)-a[i]*b[j]%M;
 		}
        for (int i=n;i>=1;i--){
            D[i][j] = D[i+1][j]+cal(i,j,1,2)+cal(i,j,2,2)-a[i]*b[j]%M;
        }
 	}
 	ll res = 0;
 	vector<vector<ll>> f(n+1,vector<ll>(n+1));
 	for (int i=1;i<=n;i++){
 		for (int j=1;j<=n;j++){
 			ll cur = a[i]*b[j]%M*max(i-1,j-1);
 			f[1][1] += cur;
 		}
 	}
 	res ^= f[1][1];
 	for (int i=1;i<=n;i++){
 		for (int j=1;j<=n;j++){
            if (i==1 && j==1) continue;
            if (j!=1) f[i][j] = f[i][j-1]-R[i][j]+L[i][j-1];
            else f[i][j] = f[i-1][j]-D[i][j]+U[i-1][j];
            res ^= f[i][j]+(ll)(i-1)*n+j-1; 
 		}
 	}
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}