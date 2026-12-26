//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

struct node{
    int minn;
    node(int minn=INF):minn(minn){}
    node operator+(const node& o)const {return {min(minn,o.minn)};}
};

struct tag{
    int val;
    tag(int val=0):val(val){}
};

struct lazySegmentTree{ 
    int n;
    vector<node> seg;
    vector<tag> lazy;

    lazySegmentTree(int _n){
        n = _n;
        seg.assign(4*n+1,{});
        lazy.assign(4*n+1,{});
    }

    void build(int rt,int l,int r,vector<node>& a){
        if (l==r){
            seg[rt] = a[l];
            return;
        }   

        int mid = l+r >> 1;
        build(rt<<1,l,mid,a);
        build(rt<<1|1,mid+1,r,a);

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];           
    }

    void build(vector<node>& a){
        build(1,1,n,a);
    } 

    void apply(int rt,int l,int r,tag val){
        seg[rt].minn += val.val;
        lazy[rt].val += val.val;
    }

    void push_down(int rt,int l,int r){
        if (l==r) return;

        int mid = l+r >> 1;
        apply(rt<<1,l,mid,lazy[rt]);
        apply(rt<<1|1,mid+1,r,lazy[rt]);
        lazy[rt] = {};
    }

    void update(int rt,int l,int r,int pos,node val){
        if (l==r){
            seg[rt] = seg[rt]+val;
            return;
        }       

        int mid = l+r >> 1;
        push_down(rt,l,r);

        if (pos<=mid){
            update(rt<<1,l,mid,pos,val);
        }
        else{
            update(rt<<1|1,mid+1,r,pos,val);
        }

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void update(int pos,node val){
        if (pos<1 || pos>n) return;
        update(1,1,n,pos,val);
    }

    void update_range(int rt,int l,int r,int x,int y,tag val){
        if (r<x || l>y) return;
        if (x<=l && y>=r){
            apply(rt,l,r,val);
            return;
        }

        int mid = l+r >> 1;
        push_down(rt,l,r);
        
        update_range(rt<<1,l,mid,x,y,val);
        update_range(rt<<1|1,mid+1,r,x,y,val);
        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void update_range(int l,int r,tag val){
        if (l<1 || l>n || r<1 || r>n || l>r) return;
        update_range(1,1,n,l,r,val);
    }

    void assign(int rt,int l,int r,int pos,node val){
        if (l==r){
            seg[rt] = val;
            return;
        }       

        int mid = l+r >> 1;
        push_down(rt,l,r);

        if (pos<=mid){
            assign(rt<<1,l,mid,pos,val);
        }
        else{
            assign(rt<<1|1,mid+1,r,pos,val);
        }

        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void assign(int pos,node val){
        if (pos<1 || pos>n) return;
        assign(1,1,n,pos,val);
    }

    node query(int rt,int l,int r,int pos){
        if (l==r){
            return seg[rt];
        }       

        int mid = l+r >> 1;
        push_down(rt,l,r);

        if (pos<=mid){
            return query(rt<<1,l,mid,pos);
        }
        else{
            return query(rt<<1|1,mid+1,r,pos);
        }
    }

    node query(int pos){
        if (pos<1 || pos>n) return {};
        return query(1,1,n,pos);
    }

    node query_range(int rt,int l,int r,int x,int y){
        if (r<x || l>y){
            return {};
        }

        if (x<=l && y>=r){
            return seg[rt];
        }

        int mid = l+r >> 1;
        push_down(rt,l,r);
        return query_range(rt<<1,l,mid,x,y)+query_range(rt<<1|1,mid+1,r,x,y);
    }

    node query_range(int l,int r){
        if (l<1 || l>n || r<1 || r>n || l>r) return {};
        return query_range(1,1,n,l,r);
    }   
};

void solve(){
    int n;
    string s;
    cin >> n >> s;
    s = ' '+s;

    lazySegmentTree sg(n);

    {
        vector<node> temp(n+1);
        int pre = 0;
        for (int i=1;i<=n;i++){
            pre += s[i]=='A'?1:-1;
            temp[i] = {pre};
        }
        sg.build(temp);
    }

    int q;
    cin >> q;

    while (q--){
        int op;
        cin >> op;

        if (op==1){
            int i;
            char c;
            cin >> i >> c;

            if (c!=s[i]){
                if (c=='B'){
                    sg.update_range(i,n,{-2});
                }
                else{
                    sg.update_range(i,n,{2});
                }
            }
            s[i] = c;
        }
        else{
            int l,r;
            cin >> l >> r;

            if (sg.query_range(l,r).minn-(l==1?0:sg.query(l-1).minn)>=0){
                cout << "Yes" << '\n';
            }
            else{
                cout << "No" << '\n';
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
    