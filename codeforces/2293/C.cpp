//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1);
    map<int,vector<int>> mp;
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	mp[a[i]].push_back(i);
    } 
    vector<pair<int,int>> wait;
    for (auto& [c,vec]:mp){
    	for (int i=1;i<vec.size();i++){
    		wait.push_back({vec[i-1],vec[i]});
    		if (i-2>=0) wait.push_back({vec[i-2],vec[i]});
    	}
    }
    sort(wait.begin(),wait.end(),[&](auto& p1,auto& p2){
    	if (p1.second!=p2.second) return p1.second<p2.second;
    	return p1.first<p2.first;
    });
    int mx = 0;
    int res = 0;
    for (auto& [l,r]:wait){
    	if (mx<=l) res++;
    	mx = max(mx,l);
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}