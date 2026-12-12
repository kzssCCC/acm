//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;
    int n = s.size();
    s = ' '+s;

    int res = 1;
    bool ok1=false,ok2=false;
    for (int i=2;i<=n-1;i++){
        if (s[i-1]==s[i+1]){
            if (s[i-1]==s[i]) ok1 = true;
            else ok2 = true;
        }
    }

    cout << res+ok1+ok2 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    