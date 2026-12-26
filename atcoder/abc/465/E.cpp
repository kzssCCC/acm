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
    string s;
    cin >> s;
    int n = s.size();
    s = ' '+s;

    vector<vector<vector<Z>>> dp(2,vector<vector<Z>>(3,vector<Z>(1<<10)));
    dp[1][0][0] = 1;
    
    for (int i=1;i<=n;i++){
        vector<vector<vector<Z>>> ndp(2,vector<vector<Z>>(3,vector<Z>(1<<10)));
        for (int u=0;u<=1;u++){
            for (int v=0;v<3;v++){
                for (int w=0;w<1<<10;w++){
                    if (dp[u][v][w]==0) continue;
                    for (int c=0;c<10;c++){
                        if (u==1 && c>s[i]-'0') continue;
                        int nu = u==1 && c==s[i]-'0';
                        int nv = (v+c)%3;
                        int nw = w==0&&c==0?0:w|(1<<c);
                        ndp[nu][nv][nw] += dp[u][v][w];
                    }
                }
            }
        }
        dp = ndp;
    } 

    Z res = 0;
    for (int u=0;u<=1;u++){
        for (int v=0;v<3;v++){
            for (int w=0;w<1<<10;w++){
                if (w==0) continue;
                if (v==0 && (w>>3&1^1) && __builtin_popcount(w)!=3 || v!=0 && (w>>3&1) && __builtin_popcount(w)!=3 || v!=0 && (w>>3&1^1) && __builtin_popcount(w)==3){
                    res += dp[u][v][w];
                }    
            }
        }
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
    