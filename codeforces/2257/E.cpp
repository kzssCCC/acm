//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct info{
    ll need,get;
    int id;

    info(ll need=0,ll get=0,int id=-1):need(need),get(get),id(id){}
    bool operator<(const info& o)const{return need>o.need;}
};

struct block{
    ll need,get;
    int len;
    vector<pair<ll,ll>> vec;

    block(ll need=0,ll get=0,int len=0):need(need),get(get),len(len){}
};

void solve(){
    int n;
    ll X;
    cin >> n >> X;

    vector<int> M(n+1);
    vector<vector<int>> a(n+1),b(n+1);
    vector<deque<block>> dq(n+1);
    priority_queue<info> pq;

    for (int i=1;i<=n;i++){
        cin >> M[i];
        a[i].resize(M[i]+1);
        b[i].resize(M[i]+1);

        for (int j=1;j<=M[i];j++){
            cin >> a[i][j];
        }
        for (int j=1;j<=M[i];j++){
            cin >> b[i][j];
        }

        int l = 1;
        while (l<=M[i]){
            int r = l;
            block cur;

            while (r<=M[i]){
                cur.need = max(cur.need,a[i][r]-cur.get);
                cur.get += b[i][r]-a[i][r];
                cur.vec.emplace_back(a[i][r],b[i][r]);
                cur.len++;

                r++; 
                if (cur.get>=0) break;
            }

            l = r;
            dq[i].push_back(cur);
        }

        if (dq[i].front().get>=0){
            auto& T = dq[i].front();
            pq.emplace(T.need,T.get,i);
        }
    }

    vector<int> len(n+1);

    while (!pq.empty()){
        ll need = pq.top().need;
        ll get = pq.top().get;
        int id = pq.top().id;
        pq.pop();

        if (X<need) break;
        X += get;
        len[id] += dq[id].front().len;
        dq[id].pop_front();

        if (!dq[id].empty()){
            auto& T = dq[id].front();
            if (T.get>=0) pq.emplace(T.need,T.get,id);
        }
    }

    for (int i=1;i<=n;i++){
        ll cur = X;
        for (auto& T:dq[i]){
            bool ok = true;
            for (auto& [A,B]:T.vec){
                if (cur>=A){
                    cur += B-A;
                    len[i]++;
                }
                else{
                    ok = false;
                    break;
                }
            }

            if (!ok) break;
        }
    }

    int pos = max_element(len.begin()+1,len.end())-len.begin();
    cout << len[pos] << ' ' << pos << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}