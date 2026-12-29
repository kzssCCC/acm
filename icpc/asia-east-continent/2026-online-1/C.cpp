//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 998244353;

void solve(){
    int n;
    cin >> n;

    vector<int> cnt(n);
    for (int i=1;i<=n;i++){
        int x;
        cin >> x;
        cnt[x]++;
    }    

    int a=0,b=0;
    int c = n;
    ll res = 1;

    while (c--){
        if (a==b){
            res = res*2%MOD;
            cnt[a]--;
            a++;   
        }
        else{
            if (a>b && cnt[b] || b>a && cnt[a]==0){
                cnt[b]--;
                a++;
            }
            else{
                cnt[a]--;
                b++;
            }
        }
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
    