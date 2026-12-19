#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

using u32 = uint32_t;

void solve() {
    string s;
    cin >> s;
    int n = s.size();

    vector<int> Z(n);
    {
        Z[0] = n;
        int r=0,c=0;
        for (int i=1;i<n;i++){
            int len = r>i?min(r-i,Z[i-c]):0;
            while (i+len<n && s[i+len]==s[len]){
                len++;
            }

            if (i+len>r){
                r = i+len;
                c = i;
            }

            Z[i] = len;
        }
    }

    vector<vector<int>> adj(26);
    for (int i=1;i<n;i++){
        int lcp = Z[i];
        if (i+lcp>=n){
            cout << 0 << '\n';
            return;
        }
        adj[s[lcp]-'a'].push_back(s[i+lcp]-'a');
    }

    vector<int> pre(26);
    for (int u=0;u<26;u++){
        for (auto& v:adj[u]){
            pre[v] |= 1<<u;
        }
    }

    vector<u32> dp(1<<26);
    dp[0] = 1;

    for (int s=0;s<1<<26;s++){
        for (int u=0;u<26;u++){
            if ((pre[u]&s)==pre[u] && s>>u&1^1){
                dp[s|(1<<u)] += dp[s];
            }
        }
    }

    cout << dp.back() << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt