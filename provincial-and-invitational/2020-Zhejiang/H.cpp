#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

const double INF = 1e30;
const double eps = 1e-12;
int sgn(double x){
    if (abs(x)<=eps) return 0;
    else if (x>0) return 1;
    else return -1;
}

struct point{
    ll x,y;
    point(ll x=0,ll y=0):x(x),y(y){}
    point operator+(const point& o)const{
        return {x+o.x,y+o.y};
    }
    point operator-(const point& o)const{
        return {x-o.x,y-o.y};
    }
    ll operator^(const point& o)const{
        return x*o.y-y*o.x;
    }
    ll dis()const{
        return x*x+y*y;
    }
};

struct info{
    double pos;
    int id,op;
    info(double pos=0,int id=0,int op=0):pos(pos),id(id),op(op){}
};

void solve() {
    int n,m;
    cin >> n >> m;
    vector<point> p(n+1);
    for (int i=1;i<=n;i++){
        int x,y;
        cin >> x >> y;
        p[i] = {x,y};
    }   
    vector<pair<point,point>> q(m+1);
    for (int i=1;i<=m;i++){
        int x1,y1,x2,y2;
        cin >> x1 >> y1 >> x2 >> y2;
        q[i] = {{x1,y1},{x2,y2}};
    }

    auto cal = [&](point& a,point& b)->double{
        if (a.x==b.x) return a.x;
        double k = (b.y-a.y)*1.0/(b.x-a.x);
        double c = a.y-k*a.x;
        double res = -c*1.0/k;
        return res;
    };

    vector<vector<pair<double,double>>> vec(n+1);
    for (int i=1;i<=n;i++){
        auto& a = p[i];
        bool cover = false;
        for (int j=1;j<=m;j++){
            auto& [b,c] = q[j];
            if (((b-a)^(c-a))<0) swap(b,c);
            {
                auto p1 = a-b, p2 = c-b;
                if (p1.x*p2.y==p2.x*p1.y && ((p1.x>=0)==(p2.x>=0)) && p1.dis()<=p2.dis()){
                    cover = true;
                    break;
                }
            }   
            if (b.y>a.y && c.y>a.y) continue;
            if (b.y>=a.y && c.y<a.y){
                double T = cal(a,c);
                vec[i].push_back({-INF,T});
            }
            else if (b.y<a.y && c.y>=a.y){
                double T = cal(a,b);
                vec[i].push_back({T,INF});
            }
            else if (b.y<a.y && c.y<a.y){
                double T1 = cal(a,b);
                double T2 = cal(a,c);
                vec[i].push_back({T1,T2});
            }
        }
        if (cover){
            vec[i].clear();
            vec[i].push_back({-INF,INF});
        }
    }

    double res = 0;
    vector<info> ev;
    for (int i=1;i<=n;i++){
        for (auto& [l,r]:vec[i]){
            ev.push_back({l,i,0});
            ev.push_back({r,i,1});
        }
    }
    sort(ev.begin(),ev.end(),[&](auto& p1,auto& p2){
        return p1.pos<p2.pos;
    });
    map<int,int> mp;
    for (int i=0;i<ev.size();i++){
        if (ev[i].op==0){
            mp[ev[i].id]++;
        }
        else{
            auto it = mp.find(ev[i].id);
            it->second--;
            if (it->second==0) mp.erase(it);
        }
        if (mp.size()==n){
            if (sgn(ev[i].pos+INF)==0 || sgn(ev[i+1].pos-INF)==0){
                cout << -1 << '\n';
                return;
            } 
            res += ev[i+1].pos-ev[i].pos;
        }
    }
    if (sgn(res-1e9)>0) cout << -1 << '\n';
    else cout << fixed << setprecision(12) << res << '\n';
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