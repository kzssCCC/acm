//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

void solve(){
    string s;
    int k;
    cin >> s >> k;

    for (auto& ch:s){
        ch = tolower(ch);
    }

    int n = s.size();
    s = ' '+s;

    vector<int> pre(n+1);
    for (int i=1;i<=n;i++){
        pre[i] = pre[i-1]+(i-2>=1 && s[i-2]=='a' && s[i-1]=='b' && s[i]=='c');
    }

    vector<vector<int>> dp(n+1,vector<int>(k+1,INF));
    for (int i=0;i<=n;i++){
        dp[i][0] = 0;
    }

    for (int i=1;i<=n;i++){
        for (int j=0;j<=k;j++){
            if (i-3>=0 && dp[i-3][j]!=INF){
                int nj = pre[i-3]+j+1-pre[i];
                if (nj>=0 && nj<=k){
                    dp[i][nj] = min(dp[i][nj],dp[i-3][j]+(s[i-2]!='a')+(s[i-1]!='b')+(s[i]!='c'));
                }
            }
            if (dp[i-1][j]!=INF){
                int nj = pre[i-1]+j-pre[i];
                if (nj>=0 && nj<=k){
                    dp[i][nj] = min(dp[i][nj],dp[i-1][j]);
                }
            }  
        }
    }

    if (dp[n][k]==INF){
        cout << -1 << '\n';
    }
    else{
        cout << dp[n][k] << '\n';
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
