#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

struct node{
    int cnt,left=-1,right=-1; ll val;
    node(int cnt=0,ll val=0):cnt(cnt),val(val){}
    node operator+(const node& o)const{
        return {cnt+o.cnt,val+o.val};
    }
    node operator-(const node& o)const{
        return {cnt-o.cnt,val-o.val};
    }
};

struct SegmentTree{
    int n;
    vector<node> seg;

    SegmentTree(int _n){
        n = _n;
    }

    int build(int l,int r){
        seg.push_back({});
        int rt = seg.size()-1;
        if (l==r) return rt;
        int mid = l+r >> 1;
        seg[rt].left = build(l,mid);
        seg[rt].right = build(mid+1,r);
        return rt;
    }

    int update(int rt,int l,int r,int pos,node val){
        seg.push_back(seg[rt]);
        int nrt = seg.size()-1;
        if (l==r){
            seg[nrt] = seg[nrt]+val;
            return nrt;
        }
        int mid = l+r >> 1;
        int L = seg[rt].left, R = seg[rt].right;
        if (pos<=mid){
            L = update(seg[rt].left,l,mid,pos,val);
        }
        else{
            R = update(seg[rt].right,mid+1,r,pos,val);
        }
        seg[nrt] = seg[L]+seg[R];
        seg[nrt].left = L;
        seg[nrt].right = R;
        return nrt;
    }

    ll query(int rtl,int rtr,int l,int r,int k){
        if (l==r){
            auto cur = seg[rtr]-seg[rtl];
            return cur.val/cur.cnt*k;
        }
        auto right = seg[seg[rtr].right]-seg[seg[rtl].right];
        int mid = l+r >> 1;
        if (right.cnt>=k){
            return query(seg[rtl].right,seg[rtr].right,mid+1,r,k);
        }
        else{
            return right.val+query(seg[rtl].left,seg[rtr].left,l,mid,k-right.cnt);
        }
    }
};

void solve() {
    int n;
    cin >> n;
    vector<int> a(n+1),uni(1);
    vector<ll> pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        uni.push_back(a[i]);
        pre[i] = pre[i-1]+(ll)i*i;
    }
    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    int m = uni.size()-1;   
    for (int i=1;i<=n;i++){
        a[i] = lower_bound(uni.begin()+1,uni.end(),a[i])-uni.begin();
    }
    SegmentTree sg(m);
    vector<int> root(n+1);
    root[0] = sg.build(1,m);
    for (int i=1;i<=n;i++){
        root[i] = sg.update(root[i-1],1,m,a[i],{1,uni[a[i]]});
    }
    int q;
    cin >> q;
    while (q--){
        int l,r,k;
        cin >> l >> r >> k;
        ll ans = pre[r-l+1]+sg.query(root[l-1],root[r],1,m,k);
        cout << ans << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -O2 -o out && ./out < in.txt