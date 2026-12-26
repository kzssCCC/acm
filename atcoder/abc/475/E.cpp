//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m,k;
    cin >> n >> m >> k;

    string T;
    cin >> T;

    vector<string> S(n+1);
    for (int i=1;i<=n;i++){
        cin >> S[i];
        for (int j=0;j<k;j++){
            S[i][j] = S[i][j]==T[j]?'1':'0';
        }
    }

    vector<array<int,2>> next{{-1,-1}};
    vector<int> cnt{0};

    auto insert = [&](int i){
        int u = 0;
        for (auto& ch:S[i]){
            int c = ch-'0';
            if (next[u][c]==-1){
                next.push_back({-1,-1});
                cnt.push_back(0);
                next[u][c] = next.size()-1;
            }

            u = next[u][c];
            cnt[u]++;
        }
    };

    auto erase = [&](int i){
        int u = 0;
        for (auto& ch:S[i]){
            int c = ch-'0';
            u = next[u][c];
            cnt[u]--; 
        }
    };

    for (int i=1;i<=n;i++){
        insert(i);
    }

    int q;
    cin >> q;

    while (q--){
        int i,j;
        cin >> i >> j;
        j--;

        erase(i);
        S[i][j] = S[i][j]=='0'?'1':'0';
        insert(i);

        int stu = -1;
        int u = 0;
        int rem = m;

        for (int j=0;j<k && u!=-1;j++){
            array<int,2> C;
            for (int op=0;op<=1;op++){
                C[op] = next[u][op]==-1?0:cnt[next[u][op]];
            }

            if (C[1]<=rem){
                if (S[i][j]=='1'){
                    stu = 1;
                    break;
                }

                rem -= C[1];
                u = next[u][0];
            }
            else{
                if (S[i][j]=='0'){
                    stu = 0;
                    break; 
                }

                u = next[u][1];
            }
        }

        if (stu==1){
            cout << "Yes" << '\n';
        }
        else{
            cout << "No" << '\n';
        }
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
