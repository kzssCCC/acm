//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; string s;
    cin >> n >> s;
    for (int i=0;i<n;i++){
        if (s[i]=='A') cout << "Alpha";
        else if (s[i]=='B') cout << "Bravo";
        else cout << "Charlie";
        cout << " \n"[i==n-1];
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