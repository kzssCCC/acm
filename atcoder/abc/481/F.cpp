//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template<int MOD>
struct modint {
    int val;
    
    modint() : val(0) {}
    modint(long long v) {
        val = v % MOD;
        if (val < 0) val += MOD;
    }
    
    modint& operator++() { val = (val + 1 == MOD ? 0 : val + 1); return *this; }
    modint& operator--() { val = (val == 0 ? MOD - 1 : val - 1); return *this; }
    modint operator++(int) { modint res = *this; ++*this; return res; }
    modint operator--(int) { modint res = *this; --*this; return res; }
    
    modint& operator+=(const modint& o) { val += o.val; if (val >= MOD) val -= MOD; return *this; }
    modint& operator-=(const modint& o) { val -= o.val; if (val < 0) val += MOD; return *this; }
    modint& operator*=(const modint& o) { val = 1LL * val * o.val % MOD; return *this; }
    modint& operator/=(const modint& o) { return *this *= o.inv(); }
    
    friend modint operator+(modint a, const modint& b) { return a += b; }
    friend modint operator-(modint a, const modint& b) { return a -= b; }
    friend modint operator*(modint a, const modint& b) { return a *= b; }
    friend modint operator/(modint a, const modint& b) { return a /= b; }

    friend bool operator==(const modint& a, const modint& b) { return a.val == b.val; }
    friend bool operator!=(const modint& a, const modint& b) { return a.val != b.val; }
    modint operator-() const { modint res = *this; res.val = (res.val == 0 ? 0 : MOD - res.val); return res;};
    modint operator+() const { return *this; };
    
    modint qpow(long long p) const {
        modint res = 1, a = *this;
        while (p > 0) {
            if (p & 1) res *= a;
            a *= a;
            p >>= 1;
        }
        return res;
    }

    modint inv() const {
        return qpow(MOD - 2);
    }
    
    friend std::ostream& operator<<(std::ostream& os, const modint& m) { return os << m.val; }
    friend std::istream& operator>>(std::istream& is, modint& m) { long long v; is >> v; m = modint(v); return is; }
};
using Z = modint<998244353>;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> adj(n+1);
   	for (int i=0;i<m;i++){
   		int u,v,w;
   		cin >> u >> v >> w;
   		adj[u].push_back({w,v});
   	}
   	vector<int> depth(n+1,-1);
   	{
   		queue<int> q;
   		depth[1] = 0;
   		q.push(1);
   		while (!q.empty()){
   			int u = q.front();
   			q.pop();
   			for (auto& [w,v]:adj[u]){
   				if (depth[v]==-1){
   					depth[v] = depth[u]+1;
   					q.push(v);
   				}
   			}
   		}
   	}
   	vector<bool> vis(n+1,false);
   	vector<Z> dp(n+1);
   	vis[1] = true;
   	function<void(vector<int>&)> dfs = [&](vector<int>& vec){
   		if (vec.empty()) return;
   		vector<array<int,3>> eds;
   		for (auto& u:vec){
   			for (auto& [w,v]:adj[u]){
   				if (!vis[v] && depth[v]==depth[u]+1) eds.push_back({w,u,v});
   			}
   		}
   		sort(eds.begin(),eds.end());
   		vector<int> nvec;
   		int i = 0;
   		while (i<eds.size()){
   			int j = i;
   			while (j<eds.size() && eds[j][0]==eds[i][0]){
   				auto& [w,u,v] = eds[j];
   				if (!vis[v] && depth[u]+1==depth[v]){
   					dp[v] = dp[u]*10+w;
   					vis[v] = true;
   					nvec.push_back(v);
   				}
   				j++;
   			}
   			dfs(nvec);
   			nvec.clear();
   			i = j;
   		}
   	};
   	vector<int> vec{1};
   	dfs(vec);
   	for (int i=2;i<=n;i++){
   		cout << dp[i] << "\n";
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