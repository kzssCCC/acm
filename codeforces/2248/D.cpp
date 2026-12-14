//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;

    string s,t;
    cin >> s >> t;
    s = ' '+s;
    t = ' '+t;

    vector<int> pre01(n+1),pre10(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
        pre01[i] = pre01[i-1]+(s[i]=='0' && t[i]=='1');
        pre10[i] = pre10[i-1]+(s[i]=='1' && t[i]=='0');
        pre[i] = pre[i-1]+(s[i]==t[i]);
    }

    while (q--){
        int l,r;
        cin >> l >> r;

        int need = max(pre01[r]-pre01[l-1],pre10[r]-pre10[l-1])-min(pre01[r]-pre01[l-1],pre10[r]-pre10[l-1]);
        if (pre[r]-pre[l-1]>=need){
            cout << "YES" << '\n';
        }
        else{
            cout << "NO" << '\n';
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    