//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    char c;
    cin >> n >> c;

    string s;
    cin >> s;

    int i=0,j=n-1;
    int cnt = 0;
    while (i<j){
        if (s[i]==s[j]){
            i++,j--;
            continue;
        }

        cnt += s[i]!=c;
        cnt += s[j]!=c;
        i++,j--;
    }

    cout << cnt << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    