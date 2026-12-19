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
    string s,p;
    cin >> s >> p;

    int ls = s.size();
    int lp = p.size();
    s = ' '+s;
    p = ' '+p;

    vector<int> next(lp+2,1);
    {
        int cmp=1,cur=3;
        while (cur<=lp+1){
            if (p[cmp]==p[cur-1]){
                next[cur] = cmp+1;
                cur++,cmp++;
            }
            else if (next[cmp]!=1){
                cmp = next[cmp];
            }
            else{
                cur++;
            }
        }
    }

    vector<bool> cp(ls+1,false);
    {
        int i=1,j=1;
        while (i<=ls){
            if (s[i]==p[j]){
                i++,j++;
            }
            else if (next[j]!=1){
                j = next[j];
            }
            else{
                i++;
            }

            if (j==lp+1){
                cp[i-lp] = true;
                j = next[j];       
            }
        }
    } 

    int n = ls;
    vector<int> L(n+1);
    {
        int j = 1;
        for (int i=1;i<=n;i++){
            j = max(j,i);
            while (j<=n && !cp[j]){
                j++;
            }

            if (j<=n) L[i] = j+lp-i-1;
            else L[i] = n-i+1;
        }
    }

    vector<int> sa(n+1),rk(n+1),height(n+1);
    {
        int m = 255;
        vector<int> cnt(max(n,m)+1),ord(n+1);
        for (int i=1;i<=n;i++){
            rk[i] = (unsigned char)s[i];
            cnt[rk[i]]++;
        }

        for (int i=1;i<=m;i++){
            cnt[i] += cnt[i-1];
        }

        for (int i=n;i>=1;i--){
            sa[cnt[rk[i]]--] = i;
        }

        for (int k=1;1;k<<=1){
            int tot = 1;
            for (int i=n-k+1;i<=n;i++){
                ord[tot++] = i;
            }           

            for (int i=1;i<=n;i++){
                if (sa[i]>k){
                    ord[tot++] = sa[i]-k;        
                }
            }

            fill(cnt.begin(),cnt.begin()+m+1,0);
            for (int i=1;i<=n;i++){
                cnt[rk[ord[i]]]++;
            }

            for (int i=1;i<=m;i++){
                cnt[i] += cnt[i-1]; 
            }

            for (int i=n;i>=1;i--){
                sa[cnt[rk[ord[i]]]--] = ord[i];
            }

            swap(ord,rk);
            rk[sa[1]] = 1;
            for (int i=2;i<=n;i++){
                pair<int,int> p1 = {ord[sa[i-1]],sa[i-1]+k<=n?ord[sa[i-1]+k]:-1};
                pair<int,int> p2 = {ord[sa[i]],sa[i]+k<=n?ord[sa[i]+k]:-1};
                rk[sa[i]] = rk[sa[i-1]]+(p1<p2);
            }

            m = rk[sa[n]];
            if (m==n) break;
        }

        int k = 0;
        for (int i=1;i<=n;i++){
            if (rk[i]==1) continue;
            int j = sa[rk[i]-1];

            while (i+k<=n && j+k<=n && s[i+k]==s[j+k]){
                k++;
            }

            height[rk[i]] = k;
            k = max(0,k-1);
        }
    }

    vector<int> depth{0},fa{0},mx{0};
    stack<int> stk;
    stk.push(0);

    for (int i=1;i<=n;i++){
        int last = -1;
        while (!stk.empty() && depth[stk.top()]>height[i]){
            last = stk.top();
            stk.pop();
        }

        depth.push_back(0);
        fa.push_back(0);
        mx.push_back(0);
        int cur = depth.size()-1;

        if (depth[stk.top()]==height[i]){
            fa[cur] = stk.top();
            depth[cur] = n-sa[i]+1;
            mx[cur] = L[sa[i]];
            stk.push(cur);
        }
        else{
            depth.push_back(0);
            fa.push_back(0);
            mx.push_back(0);
            int temp = depth.size()-1;

            depth[temp] = height[i];
            fa[temp] = stk.top();
            fa[last] = temp;

            depth[cur] = n-sa[i]+1;
            mx[cur] = L[sa[i]];
            fa[cur] = temp;
            stk.push(temp);
            stk.push(cur);
        }
    }

    int tot = depth.size();
    vector<vector<int>> adj(tot);
    for (int i=1;i<tot;i++){
        adj[fa[i]].push_back(i);
    }

    vector<Z> dp(tot);
    function<void(int)> dfs = [&](int u){
        Z cur = 1;
        for (auto& v:adj[u]){
            dfs(v);
            mx[u] = max(mx[u],mx[v]);

            if (mx[v]>=depth[v]){
                cur *= dp[v]+depth[v]-depth[u]-1;
            }
            else if (mx[v]>depth[u]){
                cur *= mx[v]-depth[u]+1;
            }
        }

        dp[u] = cur+(u!=0);
    };
    dfs(0);

    cout << dp[0]-1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    