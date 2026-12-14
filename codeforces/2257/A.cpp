//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<string> s(n+1);
    vector<bool> vis(26,false);
    for (int i=1;i<=n;i++){
        cin >> s[i];
        vis[s[i][0]-'a'] = true;
    }  

    vector<string> t(m+1);
    bool ok = true;
    for (int i=1;i<=m;i++){
        cin >> t[i];
        for (auto& ch:t[i]){
            if (!vis[ch-'A']){
                ok = false;
                break;
            }
        }
    } 

    if (ok){
        cout << "YES" << '\n';
    }
    else{
        cout << "NO" << '\n';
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
    