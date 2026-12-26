//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int fac[7];

void init(){
    fac[0] = 1;
    for (int i=1;i<=6;i++){
        fac[i] = fac[i-1]*10;
    }
}

int id(string& s){
    int res = 0;
    for (int i=0;i<6;i++){
        res += fac[i]*(s[i]-'0');
    }   
    return res;
}

void solve(){
    int n;
    cin >> n;

    vector<ll> pre(fac[6]);
    for (int i=1;i<=n;i++){
        string s;
        int v;
        cin >> s >> v;
        pre[id(s)] += v;
    }

    for (int i=0;i<6;i++){
        for (int u=0;u<fac[6];u++){
            if (u/fac[i]%10){
                pre[u] += pre[u-fac[i]];
            }
        }
    }

    int q;
    cin >> q;
    while (q--){
        string s,t;
        cin >> s >> t;
        bool ok = true;

        for (int i=0;i<6;i++){
            if (s[i]>t[i]){
                ok = false;
                break;
            }
        }
        if (!ok){
            cout << 0 << '\n';
            continue;
        }

        ll res = 0;
        for (int u=0;u<1<<6;u++){
            string cur;
            bool f = true;
            for (int i=0;i<6;i++){
                if (u>>i&1){
                    cur += t[i];
                }
                else{
                    if (s[i]=='0'){
                        f = false;
                        break;
                    }
                    cur += s[i]-1;
                }
            }   

            if (f){
                res += ((6-__builtin_popcount(u))&1?-1:1)*pre[id(cur)];
            }        
        }     
        cout << res << '\n';   
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    init();

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    