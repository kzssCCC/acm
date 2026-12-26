//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;
    int n = s.size();
    int m = 2*n+1;
    string t(m,'#');

    for (int i=0;i<n;i++){
        t[2*i+1] = s[i];
    }

    ll res = 0;
    for (int i=0;i<m;i++){
        int len = 0;
        int cnt = 0;
        while (i-len>=0 && i+len<m){
            if (t[i-len]!=t[i+len]){
                if (cnt==1) break;
                else cnt++;
            }
            len++;
        }

        res += len/2;
    }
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
    