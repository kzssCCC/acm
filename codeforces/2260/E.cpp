//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;

    string s;
    cin >> s;
    s = "#"+s;

    vector<array<int,3>> pre(n+1,{0,0,0});
    for (int i=1;i<=n;i++){
        pre[i][0] = pre[i-1][0]+(s[i-1]=='0' && s[i]=='0');
        pre[i][1] = pre[i-1][1]+(s[i-1]=='1' && s[i]=='1');
        pre[i][2] = pre[i-1][2]+(s[i-1]=='0' && s[i]=='1');
    }

    while (q--){
        int l,r;
        cin >> l >> r;

        int a = pre[r][0]-pre[l][0]+(s[r]=='0' && s[l]=='0');
        int b = pre[r][2]-pre[l][2]+(s[r]=='0' && s[l]=='1');
        int c = pre[r][1]-pre[l][1]+(s[r]=='1' && s[l]=='1');

        int k = max({b,(a+b+1)/2,(b+c+1)/2,(a+b+c+2)/3});
        cout << 4*k-a-2*b-c << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    