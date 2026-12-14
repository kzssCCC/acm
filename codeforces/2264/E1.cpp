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
    
    vector<ll> factorize(ll x){
        vector<ll> res;
        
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
    
    vector<pair<ll,int>> factorize_cnt(ll x){
        vector<pair<ll,int>> res;
        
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

const int MAXN = 3000;
sieve se(MAXN);
int need[MAXN+1];

void init(){
    for (int i=1;i<=MAXN;i++){
        auto vec = se.factorize(i);
        need[i] = 1;
        for (auto& v:vec){
            need[i] *= v;
            if (need[i]>MAXN) break;
        }  
    }
}

void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }
    sort(a.begin()+1,a.end());

    vector<vector<Z>> dp(n+1,vector<Z>(n+1));
    for (int i=1;i<=n;i++){
        for (int j=i;j<=n;j++){
            if (i==j){
                dp[i][j] = i;
                continue;
            }

            if (i%need[j]==0){
                dp[i][j] = dp[i-1][j-1];
            }
            else{
                dp[i][j] = dp[i][j-1];
            }
        }
    }

    Z res = 0;
    for (int i=1;i<=n;i++){
        for (int j=i;j<=n;j++){
            res += dp[a[i]][a[j]]*Z(2).qpow(max(0,j-i-1));
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    init();

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    