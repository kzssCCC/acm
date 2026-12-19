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

const ll INF = 9e18;

void solve(){
	int n,m;
	cin >> n >> m;
	string s;
	cin >> s;
	s = ' '+s;

	vector<ll> a(n+1),pre(n+1),preminn(n+1),sufmx(n+2,-INF);
	vector<Z> pre2(n+1);
	for (int i=1;i<=n;i++){
		cin >> a[i];
		pre[i] = pre[i-1]+a[i];
		preminn[i] = min(preminn[i-1],pre[i]);
		pre2[i] = pre2[i-1]+(Z)a[i]*i;
	}
	for (int i=n;i>=1;i--){
		sufmx[i] = max(sufmx[i+1],pre[i]);
	}

	vector<string> qt(m+1),t{""};
	for (int i=1;i<=m;i++){
		cin >> qt[i];
		t.push_back(qt[i]);
	}
	sort(t.begin()+1,t.end());
	t.erase(unique(t.begin()+1,t.end()),t.end());
	int N = t.size()-1;

	vector<vector<int>> next{vector<int>(26)};
	vector<vector<int>> idx{{}};
	
	for (int i=1;i<=N;i++){
		int u = 0;
		for (auto& ch:t[i]){
			int c = ch-'a';
			if (next[u][c]==0){
				next.push_back(vector<int>(26));
				idx.push_back({});
				next[u][c] = next.size()-1;
			}
			u = next[u][c];
		}
		idx[u].push_back(i);
	}

	int tot = next.size();
	vector<int> fail(tot);
	vector<int> up(tot);
	queue<int> q;
	for (int c=0;c<26;c++){
		if (next[0][c]){
			q.push(next[0][c]);
		}
	}
	while (!q.empty()){
		int u = q.front();
		q.pop();
		up[u] = idx[u].empty()?up[fail[u]]:u;

		for (int c=0;c<26;c++){
			if (next[u][c]){
				fail[next[u][c]] = next[fail[u]][c];
				q.push(next[u][c]);
			}
			else{
				next[u][c] = next[fail[u]][c];
			}
		}
	}	

	vector<vector<int>> vec(N+1);
	{
		int u = 0;
		for (int i=1;i<=n;i++){
			u = next[u][s[i]-'a'];
			int v = up[u];
			while (v){
				for (auto& j:idx[v]){
					vec[j].push_back(i);	
				}
				v = up[fail[v]];
			}
		}
	}

	Z total = 0;
	for (int i=1;i<=n;i++){
		total += (Z)a[i]*i*(n-i+1);
	}

	map<string,ll> ans1;
	map<string,Z> ans2;
	for (int tt=1;tt<=N;tt++){
		auto& T = t[tt];
		int lt = T.size();
		int len = vec[tt].size();

		ll mx = -INF;
		for (auto& r:vec[tt]){
			int l = r-lt+1;
			ll cur = sufmx[r]-preminn[l-1];
			mx = max(mx,cur);
		}
		ans1[T] = mx;

		Z sum = 0;
		int L=1,R=n;
		for (auto& pos:vec[tt]){
			int r = pos;
			int l = r-lt+1;
			sum += (Z)(R-r+1)*(pre2[l-1]-pre2[L-1]+(Z)(1-L)*(pre[l-1]-pre[L-1]));
			sum += (Z)(l-L+1)*(R-r+1)*(pre[r]-pre[l-1]);
			sum += (Z)(l-L+1)*((Z)(R+1)*(pre[R]-pre[r])-(pre2[R]-pre2[r]));

			L = l+1;		
		}
		ans2[T] = sum;
	}	

	for (int i=1;i<=m;i++){
		cout << ans1[qt[i]] << ' ' << ans2[qt[i]] << '\n';
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int t = 1;
	// cin >> t;
	while (t--) solve();

	return 0;
}
    