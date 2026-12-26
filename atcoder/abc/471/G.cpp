//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

using u32 = unsigned int;
using u64 = unsigned long long;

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
const int MOD = 998244353;
using Z = modint<MOD>;

const Z g = 3;
const Z ig = g.inv();

void ntt(vector<Z>& a,int op){
    int n = a.size();
    int B = 31-__builtin_clz(n);
    for (int i=0;i<n;i++){
        int rev = 0;
        for (int j=0;j<B;j++){
            rev <<= 1;
            rev |= i>>j&1;   
        }
        if (i<rev){
            swap(a[i],a[rev]);
        }
    }

    for (int len=2;len<=n;len<<=1){
        Z W = op==0?g.qpow((MOD-1)/len):ig.qpow((MOD-1)/len);
        for (int i=0;i<n;i+=len){
            Z w = 1;
            for (int j=0;j<len/2;j++){
                Z u = a[i+j];
                Z v = a[i+j+len/2];
                a[i+j] = u+v*w;
                a[i+j+len/2] = u-v*w;
                w *= W;            
            }
        }
    }   

    if (op==1){
        Z in = Z(n).inv();
        for (int i=0;i<n;i++){
            a[i] *= in;
        }
    }
}

vector<Z> mul(vector<Z>& a,vector<Z>& b){
    int lim = a.size()+b.size()-1;
    int N = 1;
    while (N<lim){
        N <<= 1;
    }

    a.resize(N);
    b.resize(N);
    ntt(a,0);
    ntt(b,0);

    vector<Z> c(N);
    for (int i=0;i<N;i++){
        c[i] = a[i]*b[i];
    }

    ntt(c,1);
    c.resize(lim);
    return c;
}

void solve(){
    int n,K;
    vector<int> a;

    {
        u64 seed;
        int m;
        cin >> n >> K >> seed >> m;
        a.resize(n+1);
        vector<int> b(m+1);

        for (int i=1;i<=m;i++){
            cin >> b[i];
        }

        u64 state = seed;
        u64 x,y,r;

        for (int i=1;i<=n;i++){
            if (i<=m){
                a[i] = b[i];
                continue;
            }

            x = (u32)(((state>>18)^state)>>27);
            r = state >> 59;
            y = (u32)((x>>r)+(x<<32-r));
            a[i] = y%K;
            state = state*6364136223846793005+2026081520260815;
        }
    }

    vector<int> V(2*K);
    for (int i=0;i<K;i++){
        cin >> V[i];
        V[i+K] = V[i];
    }

    vector<Z> res(K);
    vector<vector<Z>> C(K,vector<Z>(K));
    for (int i=2;i<=n;i++){
        C[a[i-1]][a[i]]++;
    }

    for (int k=0;k<K;k++){
        if (V[a[1]+k]){
            res[k]++;
        }
    }

    vector<Z> rV(2*K);
    for (int i=0;i<2*K;i++){
        rV[i] = V[2*K-1-i];
    }

    for (int a=0;a<K;a++){
        auto P = C[a];
        auto Q = rV;
        auto T = mul(P,Q);

        for (int k=0;k<K;k++){
            res[k] += (1-V[a+k])*T[2*K-1-k];
        }
    }

    for (int k=0;k<K;k++){
        cout << res[k] << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    