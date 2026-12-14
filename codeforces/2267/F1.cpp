//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Q{
    int x,id,ans=-1;
    Q(int x=-1,int id=-1):x(x),id(id){}
};

const int INF = 1e9;

void solve(){
    int n,q;
    cin >> n >> q;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    sort(a.begin()+1,a.end());

    vector<Q> que(q+1);
    for (int i=1;i<=q;i++){
        int x;
        cin >> x;
        que[i] = {x,i};
    }

    sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
        return p1.x<p2.x;
    });

    int cnt = 0;
    bool ok = false;

    for (int t=1;t<=q;t++){
        int x = que[t].x;

        while (!ok && cnt<x){
            priority_queue<int> pq;
            int sz = 0;

            for (int i=1;i<=n;i++){
                for (int j=i+1;j<=n;j++){
                    if (sz<n){
                        pq.push(a[i]^a[j]);
                        sz++;
                    }
                    else{
                        int x = pq.top();
                        pq.pop();
                        pq.push(min(x,a[i]^a[j]));
                    }
                } 
            }

            auto b = a;
            for (int i=n;i>=1;i--){
                a[i] = pq.top();
                pq.pop();
            }

            if (b==a){
                ok = true;
                break;
            }

            cnt++;
        }

        que[t].ans = a[n]-a[1];
    }

    sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
        return p1.id<p2.id;
    });

    for (int t=1;t<=q;t++){
        cout << que[t].ans << '\n';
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
    