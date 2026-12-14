//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;

    string s;
    cin >> s;
    s = ' '+s;

    int c0 = count(s.begin()+1,s.end(),'0');
    int c1 = n-c0;

    ll res = 0;
    for (int i=2;i<=n;i++){
        if (s[i]!=s[i-1]){
            res += (ll)(i-1)*(n-i+1);
        }
    }

    cout << (res+(ll)c0*c1)/2 << ' ';
    while (q--){
        int pos;
        cin >> pos;

        if (pos-1>=1 && s[pos-1]!=s[pos]){
            res -= (ll)(pos-1)*(n-pos+1);
        }
        if (pos+1<=n && s[pos]!=s[pos+1]){
            res -= (ll)pos*(n-pos);
        }

        if (s[pos]=='1'){
            s[pos] = '0';
            c1--,c0++;
        }
        else{
            s[pos] = '1';
            c0--,c1++;
        }

        if (pos-1>=1 && s[pos-1]!=s[pos]){
            res += (ll)(pos-1)*(n-pos+1);
        }
        if (pos+1<=n && s[pos]!=s[pos+1]){
            res += (ll)pos*(n-pos);
        }

        cout << (res+(ll)c0*c1)/2 << ' ';
    }

    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    