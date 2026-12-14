//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;

    string t;
    bool f1=false,f2=false;
    for (auto& ch:s){
        if (ch=='0' && !f1){
            f1 = true;
        }
        else if (ch=='1' && !f2){
            f2 = true;
        }
        else{
            t += ch;
        }
    }
    cout << t << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    