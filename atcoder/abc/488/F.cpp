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
    vector<int> a(n+1),b(n+1),ref(n<<1|1);
    set<int> ban;
    for (int i=1;i<=n;i++){
    	cin >> a[i] >> b[i];
    	if (a[i]==b[i]){
    		ban.insert(a[i]);
    	}
    	else{
    		ref[a[i]]++, ref[b[i]]++;
    	}
    }
    Z res = 0;
    vector<Z> q(n<<1|1),preq(n<<1|1);
    for (int i=1;i<=n<<1;i++){
    	if (!ban.count(i)){
    		q[i] = 1/Z(2).qpow(ref[i]);
    	}
    	preq[i] = preq[i-1]+q[i];
    	res -= q[i]*(2*n-1);
    	res += q[i]*preq[i-1];
    }
    res += (ll)2*n*(2*n-1)/2;
    set<pair<int,int>> st;
    for (int i=1;i<=n;i++){
    	if (a[i]!=b[i]) st.insert({min(a[i],b[i]),max(a[i],b[i])});
    }
    for (auto& [u,v]:st){
    	res -= q[u]*q[v];
    }
    res *= 2;
    for (int i=1;i<=n<<1;i++){
    	res += 1-q[i];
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