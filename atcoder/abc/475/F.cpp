//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<string> S(n+1);
    for (int i=1;i<=n;i++){
        cin >> S[i];
        S[i] = ' '+S[i];
    }

    if (n>m){
        vector<string> T(m+1,string(n+1,'$'));
        for (int i=1;i<=n;i++){
            for (int j=1;j<=m;j++){
                T[j][i] = S[i][j];
            }
        }

        S = T;
        swap(n,m);
    }

    vector<vector<int>> pre(n+1,vector<int>(m+1));
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            pre[i][j] = pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1]+(S[i][j]=='.');
        }
    }

    auto cal = [&](int x1,int y1,int x2,int y2){
        return pre[x2][y2]-pre[x1-1][y2]-pre[x2][y1-1]+pre[x1-1][y1-1];
    };

    ll res = 1;
    for (int u=1;u<=n;u++){
        for (int d=u;d<=n;d++){
            vector<int> wait;
            for (int j=1;j<=m;j++){
                if (cal(u,j,d,j)) wait.push_back(j);
            }

            int len = wait.size();
            int j = 0;
            for (int i=0;i<len;i++){
                j = max(i,j);
                while (j<len && (cal(u,wait[i],u,wait[j])==0 || cal(d,wait[i],d,wait[j])==0)){
                    j++;
                }

                res += len-j;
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
    