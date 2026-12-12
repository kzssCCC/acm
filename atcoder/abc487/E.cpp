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

class sieve{
public:
	int n;
	vector<int> prime;
	vector<bool> f;
	vector<int> phi;
	vector<int> mu;
	
	sieve(int _n){
		n = _n;

		phi = vector<int>(n+1);
		phi[1] = 1;

		mu = vector<int>(n+1);
		mu[1] = 1;

		f = vector<bool>(n+1,true);
		f[0] = f[1] = false;
		
		for (int i=2;i<=n;i++){
			if (f[i]){
				prime.push_back(i);
				phi[i] = i-1;
				mu[i] = -1;
			}
			
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;

				if (i%v==0){
					phi[v*i] = phi[i]*v;
					mu[v*i] = 0;
					break;
				}

				phi[v*i] = phi[i]*phi[v];
				mu[v*i] = mu[v]*mu[i];
			}
		}
	}
	
	vector<int> factorize(int x){
		vector<int> res;
		
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				res.push_back(v);
				while (x%v==0) x/=v;
			}
		}
		if (x>1) res.push_back(x);
		
		return res;
	}
	
	vector<pair<int,int>> factorize_cnt(ll x){
		vector<pair<int,int>> res;
		
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				pair<int,int> pr{v,0};
				while (x%v==0){
					pr.second++;
					x/=v;
				}
				res.push_back(pr);
			}
		}
		if (x>1) res.emplace_back(x,1);
		return res;
	}
};

sieve se(1e6);

ll qpow(ll a,ll b,int m){
	ll res = 1;
	a %= m;
	while (b){
		if (b&1) res = res*a%m;
		a = a*a%m;
		b >>= 1;
	}
	return res;
}

int getord(int a,int m){
	int p = se.phi[m];
	auto fac = se.factorize(p);
	for (auto& v:fac){
		while (p%v==0 && qpow(a,p/v,m)==1) p/=v;
	}
	return p;
}

void solve(){
    int a,b; ll k;
    cin >> a >> b >> k;
    if (__gcd(10,a)>1){
    	cout << -1 << '\n';
    	return;
    }

    if (__gcd(10,b)>1){
    	int d = getord(10,a);
    	Z res = Z(10).qpow(k*d)-1;
    	cout << res << '\n';
  		return;
    }

   	int d1 = getord(10,a);
   	int d2 = getord(10,b);
   	int d = d2/__gcd(d1,d2);
   	if (d==1){
   		cout << -1 << '\n';
   		return;
   	}

   	ll p = k/(d-1), q = k%(d-1);
   	ll c = p*d+q;
   	if (q==0) c--;
   	Z res = Z(10).qpow(d1*c)-1;
   	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}