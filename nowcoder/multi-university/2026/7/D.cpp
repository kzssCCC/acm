//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

struct segmentTree{
    int n;
    vector<int> seg;

    segmentTree(int _n){
        n = _n;
        seg.assign(4*n+1,-INF);
    }  

    void update(int rt,int l,int r,int pos,int val){
        if (l==r){
            seg[rt] = max(seg[rt],val);
            return;
        }

        int mid = l+r >> 1;
        if (pos<=mid){
            update(rt<<1,l,mid,pos,val);
        }
        else{
            update(rt<<1|1,mid+1,r,pos,val);
        }

        seg[rt] = max(seg[rt<<1],seg[rt<<1|1]);
    }

    void update(int pos,int val){
        update(1,1,n,pos,val);
    }

    int last_valid(int rt,int l,int r,int x,int y,int lim){
        if (r<x || l>y || seg[rt]<=lim) return -1;
        if (l==r) return l;

        int mid = l+r >> 1;
        int res = last_valid(rt<<1|1,mid+1,r,x,y,lim);
        if (res!=-1) return res;

        return last_valid(rt<<1,l,mid,x,y,lim);
    }

    int last_valid(int l,int r,int lim){
        return last_valid(1,1,n,l,r,lim);  
    }
};

void solve(){
    int n,x;
    cin >> n >> x;

    vector<int> P(n+1),Q(n+1),refp(n+1),refq(n+1);
    for (int i=1;i<=n;i++){
        int p;
        cin >> p;
        P[p] = i;
        refp[i] = p;
    }

    for (int i=1;i<=n;i++){
        int q;
        cin >> q;
        Q[q] = i;
        refq[i] = q;
    }

    int L = P[x];
    int D = Q[x];

    vector<int> res;
    segmentTree sg1(n),sg2(n);

    for (int i=1;i<=n;i++){
        if (i==x) continue;
        sg1.update(P[i],Q[i]);
        sg2.update(Q[i],P[i]);
    }

    while (1){
        {
            int q = sg1.last_valid(1,L-1,D);
            if (q!=-1){
                int i = refp[q];
                res.push_back(i);
                L = q;
                continue;
            }
        }
        {
            int q = sg2.last_valid(1,D-1,L);
            if (q!=-1){
                int i = refq[q];
                res.push_back(i);
                D = q;
                continue;
            }
        }
        break;
    }
    
    if (res.size()!=n-1){
        cout << "NO" << '\n';
    }
    else{
        cout << "YES" << '\n';
        reverse(res.begin(),res.end());
        for (auto& v:res){
            cout << v << ' ';
        }
        cout << '\n';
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
    