//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;
    vector<pair<int,int>> S(n+1),T(m+1);
    for (int i=1;i<=n;i++){
    	cin >> S[i].first >> S[i].second;
    }
    for (int i=1;i<=m;i++){
    	cin >> T[i].first >> T[i].second;
    }

   	sort(S.begin()+1,S.end());
   	sort(T.begin()+1,T.end());
   	vector<bool> vis(m+1,false);
   	{
   		pair<int,int> change = {T[1].first-S[1].first,T[1].second-S[1].second};
   		for (int i=1;i<=n;i++){
   			auto& [x,y] = S[i]; auto& [dx,dy] = change;
   			pair<int,int> pr = {x+dx,y+dy};
   			auto it = lower_bound(T.begin()+1,T.end(),pr);
   			if (it==T.end() || *it!=pr){
   				cout << -1 << "\n";
   				return;
   			}
   			vis[it-T.begin()] = true;
   		}
   	}
   	{
   		pair<int,int> change = {T[m].first-S[n].first,T[m].second-S[n].second};
   		for (int i=1;i<=n;i++){
   			auto& [x,y] = S[i]; auto& [dx,dy] = change;
   			pair<int,int> pr = {x+dx,y+dy};
   			auto it = lower_bound(T.begin()+1,T.end(),pr);
   			if (it==T.end() || *it!=pr){
   				cout << -1 << "\n";
   				return;
   			}
   			vis[it-T.begin()] = true;
   		}
   	}

   	if (count(vis.begin()+1,vis.end(),false)) cout << -1 << '\n';
   	else{
   		cout << 2 << '\n';
   		cout << T[1].first-S[1].first << ' ' << T[1].second-S[1].second << '\n';
   		cout << T[m].first-S[n].first << ' ' << T[m].second-S[n].second << '\n';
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