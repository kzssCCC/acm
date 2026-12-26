//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class segmentTree{
public:
    class node{
    public:
        int mx = 0;
        int lazy = 0;
    };
    
    int n;
    vector<node> seg;

    segmentTree(int _n){
        n = _n;
        seg = vector<node>(4*n+1);
    }

    node merge(node p1,node p2){
        node temp;
        temp.mx = max(p1.mx,p2.mx);
        return temp;
    }

    void build(vector<ll>& a){
        build(1,1,n,a);
    }   

    void build(int rt,int l,int r,vector<ll>& a){
        if (l==r){
            //

            return;
        }   

        int mid = l+r >> 1;
        build(rt<<1,l,mid,a);
        build(rt<<1|1,mid+1,r,a);

        seg[rt] = merge(seg[rt<<1],seg[rt<<1|1]);           
    }

    void push_down(int rt,int l,int r){
        if (seg[rt].lazy==0) return;
        seg[rt<<1].mx += seg[rt].lazy;
        seg[rt<<1].lazy += seg[rt].lazy;
        seg[rt<<1|1].mx += seg[rt].lazy;
        seg[rt<<1|1].lazy += seg[rt].lazy;
        seg[rt].lazy = 0;
    }

    void update(int pos,ll val){
        if (pos<1 || pos>n) return;
        update(1,1,n,pos,val);
    }

    void update(int rt,int l,int r,int pos,ll val){
        if (l==r){
            seg[rt].mx = max(seg[rt].mx,(int)val);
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

        seg[rt] = merge(seg[rt<<1],seg[rt<<1|1]);
    }

    void update_range(int x,int y,ll val){
        if (x>y || x<1 || x>n || y<1 || y>n) return;
        update_range(1,1,n,x,y,val);
    }

    void update_range(int rt,int l,int r,int x,int y,ll val){
        if (r<x || l>y){
            return;
        }

        if (x<=l && y>=r){
            seg[rt].mx += val;
            seg[rt].lazy += val;

            return;
        }

        int mid = l+r >> 1;
        push_down(rt,l,r);

        update_range(rt<<1,l,mid,x,y,val);
        update_range(rt<<1|1,mid+1,r,x,y,val);

        seg[rt] = merge(seg[rt<<1],seg[rt<<1|1]);
    }


    node query(int pos){
        if (pos<1 || pos>n) return {};
        return query(1,1,n,pos);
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


    node query_range(int l,int r){
        if (l<1 || l>n || r<1 || r>n || l>r) return {};
        return query_range(1,1,n,l,r);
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

        return merge(query_range(rt<<1,l,mid,x,y),query_range(rt<<1|1,mid+1,r,x,y));
    }

    bool is_valid(int rt,int l,int r,int x,int y,ll val){
        if (r<x || l>y) return false;

        //

        return false;
    }

    int first_valid(int l,int r,ll val){
        if (l>r || l<1 || l>n || r<1 || r>n) return -1;
        return first_valid(1,1,n,l,r,val);
    }

    int first_valid(int rt,int l,int r,int x,int y,ll val){
        if (!is_valid(rt,l,r,x,y,val)) return -1;

        if (l==r){
            return l;
        }

        int mid = l+r >> 1;
        push_down(rt,l,r);

        int res = first_valid(rt<<1,l,mid,x,y,val);
        if (res!=-1){
            return res;
        }

        return first_valid(rt<<1|1,mid+1,r,x,y,val);
    }

    int last_valid(int l,int r,ll val){
        if (l>r || l<1 || l>n || r<1 || r>n) return -1;
        return last_valid(1,1,n,l,r,val);       
    }

    int last_valid(int rt,int l,int r,int x,int y,ll val){
        if (!is_valid(rt,l,r,x,y,val)) return -1;

        if (l==r){
            return l;
        }

        int mid = l+r >> 1;
        push_down(rt,l,r);

        int res = last_valid(rt<<1|1,mid+1,r,x,y,val);
        if (res!=-1){
            return res;
        }

        return last_valid(rt<<1,l,mid,x,y,val);
    }   
};

void solve(){
    int n;
    cin >> n;

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }

    segmentTree sg(n+1);
    int mx = 0;
    for (int i=1;i<=n;i++){
        if (p[i]>mx){
            sg.update(mx+1,sg.query_range(1,mx).mx+1);
            sg.update_range(1,mx,1);
        }
        else{
            sg.update(p[i]+1,sg.query_range(1,p[i]).mx+1);
        }
        mx = max(mx,p[i]);
    }

    cout << sg.query_range(1,n+1).mx << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    