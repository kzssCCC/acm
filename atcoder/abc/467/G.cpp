//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct tree{
    struct node{
        int cnt=0,left=-1,right=-1;
        ll val = 0;
    };

    int n,m;
    vector<node> seg;
    vector<int> root,a,uni;

    tree(int _n,int _m,vector<int>& _a,vector<int>& _uni){
        n = _n;
        m = _m;
        a = _a;
        uni = _uni;
        root.resize(n+1);
        for (int i=1;i<=n;i++){
            seg.emplace_back();
            root[i] = seg.size()-1;
        }

        build();
    }

    void update(int rt,int l,int r,int pos,int cnt,int val){
        if (l==r){
            seg[rt].cnt += cnt;
            seg[rt].val += val;
            return;
        }

        int mid = l+r >> 1;
        if (pos<=mid){
            if (seg[rt].left==-1){
                seg.emplace_back();
                seg[rt].left = seg.size()-1;
            }
            update(seg[rt].left,l,mid,pos,cnt,val);
        }
        else{
            if (seg[rt].right==-1){
                seg.emplace_back();
                seg[rt].right = seg.size()-1;
            }
            update(seg[rt].right,mid+1,r,pos,cnt,val);
        }
        
        seg[rt].cnt = (seg[rt].left==-1?0:seg[seg[rt].left].cnt)+(seg[rt].right==-1?0:seg[seg[rt].right].cnt);
        seg[rt].val = (seg[rt].left==-1?0:seg[seg[rt].left].val)+(seg[rt].right==-1?0:seg[seg[rt].right].val);
    }

    void update(int rt,int pos,int cnt,int val){
        if (pos<1 || pos>m) return;
        update(rt,1,m,pos,cnt,val);
    }

    void build(){
        for (int i=1;i<=n;i++){
            for (int j=i;j<=n;j+=j&-j){
                update(root[j],a[i],1,uni[a[i]]);
            }
        }
    }

    void change(int c,int x){
        for (int i=c;i<=n;i+=i&-i){
            update(root[i],a[c],-1,-uni[a[c]]);
            update(root[i],x,1,uni[x]);
        }
        a[c] = x;
    }

    void push(vector<int>& vec,int op){
        for (auto& rt:vec){
            if (rt!=-1){
                rt = op==0?seg[rt].left:seg[rt].right;
            }
        }
    }

    int query(vector<int>& rtl,vector<int>& rtr,int l,int r,int cnt,ll k){
        if (l==r){
            ll val = 0;
            for (auto& rt:rtr){
                if (rt!=-1) val += seg[rt].val;
            }
            for (auto& rt:rtl){
                if (rt!=-1) val -= seg[rt].val;
            }

            if (val<k) return -1;
            else return cnt+(k+uni[l]-1)/uni[l];
        }

        int mid = l+r >> 1;
        ll curval = 0;
        int curcnt = 0;
        for (auto& rt:rtr){
            if (rt!=-1 && seg[rt].right!=-1){
                curval += seg[seg[rt].right].val;
                curcnt += seg[seg[rt].right].cnt;
            }
        }
        for (auto& rt:rtl){
            if (rt!=-1 && seg[rt].right!=-1){
                curval -= seg[seg[rt].right].val;
                curcnt -= seg[seg[rt].right].cnt;
            }
        }

        if (curval>=k){
            push(rtl,1);
            push(rtr,1);
            return query(rtl,rtr,mid+1,r,cnt,k);
        }
        else{
            push(rtl,0);  
            push(rtr,0);
            return query(rtl,rtr,l,mid,cnt+curcnt,k-curval);  
        }
    }

    int query(int l,int r,ll k){
        if (l<1 || l>n || r<1 || r>n || l>r) return -1;
        vector<int> rtl,rtr;
        for (int i=r;i>=1;i-=i&-i){
            rtr.push_back(root[i]);
        }
        for (int i=l-1;i>=1;i-=i&-i){
            rtl.push_back(root[i]);
        }
        return query(rtl,rtr,1,m,0,k);
    }
};

void solve(){
    int n,q;
    cin >> n >> q;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    auto uni = a;
    vector<array<ll,5>> que(q+1);
    for (int t=1;t<=q;t++){
        int c,x,l,r;
        ll k;
        cin >> c >> x >> l >> r >> k;
        uni.push_back(x);
        que[t] = {c,x,l,r,k};
    }

    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    int m = uni.size()-1;

    for (int i=1;i<=n;i++){
        a[i] = lower_bound(uni.begin()+1,uni.end(),a[i])-uni.begin();
    }
    for (int t=1;t<=q;t++){
        auto& [c,x,l,r,k] = que[t];
        x = lower_bound(uni.begin()+1,uni.end(),x)-uni.begin();
    }

    tree sg(n,m,a,uni);
    for (int t=1;t<=q;t++){
        auto& [c,x,l,r,k] = que[t];
        sg.change(c,x);

        cout << sg.query(l,r,k) << '\n';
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
