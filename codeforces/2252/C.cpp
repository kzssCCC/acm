//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

vector<int> uni;

class segmentTree{
public:
    class node{
    public:
        int cnt = 0;
        ll sum = 0;
    };
    
    int n;
    vector<node> seg;

    segmentTree(int _n){
        n = _n;
        seg = vector<node>(4*n+1);
    }

    node merge(node p1,node p2){
        node temp;
        temp.cnt = p1.cnt+p2.cnt;
        temp.sum = p1.sum+p2.sum;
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

    }

    void update(int pos,ll val){
        if (pos<1 || pos>n) return;
        update(1,1,n,pos,val);
    }

    void update(int rt,int l,int r,int pos,ll val){
        if (l==r){
            seg[rt].cnt++;
            seg[rt].sum += val;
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
            //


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

    int find(int rt,int l,int r,int cnt,ll val){
        if (l==r){
            return cnt+(val+uni[l]-1)/uni[l];
        }

        int mid = l+r >> 1;
        if (seg[rt<<1|1].sum>=val){
            return find(rt<<1|1,mid+1,r,cnt,val);
        } 
        else{
            return find(rt<<1,l,mid,cnt+seg[rt<<1|1].cnt,val-seg[rt<<1|1].sum);
        }
    }

    int find(ll val){
        if (seg[1].sum<val) return INF;
        return find(1,1,n,0,val);
    }
};

void solve(){
    int n,m;
    cin >> n >> m;

    vector<int> V(n+1);
    for (int i=1;i<=n;i++){
        cin >> V[i];
    }  

    uni.clear();
    uni.push_back(0);
    vector<vector<int>> a(n+1,vector<int>(m+1));
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            cin >> a[i][j];
            uni.push_back(a[i][j]);
        }
    }

    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            a[i][j] = lower_bound(uni.begin()+1,uni.end(),a[i][j])-uni.begin();
        }
    }

    int N = uni.size()-1;
    segmentTree sg(N);
    int minn = m;

    for (int i=n;i>=1;i--){
        for (int j=1;j<=m;j++){
            sg.update(a[i][j],uni[a[i][j]]);
        }

        minn = min(minn,sg.find(V[i]));
    }
    cout << minn << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    