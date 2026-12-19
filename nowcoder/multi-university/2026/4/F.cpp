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
        seg.assign(4*n+1,INF);   
    }

    void clear(){
        fill(seg.begin()+1,seg.end(),INF);
    }

    void update(int rt,int l,int r,int pos,int val){
        if (l==r){
            seg[rt] = min(seg[rt],val);
            return;
        }

        int mid = l+r >> 1;
        if (pos<=mid){
            update(rt<<1,l,mid,pos,val);
        }
        else{
            update(rt<<1|1,mid+1,r,pos,val);
        }
        seg[rt] = min(seg[rt<<1],seg[rt<<1|1]);
    }

    void update(int pos,int val){
        if (pos<1 || pos>n) return;
        update(1,1,n,pos,val);  
    }

    int query_range(int rt,int l,int r,int x,int y){
        if (r<x || l>y) return INF;
        if (x<=l && y>=r){
            return seg[rt];
        }

        int mid = l+r >> 1;
        return min(query_range(rt<<1,l,mid,x,y),query_range(rt<<1|1,mid+1,r,x,y));
    }

    int query_range(int l,int r){
        if (l<1 || l>n || r<1 || r>n || l>r) return INF;
        return query_range(1,1,n,l,r);
    }
};

void solve(){
    int n,q;
    cin >> n >> q;

    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }   

    auto uni = a;
    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    int m = uni.size()-1;

    vector<int> b(n+1);
    for (int i=1;i<=n;i++){
        b[i] = lower_bound(uni.begin()+1,uni.end(),a[i])-uni.begin();
    }

    segmentTree sg(m);
    vector<vector<int>> dp(61,vector<int>(n+1,INF));
    for (int i=1;i<=n;i++){
        dp[0][i] = i;
    }

    vector<int> L(n+1),R(n+1);
    for (int i=1;i<=n;i++){
        L[i] = lower_bound(uni.begin()+1,uni.end(),2*a[i])-uni.begin();
        R[i] = upper_bound(uni.begin()+1,uni.end(),3*a[i])-uni.begin()-1;
    }

    for (int k=1;k<=60;k++){
        for (int i=n;i>=1;i--){
            dp[k][i] = sg.query_range(L[i],R[i]);
            sg.update(b[i],dp[k-1][i]);
        }

        if (sg.query_range(1,m)==INF) break;
        else sg.clear();
    } 

    for (int k=0;k<=60;k++){
        for (int i=n-1;i>=1;i--){
            dp[k][i] = min(dp[k][i],dp[k][i+1]);
        }
    }

    while (q--){
        int l,r;
        cin >> l >> r;

        for (int k=60;k>=0;k--){
            if (dp[k][l]<=r){
                cout << k+1 << '\n';
                break;
            }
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
    