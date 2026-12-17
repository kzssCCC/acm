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
    int n;
    cin >> n;
    vector<int> a(n+1);
    vector<bool> f(3*n+1,false);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	f[a[i]] = true;
    }

 	auto get = [&](int u){
 		return (u<<1)&((1<<4)-1);
 	};

 	auto valid = [&](int u){
 		if (u>>3&1) return __builtin_popcount(u^(1<<3))==2;
 		else return true;
 	};

 	Z res = 0;
    vector<Z> dp(16);
 	dp[0] = 1;
 	for (int i=1;i<=3*n;i++){
 		vector<Z> ndp(16);
 		for (int u=0;u<16;u++){
 			if (f[i]){
 				int v = get(u)|1;
 				if (valid(v)){
 					ndp[v] += dp[u];
 					res += dp[u];
 				}
 			}
 			{
 				int v = get(u);
 				if (valid(v)) ndp[v] += dp[u];
 			}
 		}
 		swap(dp,ndp);
 	}   
 	int j = 1; 
 	for (int i=1;i<=n;i++){
 		j = max(i,j);
 		while (j<=n && a[j]-a[i]<3) j++;
 		res += n-j+1;
 	}
 	cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}