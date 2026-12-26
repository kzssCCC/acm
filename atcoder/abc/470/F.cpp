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

class dsu{
public:
    int n,cnt_cc;
    vector<int> p,sz;
    
    dsu(int _n){
        n = _n;
        cnt_cc = n;
        p = vector<int>(n+1);
        for (int i=1;i<=n;i++){
            p[i] = i;
        }
        
        sz = vector<int>(n+1,1);
    }
    
    int find(int x){
        int root = x;
        while (p[root]!=root) root = p[root];
        
        while (x!=root){
            int next = p[x];
            p[x] = root;
            x = next;
        }
        
        return root;
    }
    
    void unite(int a,int b){
        a = find(a);
        b = find(b);
        
        if (a==b) return;
        
        if (sz[a]>=sz[b]){
            sz[a] += sz[b];
            p[b] = a;
        }
        else{
            sz[b] += sz[a];
            p[a] = b;
        }
        
        cnt_cc--;
    }
};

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

binom bn(2e5);

void solve(){
    int n,m;
    cin >> n >> m;

    string s;
    cin >> s;
    s = ' '+s;

    dsu ds(n);

    for (int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        ds.unite(u,v);
    }

    map<int,vector<int>> mp;
    for (int i=1;i<=n;i++){
        if (!mp.count(ds.find(i))){
            mp[ds.find(i)] = vector<int>(26);
        }
        mp[ds.find(i)][s[i]-'a']++;
    }

    Z res = 1;
    bool loop = false;
    for (auto& [rt,cnt]:mp){
        int total = accumulate(cnt.begin(),cnt.end(),0);
        res *= bn.fac[total];
        for (auto& c:cnt){
            res *= bn.ifac[c];
            if (c>1) loop = true;
        }
    }

    if (!loop) res /= 2;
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
    