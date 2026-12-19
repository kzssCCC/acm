//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;

const ll INF = 9e18;

struct point{
    ll x,y;
    point(ll x=0,ll y=0):x(x),y(y){};

    point operator+(const point& o)const {return {x+o.x,y+o.y};}
    point operator-(const point& o)const {return {x-o.x,y-o.y};}
    i128 operator^(const point& o)const {return (i128)x*o.y-(i128)y*o.x;}
};

struct frac{
    int id;
    ll up,down;
    frac(ll up=-INF,ll down=1,int id=0):up(up),down(down),id(id){}

    bool operator<(const frac& o)const {return (i128)up*o.down<(i128)down*o.up;}
    frac operator+(const frac& o)const {return *this<o?o:*this;}
};

struct segmentTree{
    int n;
    vector<frac> seg;

    segmentTree(int _n){
        n = _n;
        seg.assign(4*n+1,{});
    }  

    void build(int rt,int l,int r,vector<frac>& a){
        if (l==r){
            seg[rt] = a[l];
            return;
        }

        int mid = l+r >> 1;
        build(rt<<1,l,mid,a);
        build(rt<<1|1,mid+1,r,a);
        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void build(vector<frac>& a){
        build(1,1,n,a); 
    }

    void assign(int rt,int l,int r,int pos,frac val){
        if (l==r){
            seg[rt] = val;
            return;
        }

        int mid = l+r >> 1;
        if (pos<=mid){
            assign(rt<<1,l,mid,pos,val);
        }
        else{
            assign(rt<<1|1,mid+1,r,pos,val);
        }
        seg[rt] = seg[rt<<1]+seg[rt<<1|1];
    }

    void assign(int pos,frac val){
        assign(1,1,n,pos,val);
    }

    frac query(int rt,int l,int r,int x,int y){
        if (r<x || l>y) return {};
        if (x<=l && y>=r) return seg[rt];

        int mid = l+r >> 1;
        return query(rt<<1,l,mid,x,y)+query(rt<<1|1,mid+1,r,x,y);
    }

    frac query(int l,int r){
        if (l<1 || l>n || r<1 || r>n || l>r) return {};
        return query(1,1,n,l,r);
    }
};

struct block{
    int L,R;
    int len = 0;
    vector<int> stk,ord;
    block(int L=0,int R=0):L(L),R(R){}

    bool operator<(const block& o)const {return L<o.L;}

    void build(vector<point>& P){
        len = 0;
        stk.clear();
        int m = R-L+1;
        ord.resize(m);

        for (int i=0;i<m;i++){
            ord[i] = i+L;
        }
        sort(ord.begin(),ord.end(),[&](int i,int j){
            if (P[i].x!=P[j].x) return P[i].x<P[j].x;
            return P[i].y<P[j].y;
        });

        for (int i=L;i<=R;i++){
            while (len>=2 && ((P[stk[len-1]]-P[stk[len-2]])^(P[ord[i-L]]-P[stk[len-1]]))<=0){
                stk.pop_back();
                len--;
            }
            stk.push_back(ord[i-L]);
            len++;
        }
    }

    frac query_whole(point X,vector<point>& P){
        int l=1,r=stk.size()-1;
        while (l<=r){
            int mid = l+r >> 1;
            if (((X-P[stk[mid-1]])^(X-P[stk[mid]]))>0){
                l = mid+1;
            }
            else{
                r = mid-1;
            }
        } 
        
        return {X.y-P[stk[r]].y,X.x-P[stk[r]].x};
    }

    frac query_piece(point X,int l,int r,vector<point>& P){
        if (l>r) return {};
        frac mx;
        for (int i=l;i<=r;i++){
            frac cur = {X.y-P[i].y,X.x-P[i].x};
            mx = mx+cur;
        }
        return mx;
    }
};

void solve(){
    int n,q;
    cin >> n >> q;

    vector<ll> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }
    for (int i=1;i<=n;i++){
        cin >> b[i];
    }

    vector<point> P(n+1);
    vector<frac> Q(n+1);
    for (int i=1;i<=n;i++){
        P[i] = {-b[i],-a[i]};
        Q[i] = {a[i]/__gcd(a[i],b[i]),b[i]/__gcd(a[i],b[i]),i};
    }

    segmentTree sg(n);
    sg.build(Q);

    int B = sqrt(n);
    vector<block> T;
    for (int i=1;i<=n;i+=B){
        T.emplace_back(i,min(n,i+B-1)); 
    }

    for (auto& v:T){
        v.build(P);
    }

    while (q--){
        int op;
        cin >> op;
        if (op==1 || op==2){
            int i;
            ll x;
            cin >> i >> x;
            
            op==1?a[i]=x:b[i]=x;
            P[i] = {-b[i],-a[i]};
            Q[i] = {a[i]/__gcd(a[i],b[i]),b[i]/__gcd(a[i],b[i]),i};
            sg.assign(i,Q[i]);

            auto it = lower_bound(T.begin(),T.end(),block(i,-1));
            if (it==T.end() || it->L!=i) it--;
            it->build(P);
        }
        else{
            int l,r;
            cin >> l >> r;

            auto best = sg.query(l,r);
            point X = {b[best.id],a[best.id]};
            
            auto it = lower_bound(T.begin(),T.end(),block(best.id,-1));
            if (it==T.end() || it->L!=best.id) it--;

            frac mx;
            mx = mx+it->query_piece(X,max(l,it->L),min(best.id-1,it->R),P);
            mx = mx+it->query_piece(X,max(best.id+1,it->L),min(r,it->R),P);

            auto itL = it;
            if (itL!=T.begin()){
                itL--;
                while (1){
                    if (itL->R<l) break;
                    if (l<=itL->L){
                        mx = mx+itL->query_whole(X,P);
                    }
                    else{
                        mx = mx+itL->query_piece(X,l,itL->R,P);
                    }

                    if (itL==T.begin()) break;
                    itL--;
                }
            }

            auto itR = next(it);
            while (itR!=T.end()){
                if (itR->L>r) break;
                if (itR->R<=r){
                    mx = mx+itR->query_whole(X,P);
                }
                else{
                    mx = mx+itR->query_piece(X,itR->L,r,P);
                }
                itR++;
            }

            ll g = __gcd(mx.up,mx.down);
            cout << mx.up/g << ' ' << mx.down/g << '\n';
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
    