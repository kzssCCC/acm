//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Q{
    int x,id,ans=-1;
    Q(int x=-1,int id=-1):x(x),id(id){}
};

struct node{
    array<int,2> next;
    int cnt;

    node(){
        next = {-1,-1};
        cnt = 0;
    }
};

struct info{
    int val,rk,id;
    info(int val=0,int rk=0,int id=0):val(val),rk(rk),id(id){}
    bool operator<(const info& o) const{return val>o.val;} 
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

    auto cal = [&](vector<int>& vec){
        vector<int> b(n<<1|1);
        vector<node> trie{{}};

        for (int i=1;i<=n;i++){
            int u = 0;
            for (int j=29;j>=0;j--){
                int c = vec[i]>>j&1; 
                if (trie[u].next[c]==-1){
                    trie.emplace_back();
                    trie[u].next[c] = trie.size()-1;
                }

                u = trie[u].next[c];
                trie[u].cnt++;
            }
        }

        auto query = [&](int i,int k){
            int res = 0;
            int u = 0;
            k++;
            for (int j=29;j>=0;j--){
                int c = vec[i]>>j&1;
                int cnt = trie[u].next[c]==-1?0:trie[trie[u].next[c]].cnt;
                if (k<=cnt){
                    u = trie[u].next[c];
                } 
                else{
                    k -= cnt;
                    res |= 1<<j;
                    u = trie[u].next[c^1];
                }
            }

            return res;
        };

        priority_queue<info> pq;
        for (int i=1;i<=n;i++){
            pq.emplace(query(i,1),1,i);
        }

        for (int i=1;i<=n<<1;i++){
            auto T = pq.top();
            pq.pop();

            b[i] = T.val;
            if (T.rk<n-1){
                pq.emplace(query(T.id,T.rk+1),T.rk+1,T.id);
            } 
        }

        vector<int> res(n+1);
        for (int i=1;i<=n;i++){
            res[i] = b[i<<1];
        }

        return res;
    };

    for (int t=1;t<=q;t++){
        int x = que[t].x;

        while (!ok && cnt<x){
            auto b = cal(a);

            if (b==a){
                ok = true;
                break;
            }

            a = b;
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
    