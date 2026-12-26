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

const int MOD = 998244353;
using Z = modint<MOD>;

const Z g = 3;
const Z ig = g.inv();

void ntt(vector<Z>& vec,int op){
    int n = vec.size();
    int B = 31-__builtin_clz(n);

    for (int i=0;i<n;i++){
        int rev = 0;
        for (int j=0;j<B;j++){
            rev <<= 1;
            rev |= i>>j&1;
        }
        if (i<rev){
            swap(vec[i],vec[rev]);
        }
    }

    for (int len=2;len<=n;len<<=1){
        Z W = op==0?g.qpow((MOD-1)/len):ig.qpow((MOD-1)/len);
        for (int i=0;i<n;i+=len){
            Z w = 1;
            for (int j=0;j<len/2;j++){
                Z u = vec[i+j];
                Z v = vec[i+j+len/2];
                vec[i+j] = u+w*v;
                vec[i+j+len/2] = u-w*v;
                w *= W;
            }
        }
    }
    
    if (op==1){
        Z temp = Z(n).inv();
        for (int i=0;i<n;i++){
            vec[i] *= temp;
        }
    }
}

vector<Z> mul(vector<Z>& A,vector<Z>& B){
    int n = A.size();
    int m = B.size();

    int N = 1;
    while (N<n+m-1){
        N <<= 1;
    }

    A.resize(N);
    B.resize(N);
    ntt(A,0);
    ntt(B,0);
    
    vector<Z> C(N);
    for (int i=0;i<N;i++){
        C[i] = A[i]*B[i];   
    }

    ntt(C,1);
    return C;
}

void solve(){
    int n,k;
    cin >> n >> k;

    k -= n;
    if (k>n){
        cout << 0 << '\n';
        return;
    }

    vector<vector<Z>> vec(n+1);
    for (int i=1;i<=n;i++){
        vec[i] = {Z(1)/i,Z(i-1)/i};
    }

    function<vector<Z>(int,int)> work = [&](int l,int r){
        if (l==r) return vec[l];
            
        int mid = l+r >> 1;
        auto A = work(l,mid);
        auto B = work(mid+1,r);
        auto C = mul(A,B);
        C.resize(min(k+1,(int)C.size()));
        return C;
    };

    auto C = work(1,n);
    cout << C[k] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
