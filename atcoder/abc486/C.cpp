//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k; string s;
    cin >> n >> k >> s;
    
    int res = 0;
    for (int r=0;r<k;r++){
        int i = r;
        while (i<n){
            if (s[i]=='.'){
                i += k;
                continue;
            }
            int j = i;
            while (j<n && s[j]=='o') j += k;
            res++, i = j;
        }
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}