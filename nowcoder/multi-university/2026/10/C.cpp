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
using Z = modint<(int)1e9+7>;

struct binom{
    int n;
    vector<Z> fac,ifac;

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

    Z C(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[b]*ifac[a-b];
    }

    Z A(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[a-b];
    }
};

binom bn(300);

void solve(){
    int n,m,k;
    cin >> n >> m >> k;

    vector<int> a(k+1);
    for (int i=1;i<=k;i++){
        cin >> a[i];
    }

    vector<Z> F(n+k+2);
    for (int i=1;i<=n+k+1;i++){
        vector<Z> dp(n+1);
        Z p = Z(m-i+1)/(m+1);
        Z q = Z(i)/(m+1);

        vector<Z> facp(n+1,1),facq(n+1,1);
        for (int i=1;i<=n;i++){
            facp[i] = facp[i-1]*p;
            facq[i] = facq[i-1]*q;
        }

        for (int c=0;c<=n;c++){
            dp[c] = bn.C(n,c)*facp[c]*facq[n-c];
        }

        for (int j=1;j<=k;j++){
            vector<Z> ndp(n+1);
            for (int c=0;c<=n;c++){
                if (c>=a[j]){
                    ndp[c] += dp[c]*p;
                    if (c-1>=0){
                        ndp[c-1] += dp[c]*q;
                    }
                }
                else{
                    if (c+1<=n){
                        ndp[c+1] += dp[c]*p;
                    }
                    ndp[c] += dp[c]*q;
                }
            }
  
            for (int c=a[j];c<=n;c++){
                F[i] += dp[c];
            }
            dp = ndp;
        }  
    }

    vector<Z> G(n+k+2);
    for (int i=1;i<=n+k+1;i++){
        G[i] = G[i-1]+F[i];
    }

    Z res = 0;
    for (int i=1;i<=n+k+1;i++){
        Z cur = 1;
        for (int j=1;j<=n+k+1;j++){
            if (i==j) continue;
            cur *= Z(m-j)/(i-j);
        }
        cur *= G[i];
        res += cur;
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    