//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<string> trans(vector<string>& s){
    int n = s.size()-1;
    int m = s[1].size()-1;
    vector<string> t(m+1,string(n+1,'#'));
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            t[j][i] = s[i][j];
        }
    }
    return t;
}

void solve(){
    int n,m;
    cin >> n >> m;
    vector<string> s(n+1);
    for (int i=1;i<=n;i++){
        cin >> s[i];
        s[i] = ' '+s[i];
    }

    vector<vector<bool>> mark(n+1,vector<bool>(m+1,false));
    vector<string> T(18);
    T[1] = " ##########";
    T[2] = " ##########";
    T[3] = " ##########";
    T[4] = " ####..####";
    T[5] = " ###....###";
    T[6] = " ###....###";
    T[7] = " ####..####";
    T[8] = " ##########";
    T[9] = " ##########";
    T[10] = " ##########";
    T[11] = " ####..####";
    T[12] = " ###....###";
    T[13] = " ###....###";
    T[14] = " ####..####";
    T[15] = " ##########";
    T[16] = " ##########";
    T[17] = " ##########";
    auto T2 = trans(T);

    vector<string> P(11);
    P[1] = " ##########";
    P[2] = " ##########";
    P[3] = " ##########";
    P[4] = " ####..####";
    P[5] = " ###....###";
    P[6] = " ###....###";
    P[7] = " ####..####";
    P[8] = " ##########";
    P[9] = " ##########";
    P[10] = " ##########";

    auto cmp = [&](int x,int y,vector<string>& S){
        int R = S.size()-1, C = S[1].size()-1;
        if (x+R-1>n || y+C-1>m) return false;
        for (int r=1;r<=R;r++){
            for (int c=1;c<=C;c++){
                if (mark[x+r-1][y+c-1] || s[x+r-1][y+c-1]!=S[r][c]) return false;
            }
        }
        for (int r=1;r<=R;r++){
            for (int c=1;c<=C;c++){
                mark[x+r-1][y+c-1] = true;
            }
        }
        return true;
    };

    int res1 = 0, res2 = 0;
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            if (cmp(i,j,T)){
                res1++;
            }
            else if (cmp(i,j,T2)){
                res1++;
            }
            else if (cmp(i,j,P)){
                res2++;
            }
        }
    }
    cout << res1 << ' ' << res2 << "\n";
} 

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}