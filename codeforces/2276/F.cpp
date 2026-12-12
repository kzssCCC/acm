//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }

    vector<int> L;
    {
        vector<bool> vis(n+1,false);
        for (int i=1;i<=n;i++){
            if (vis[i]) continue;
            int cnt = 0;
            int j = i;
            while (!vis[j]){
                cnt++;
                vis[j] = true;
                j = p[j];
            }

            L.push_back(cnt);
        }
    }

    sort(L.begin(),L.end());
    if (L.back()>k+1){
        cout << "Bob" << '\n';
        return;
    }

    int T = count(L.begin(),L.end(),k+1);

    if (k==1){
        if (T==0 || (L.size()-T)&1){
            cout << "Alice" << '\n';
        }
        else{
            cout << "Bob" << '\n';
        }
        return;
    }

    if (T>=2){
        cout << "Bob" << '\n';
        return;
    }

    if (T==1){
        int cost = 0;
        for (auto& len:L){
            if (len>=2 && len<=k){
                cost += len;
            }
        }

        int s = count(L.begin(),L.end(),1);
        int r = s%(k+1);

        if (cost+r>=1 && cost+r<=k){
            cout << "Alice" << '\n';
        }
        else{
            cout << "Bob" << '\n';
        }
    }
    else{
        int cost = 0;
        int D = 0;
        for (auto& len:L){
            if (len>=3){
                cost += len;
            }
            D += len-1;
        }

        if (cost<=k){
            cout << "Alice" << '\n';
            return;
        }

        vector<int> dp(k+1,-INF);
        dp[0] = 0;
        for (auto& len:L){
            for (int j=k;j>=len;j--){
                if (dp[j-len]!=-INF){
                    dp[j] = max(dp[j],dp[j-len]+len-1);
                }
            }
        }

        bool ok = false;
        for (int i=0;i<=k;i++){
            if (dp[i]>=D-k){
                ok = true;
                break;
            }
        }

        if (ok){
            cout << "Alice" << '\n';
        }
        else{
            cout << "Bob" << '\n';
        }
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
    