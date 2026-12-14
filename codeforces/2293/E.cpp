//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
mt19937_64 rng(random_device{}());

void solve(){
    int n,m;
    cin >> n >> m;
    vector<string> s(n+1);
    vector<vector<int>> a(n+1,vector<int>(m+2));
    for (int i=1;i<=n;i++){
    	cin >> s[i];
    	s[i] = '0'+s[i];
    	for (int j=1;j<=m;j++){
    		a[i][j] = (s[i][j-1]-'0')^(s[i][j]-'0');
    	}
    	a[i][m+1] = s[i][m]-'0';
    }

    vector<ll> w(m+2);
    for (int i=1;i<=m+1;i++){
    	w[i] = rng();
    }
    vector<vector<ll>> pre(n+1,vector<ll>(m+2));
    for (int i=1;i<=n;i++){
    	for (int j=1;j<=m+1;j++){
    		pre[i][j] = pre[i][j-1]^(a[i][j]?w[j]:0);
    	}
    }

    ll res = 0;
    map<pair<pair<ll,ll>,ll>,int> mp;
    function<void(int,int)> work = [&](int l,int r){
    	if (l==r) return;
    	int mid = l+r >> 1;
    	mp.clear();    	
    	for (int i=1;i<=n;i++){
    		ll a = pre[i][mid]^pre[i][l-1];
    		ll c = pre[i][l-1]^pre[i][m+1]^pre[i][r];
    		ll b = pre[i][r]^pre[i][mid];
    		for (int j=mid+1;j<=r;j++){
    			mp[{{c,a},b^w[j]}]++;
    		}
    	}
    	for (int i=1;i<=n;i++){
    		ll a = pre[i][mid]^pre[i][l-1];
    		ll c = pre[i][l-1]^pre[i][m+1]^pre[i][r];
    		ll b = pre[i][r]^pre[i][mid];
    		for (int j=l;j<=mid;j++){
    			auto it = mp.find({{c,a^w[j]},b});
    			if (it!=mp.end()) res += it->second;
    		}	
    	}

    	work(l,mid);
    	work(mid+1,r);
    };
    work(1,m+1);
    cout << res/2 << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}