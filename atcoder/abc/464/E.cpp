//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

void solve(){
    int n,m,q;
    cin >> n >> m >> q;

    vector<array<int,3>> que(q+1);
    vector<vector<int>> suf(n+2,vector<int>(m+2));
    for (int i=1;i<=q;i++){
        int x,y;
        char ch;
        cin >> x >> y >> ch;
        que[i] = {x,y,ch-'A'};
        suf[x][y] = i;
    } 
    que[0] = {n,m,0};

    for (int i=n;i>=1;i--){
        for (int j=m;j>=1;j--){
            suf[i][j] = max({suf[i][j],suf[i+1][j],suf[i][j+1]});
        }
    }

    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            cout << (char)(que[suf[i][j]][2]+'A');
        }
        cout << '\n';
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
    