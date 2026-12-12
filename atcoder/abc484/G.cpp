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
	string S,X,Y;
	cin >> S >> X >> Y;
	int n = S.size(), a = X.size(), b = Y.size();

	auto valid = [&](char c1,char c2){
		return c1=='?' || c2=='?' || c1==c2;
	};

	auto go = [&](int u,char c){
		int v = 0;
		for (int i=0;i<16;i++){
			if (u>>i&1){
				if (i<a-1){
					if (valid(X[i+1],c)) v |= 1<<i+1;
				}
				else if (i==a-1){
					if (valid(X[0],c)) v |= 1;
					if (valid(Y[0],c)) v |= 1<<8;
				}
				else if (i<b+7){
					if (valid(Y[i-8+1],c)) v |= 1<<i+1;
				}
				else if (i==b+7){
					if (valid(X[0],c)) v |= 1;
				}
			}
		}
		return v;
	};

	vector<Z> dp(1<<16);
	dp[(1<<a-1)] = 1;
	for (int i=0;i<n;i++){
		vector<Z> ndp(1<<16);
		for (int u=0;u<1<<16;u++){
			if (dp[u]==0) continue;
			if (S[i]=='?'){
				ndp[go(u,'0')] += dp[u];		
				ndp[go(u,'1')] += dp[u];		
			}
			else{
				ndp[go(u,S[i])] += dp[u];
			}
		}
		swap(dp,ndp);
	}

	Z res = 0;
	for (int u=0;u<1<<16;u++){
		if (u>>(a-1)&1 || u>>(b+7)&1) res += dp[u];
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