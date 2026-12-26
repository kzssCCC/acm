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

struct binom{
    int n;
    vector<Z> fac,inv;

    binom(int _n){
        n = _n;
        fac.assign(n+1,0);
        inv.assign(n+1,0);
        
        fac[0] = 1;
        for (int i=1;i<=n;i++){
            fac[i] = fac[i-1]*i;
        }       
        inv[n] = fac[n].inv();
        for (int i=n-1;i>=0;i--){
            inv[i] = inv[i+1]*(i+1);
        }
    }

    Z C(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*inv[b]*inv[a-b];
    }

    Z A(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*inv[a-b];
    }
};

const int MAXN = 2e5;
binom bn(MAXN);
const Z inv2 = Z(2).inv();

void solve(){
    int n;
    cin >> n;

    vector<int> a(2*n+1);
    for (int i=1;i<=2*n;i++){
        cin >> a[i];
    }   
    int mx = *max_element(a.begin()+1,a.end());

    int p=0,q=0,u=0,v=0,w=0;
    for (int i=2;i<=2*n;i+=2){
        int low = min(a[i-1],a[i]);        
        int high = max(a[i-1],a[i]);
        if (high==mx && low==mx) p++;
        if (high==mx && low<mx) q++;
        if (high==mx && low==mx-1) u++;
        if (high==mx-1 && low==mx-1) v++;
        if (high==mx-1 && low<mx-1) w++;               
    }

    auto F = [&](int n,int c)->Z{
        if (n<0 || c<0) return 0;
        Z res = 0;
        for (int k=0;k<=n;k++){
            res += bn.C(n,k)/(c+k);
        }
        res *= inv2.qpow(n);
        return res;
    };

    Z f1=F(q,p),f2=F(q-1,p+1),f3=F(w,q+u+v),f4=F(w-1,q+u+v+1);

    for (int i=1;i<=2*n;i++){
        int j = i&1?i+1:i-1;    
        Z res = 0;
        if (max(a[i],a[j])==mx && min(a[i],a[j])==mx){
            res += inv2*f1;
        }
        if (max(a[i],a[j])==mx && min(a[i],a[j])<mx && a[i]==mx){
            res += inv2*f2;
        }
        if (p==0){
            if (a[i]==mx || max(a[i],a[j])==mx && a[i]==mx-1){
                res += inv2.qpow(q)*f3;
            }
            if (a[i]==mx-1 && a[j]==mx-1){
                res += inv2.qpow(q+1)*f3;
            }
            if (max(a[i],a[j])==mx-1 && min(a[i],a[j])<mx-1 && a[i]==mx-1){
                res += inv2.qpow(q+1)*f4;
            }
        }
        cout << res << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
