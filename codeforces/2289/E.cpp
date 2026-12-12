//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,d;
    cin >> n >> d;

    int N = 2*n-1;
    vector<int> left(N+1),right(N+1);

    for (int i=n+1;i<=N;i++){
        int u,v;
        cin >> u >> v;
        left[i] = u;
        right[i] = v;
    }

    vector<int> res(N+1),depth(N+1);
    vector<priority_queue<int>> pq(N+1);

    function<void(int)> dfs = [&](int u){
        if (left[u]){
            depth[left[u]] = depth[right[u]] = depth[u]+1;
            dfs(left[u]);
            dfs(right[u]);

            assert(!pq[left[u]].empty());
            assert(!pq[right[u]].empty());
            int liml = pq[right[u]].top()+d-1;
            int limr = pq[left[u]].top()+d-1;

            while (!pq[left[u]].empty() && pq[left[u]].top()>liml){
                int x = pq[left[u]].top();
                res[x] = depth[x]-depth[u];
                pq[left[u]].pop();
            }

            while (!pq[right[u]].empty() && pq[right[u]].top()>limr){
                int x = pq[right[u]].top();
                res[x] = depth[x]-depth[u];
                pq[right[u]].pop();
            }

            int v1 = left[u];
            int v2 = right[u];

            if (pq[v1].size()<pq[v2].size()){
                swap(v1,v2);
            } 

            while (!pq[v2].empty()){
                int x = pq[v2].top();
                pq[v2].pop();
                pq[v1].push(x);
            }

            swap(pq[v1],pq[u]);
        }
        else{
            pq[u].push(u);
        }
    };
    dfs(N);

    while (!pq[N].empty()){
        int x = pq[N].top();
        pq[N].pop();
        res[x] = depth[x];
    }

    for (int i=1;i<=n;i++){
        cout << res[i] << " \n"[i==n];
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