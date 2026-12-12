//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    int k = 0;
    int m = 0;
    for (int i=1;i<=n;i++){
        k |= i;
        m ^= i<<1;
    }
    k <<= 1;

    vector<int> idx;
    int t = 32-__builtin_clz(n);

    for (int i=t;i>=1;i--){
        if (k-1>>i&1){
            if (m>>i&1^1){
                idx.push_back(i);
            }
        }
        else{
            if (m>>i&1^1){
                idx.push_back(i);
            }
            break;
        }
    }

    if (idx.size()&1){
        idx.push_back(0);
    }

    vector<bool> vis(n+1,true);

    for (int i=1;i<idx.size();i+=2){
        int p = idx[i-1];
        int q = idx[i];

        for (int i=p;i>q;i--){
            vis[1<<i-1] = false;
        }
    }

    for (int i=1;i<=n;i++){
        cout << vis[i] << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}