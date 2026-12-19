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

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }

    vector<int> ord(n+1);
    iota(ord.begin(),ord.end(),0);
    sort(ord.begin()+1,ord.end(),[&](int i,int j){
        return p[i]>p[j];
    });

    vector<int> fa(n+1),sz(n+1,1),cap(n+1,1);
    iota(fa.begin(),fa.end(),0);

    auto find = [&](int u){
        int v = u;
        while (fa[v]!=v){
            v = fa[v];
        }

        while (u!=v){
            int next = fa[u];
            fa[u] = v;
            u = next;
        }
        return v;
    };

    auto unite = [&](int x,int y){
        x = find(x);
        y = find(y);
        if (x==y || cap[x]==0 || cap[y]==0) return;

        if (sz[x]>=sz[y]){
            fa[y] = x;
            sz[x] += sz[y];
            cap[x] += cap[y];
        }
        else{
            fa[x] = y;
            sz[y] += sz[x];
            cap[y] += cap[x];
        }
    };

    Z res = 1;
    for (int t=1;t<=n;t++){
        int x = ord[t];
        res *= cap[find(x)]--;

        if (x-1>=1 && x+1<=n){
            unite(x-1,x+1);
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
    