//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    string s;
    cin >> s;
    s = ' '+s;

    int odd=0,even=0;
    auto ck = [&](int x){
        return (x-1+2*n)%(2*n)+1;
    };

    for (int i=1;i<=2*n;i++){
        if (s[i]=='1'){
            if (s[ck(i+1)]=='0'){
                if (i&1) odd++;
                else even++;
            }
            else{
                if (i&1) even++;
                else odd++;
            }
        }
    }

    cout << odd << ' ' << even << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    