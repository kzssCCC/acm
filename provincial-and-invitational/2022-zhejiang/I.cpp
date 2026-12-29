//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct manacher{
    int n,m;
    vector<int> p;
    string s,t;
    manacher(string _s){
        s = _s;
        n = s.size();
        m = 2*n+1;
        p.assign(m,0);
        t = string(m,'#');
        for (int i=0;i<n;i++){
            t[2*i+1] = s[i];
        }
        int r = 0, c = 0;
        for (int i=0;i<m;i++){
            int len = r>i?min(p[2*c-i],r-i):1;
            while (i+len<m && i-len>=0 && t[i+len]==t[i-len]) len++;
            if (i+len>r){
                r = i+len;
                c = i;
            }
            p[i] = len;
        }
    }

    bool check(int l,int r){
        int L = 2*l+1;
        int R = 2*r+1;
        return p[L+R>>1]-1>=r-l+1;
    }
};

void solve(){
    int n,q; string s;
    cin >> n >> q >> s;
    manacher g(s);
    vector<vector<int>> pre0(n,vector<int>(26)),pre1(n,vector<int>(26));
    for (int i=0;i<n;i++){
        int c = s[i]-'a';
        for (int j=0;j<26;j++){
            pre0[i][j] = (i-1>=0?pre0[i-1][j]:0)+(i%2==0 && j==c);
            pre1[i][j] = (i-1>=0?pre1[i-1][j]:0)+(i&1 && j==c);
        }
    }

    auto get0 = [&](int l,int r,int c){
        return pre0[r][c]-(l-1>=0?pre0[l-1][c]:0);
    };

    auto get1 = [&](int l,int r,int c){
        return pre1[r][c]-(l-1>=0?pre1[l-1][c]:0);
    };

    auto valid = [&](int l,int r){
        int odd,even;
        if ((r-l+1)&1){
            if (l&1){
                odd = (r-l+2)/2;
                even = (r-l+1)/2;
            }
            else{
                even = (r-l+2)/2;
                odd = (r-l+1)/2;
            }
        }
        else{
            odd = even = (r-l+1)/2;
        }
        bool ok0 = false, ok1 = false;
        for (int c=0;c<26;c++){
            if (get0(l,r,c)==even) ok0 = true;
            if (get1(l,r,c)==odd) ok1 = true;
        }
        return ok0 && ok1;
    };

    while (q--){
        int l,r;
        cin >> l >> r;
        l--, r--;
        if (g.check(l,r) || valid(l,r)){
            cout << "Budada\n";
            continue;
        }
        if (valid(l+1,r) && !g.check(l+1,r) || valid(l,r-1) && !g.check(l,r-1) || (r-l+1)&1){
            cout << "Putata\n";
        }
        else{
            cout << "Budada\n";
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}