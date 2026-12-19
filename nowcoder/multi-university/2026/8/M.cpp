#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long
const int INF = 1e9;

void solve() {
    int n,m;
    cin >> n >> m;

    vector<string> s(n+1);
    vector<vector<int>> next{vector<int>(26,-1)};
    vector<int> cnt{0};
    vector<int> fa{-1};
    vector<vector<int>> vec{{}};
    vector<int> p{0};

    for (int i=1;i<=n;i++){
        cin >> s[i];
        int u = 0;
        for (auto& ch:s[i]){
            int c = ch-'a';
            if (next[u][c]==-1){
                next.push_back(vector<int>(26,-1));
                cnt.push_back(0);
                next[u][c] = next.size()-1;
                fa.push_back(-1);
                vec.push_back({});
                p.push_back(0);
            }

            fa[next[u][c]] = u;
            u = next[u][c];
            vec[u].push_back(i);
            cnt[u]++;
        }
    }

    int tot = next.size();
    vector<bool> rem(tot,false);
    priority_queue<array<int,3>> pq;
    int res = 0;
    int use = 0;

    for (int i=1;i<=n;i++){
        {
            int u = 0;
            for (auto& ch:s[i]){
                int c = ch-'a';
                u = next[u][c];
                cnt[u]--;
                if (!rem[u]){
                    res++;
                    rem[u] = true;
                    use++;
                }
            }
            
            while (p[u]<vec[u].size() && vec[u][p[u]]<=i) p[u]++;
            pq.push({p[u]<vec[u].size()?vec[u][p[u]]:INF,-cnt[u],u});
        }

        while (!pq.empty() && use>m){
            auto [nxt,d,u] = pq.top();
            pq.pop();
            if (!rem[u] || -d!=cnt[u]) continue;

            bool ok = true;
            for (int c=0;c<26;c++){
                if (next[u][c]!=-1 && rem[next[u][c]]){
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;

            rem[u] = false;
            use--;
            if (fa[u]!=0){
                int v = fa[u];
                while (p[v]<vec[v].size() && vec[v][p[v]]<=i) p[v]++;
                pq.push({p[v]<vec[v].size()?vec[v][p[v]]:INF,-cnt[v],v});
            }
        }
    }

    cout << res << '\n';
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