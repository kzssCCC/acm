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

struct node{
    Z a,b,c,d;
    node(Z a=0,Z b=0,Z c=0,Z d=0):a(a),b(b),c(c),d(d){}
};

void solve(){
    ll n,d;
    cin >> n >> d;

    vector<vector<vector<node>>> dp(2,vector<vector<node>>(2,vector<node>(3)));
    dp[0][0][1] = {0,0,1,0};

    for (int i=0;i<=60;i++){
        vector<vector<vector<node>>> ndp(2,vector<vector<node>>(2,vector<node>(3)));
        for (int c1=0;c1<=1;c1++){
            for (int c2=0;c2<=1;c2++){
                for (int op=0;op<=2;op++){
                    for (int t=0;t<=1;t++){
                        int d1 = (c1+t)%2;
                        int nc1 = (c1+t)/2;
                        int d2 = (c2+t+(d>>i&1))%2;
                        int nc2 = (c2+t+(d>>i&1))/2;
                        int nop;
                        if (d1!=(n>>i&1)){
                            nop = d1>(n>>i&1)?2:0;
                        }
                        else{
                            nop = op;
                        }

                        ndp[nc1][nc2][nop].a += dp[c1][c2][op].a+d1*dp[c1][c2][op].c;
                        ndp[nc1][nc2][nop].b += dp[c1][c2][op].b+d2*dp[c1][c2][op].c;
                        ndp[nc1][nc2][nop].c += dp[c1][c2][op].c;
                        ndp[nc1][nc2][nop].d += dp[c1][c2][op].d+dp[c1][c2][op].a*d2+dp[c1][c2][op].b*d1+d1*d2*dp[c1][c2][op].c; 
                    }
                }
            }
        }
        dp = ndp;
    }

    Z res = 0;
    for (int c2=0;c2<=1;c2++){
        for (int op=0;op<=2;op++){
            if (op==1 || op==0){
                res += dp[0][c2][op].d;
            }
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
