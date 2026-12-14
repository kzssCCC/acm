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

void solve(){
    ll n;
    cin >> n;
    n++;

    vector<vector<vector<vector<Z>>>> dp(2,vector<vector<vector<Z>>>(2,vector<vector<Z>>(2,vector<Z>(2))));
    dp[1][1][1][0] = 1;

    for (int t=62;t>=0;t--){
        vector<vector<vector<vector<Z>>>> ndp(2,vector<vector<vector<Z>>>(2,vector<vector<Z>>(2,vector<Z>(2))));

        for (int u=0;u<=1;u++){
            for (int v=0;v<=1;v++){
                for (int w=0;w<=1;w++){
                    for (int c=0;c<=1;c++){
                        if (dp[u][v][w][c]==0) continue;

                        for (int i=0;i<=1;i++){
                            for (int j=0;j<=1;j++){
                                if ((i&j)!=c) continue;

                                int k = i^j;
                                int nu = u && i==0;

                                if (v && i>j) continue;
                                int nv = v && i==j;

                                if (w && j>(n>>t&1)) continue;
                                int nw = w && j==(n>>t&1);

                                ndp[nu][nv][nw][k] += dp[u][v][w][c];
                            }
                        }
                    }
                }
            }
        }

        dp = ndp;
    }

    cout << dp[0][0][0][0] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    