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
 	map<int,vector<pair<int,int>>> mp1,mp2;
 	map<int,vector<ll>> pre1,pre2; 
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
 	auto cal = [&](int x1,int y1,int x2,int y2,int op){
 		int p = x1-y1;
 		assert(x1-y1==x2-y2);
 		assert(x1<x2);
 		auto& pre = op==1?pre1[p]:pre2[p];
 		auto& mp = op==1?mp1[p]:mp2[p];
 		pair<int,int> pr1 = {x1,y1};
 		pair<int,int> pr2 = {x2,y2};
 		int p1 = lower_bound(mp.begin(),mp.end(),pr1)-mp.begin();
 		int p2 = lower_bound(mp.begin(),mp.end(),pr2)-mp.begin();
 		assert(p1<pre.size());
 		assert(p2<pre.size());
 		return pre[p2]-pre[p1];
 	};
 	vector<vector<ll>> L(n+2,vector<ll>(n+2));
 	auto R = L;
 	auto U = L;
 	auto D = L;
 	for (int i=1;i<=n;i++){
 		for (int j=n;j>=1;j--){
 			R[i][j] = R[i][j+1]+cal(0,i+j,i,j,1)+cal(i,j,n,n-(i-j),2);
 		}
 		for (int j=1;j<=n;j++){
 			L[i][j] = L[i][j-1]+cal(i,j,n,i+j-n,1)+cal(0,j-i,i,j,2);
 		}
 	}
 	for (int j=1;j<=n;j++){
 		for (int i=1;i<=n;i++){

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