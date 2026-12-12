//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    string s;
    cin >> s;
    s = ' '+s;

    int mx = n;
    while (mx>=1 && s[mx]=='0'){
        mx--;
    }

    int minn = 1;
    while (minn<=n && s[minn]=='0'){
        minn++;
    }

    if (count(s.begin()+1,s.end(),'1')==1){
        cout << 0 << '\n';
        return;
    }

    if (count(s.begin()+1,s.end(),'1')>2){
        cout << mx-minn << '\n';
        return;
    }

    if (minn+1==mx){
        cout << 1 << '\n';
    }
    else{
        int t = mx-1;
        while (t>=1 && s[t]=='1'){
            t--;
        }

        cout << mx-t << '\n';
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
