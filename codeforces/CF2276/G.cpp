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

template<class Mint>
struct binom{
    int n;
    vector<Mint> fac,ifac;

    binom(int _n){
        n = _n;
        fac.assign(n+1,0);
        ifac.assign(n+1,0);
        
        fac[0] = 1;
        for (int i=1;i<=n;i++){
            fac[i] = fac[i-1]*i;
        }       
        ifac[n] = fac[n].inv();
        for (int i=n-1;i>=0;i--){
            ifac[i] = ifac[i+1]*(i+1);
        }
    }

    Mint C(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[b]*ifac[a-b];
    }

    Mint A(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[a-b];
    }
};

binom<Z> bn(5000);

void solve(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i=1;i<n;i++){
    	cin >> a[i];
    }

    vector<pair<int,int>> block;
    {
    	int l = 1;
    	while (l<n){
    		int r = l+1;
    		while (r<n && a[r]==a[l]) r++;
    		block.push_back({l,r-1});
    		l = r;
    	}
    }

    vector<vector<Z>> Q(n,vector<Z>(n+1));
    int pos = 0;
    for (int j=1;j<n;j++){
    	while (pos<block.size() && j>block[pos].second) pos++;
    	Z sum = 0; int f = 1;
    	vector<bool> vis(n+1,false);
    	for (int t=pos;t>=0;t--,f=-f){
    		int len = min(block[t].second,j)-block[t].first+1;
    		if (vis[a[block[t].first]]) break;
    		vis[a[block[t].first]] = true;
    		Q[j][a[block[t].first]] = sum;
    		sum += f*len*bn.fac[n-2-(pos-t)];
    	}
    	for (int x=1;x<=n;x++){
    		if (!vis[x]) Q[j][x] = sum;
    	}
    }

    vector<vector<Z>> C(n,vector<Z>(n+1));
    for (int j=1;j<n;j++){
    	for (int x=1;x<=n;x++){
    		C[j][x] = (j-1>=1 && a[j-1]==x)*C[j-1][x]+bn.fac[n-1]-Q[j-1][x];
    	}
    }

    ll res = 0;
    for (int j=1;j<n;j++){
    	for (int x=1;x<=n;x++){
    		Z ans = (x!=a[j])*C[j][x]+Q[j][x];
    		res ^= (ll)ans.val*j*x;
    	}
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