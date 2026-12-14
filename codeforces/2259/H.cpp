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
    int n;
    cin >> n;

    vector<int> b(n+1),diff(n+2);
    for (int i=1;i<=n;i++){
        cin >> b[i];

        if (b[i]>0){
            int l = max(1,i-b[i]+1);
            int r = min(n,i+b[i]-1);
            diff[l]++,diff[r+1]--; 
        }
    }

    if (count(b.begin()+1,b.end(),-1)==n){
        cout << Z(2).qpow(n)-1 << '\n';
        return; 
    }

    vector<int> a;
    for (int i=1;i<=n;i++){
        diff[i] += diff[i-1]; 
        if (diff[i]==0) a.push_back(i); 
    }    

    int m = a.size();
    vector<bool> must(m,false),need(m,false);

    auto find = [&](int x){
        if (x<1 || x>n) return -1;
        int pos = lower_bound(a.begin(),a.end(),x)-a.begin();
        if (pos==m || a[pos]!=x) return -1;
        return pos;
    };

    for (int i=1;i<=n;i++){
        if (b[i]==0){
            int j = find(i);

            if (j==-1){
                cout << 0 << '\n';
                return;
            }

            must[j] = true;
        } 
        else if (b[i]>0){
            int l = find(i-b[i]);
            int r = find(i+b[i]);

            if (l==-1 && r==-1){
                cout << 0 << '\n';
                return;
            }

            if (l==-1){
                must[r] = true;
            }
            else if (r==-1){
                must[l] = true;
            }
            else{
                need[r] = true;
            }
        }
    }

    array<Z,2> dp = {1,0};
    for (int i=0;i<m;i++){
        array<Z,2> ndp = {0,0};
        ndp[1] = dp[0]+dp[1];

        if (!must[i]){
            if (need[i]){
                ndp[0] = dp[1];
            }
            else{
                ndp[0] = dp[0]+dp[1];
            }
        }

        dp = ndp;   
    } 

    cout << dp[0]+dp[1] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    