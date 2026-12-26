//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,L;
    cin >> n >> L;
    
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    } 

    vector<vector<vector<double>>> dp(L+1,vector<vector<double>>(n+1,vector<double>(n+1)));
    for (int l=1;l<=L;l++){
        for (int x=0;x<=n;x++){
            for (int y=0;y<=n-x;y++){
                int m = 2*x+y;
                if (x-1>=0){
                    dp[l][x][y] += (dp[l][x-1][y]+1)*(2.0*x/m)*(1.0/(m-1));
                }
                if (x-2>=0 && y+2<=n){
                    dp[l][x][y] += dp[l-1][x-2][y+2]*(2.0*x/m)*((2.0*x-2)/(m-1));
                }
                if (x-1>=0){
                    dp[l][x][y] += (dp[l-1][x-1][y]+(l>1))*(2.0*x/m)*(1.0*y/(m-1));
                }
                if (y-1>=0){
                    dp[l][x][y] += (dp[l][x][y-1]+1)*(y*1.0/m);
                }
            }
        }
    }

    ll sum = accumulate(a.begin()+1,a.end(),0ll);
    double res = sum*1.0/n*dp[L][n][0];
    cout << fixed << setprecision(12) << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    