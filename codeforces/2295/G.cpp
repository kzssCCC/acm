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
const int MOD = 1e9+7;
using Z = modint<MOD>;

struct sieve{
	int n;
	vector<bool> f;
	vector<int> prime,phi;
	sieve(int _n){
		n = _n;
		init();
	}

	void init(){
		f.assign(n+1,true);
		phi.assign(n+1,0);
		f[0] = f[1] = false;
		phi[1] = 1;
		for (int i=2;i<=n;i++){
			if (f[i]){
				prime.push_back(i);
				phi[i] = i-1;
			}
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;
				if (i%v==0){
					phi[i*v] = phi[i]*v;
					break;
				}
				phi[i*v] = phi[i]*phi[v];
			}
		}
	}
};

sieve se(1e7);

void solve(){
	int n;
	cin >> n;
	Z res = 0;
	for (int d=1;d<=n<<1;d++){
		Z p = n/d;
		res += se.phi[d]*p*p*p;
		if (d%2==0){
			Z q = (n-d/2)/d+1;
			res += se.phi[d]*q*q*q;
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