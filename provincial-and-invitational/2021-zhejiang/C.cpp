#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lll = __int128;

#define LL long long
#define endl '\n'

struct point{
    ll x,y,z;
    point(ll x=0,ll y=0,ll z=0):x(x),y(y),z(z){}
    point operator+(const point& o)const{
        return {x+o.x,y+o.y,z+o.z};
    }
    point operator-(const point& o)const{
        return {x-o.x,y-o.y,z-o.z};
    }
    point operator^(const point& o)const{
        return {y*o.z-o.y*z,-x*o.z+o.x*z,x*o.y-o.x*y};
    }
    bool operator==(const point& o)const{
        return x==o.x && y==o.y && z==o.z;
    }
    ll operator*(const point& o)const{
        return x*o.x+y*o.y+z*o.z;
    }
    ll dis()const{
        return x*x+y*y+z*z; 
    }
};

void solve() {
    int n = 8;
    vector<point> p(n+1);
    for (int i=1;i<=n;i++){
        int x,y,z;
        cin >> x >> y >> z;
        p[i] = {x,y,z};
    }
    vector<int> ord(n+1);
    iota(ord.begin()+1,ord.end(),1);
    
    auto check = [&](int pos){
        if ((p[ord[pos+1]]-p[ord[pos]])*(p[ord[pos+2]]-p[ord[pos+1]])!=0) return 0ll;
        if ((p[ord[pos+1]]-p[ord[pos]]).dis()!=(p[ord[pos+2]]-p[ord[pos+1]]).dis()) return 0ll;
        point a1 = p[ord[pos]];
        point a2 = p[ord[pos+1]];
        point a3 = p[ord[pos+2]];
        point a4(a1.x+a3.x-a2.x,a1.y+a3.y-a2.y,a1.z+a3.z-a2.z);
        if (!(a4==p[ord[pos+3]])) return 0ll;
        return (a2-a1).dis();
    };
    
    do{
        ll d1 = check(1);
        ll d2 = check(5);
        if (d1!=0 && d2!=0 && d1==d2){
            vector<point> c(5);
            for (int i=1;i<=4;i++){
                c[i] = p[ord[i+4]]-p[ord[i]];
            }
            bool ok = true;
            if (c[1].dis()!=d1) ok = false;
            for (int i=2;i<=4;i++){
                if (!(c[i]==c[i-1])){
                    ok = false;
                    break;
                }
            }
            point A = (p[ord[2]]-p[ord[1]])^(p[ord[3]]-p[ord[2]]);
            ll x1 = A.x, y1 = A.y, z1 = A.z;
            ll x2 = c[1].x, y2 = c[1].y, z2 = c[1].z;
            if (y1*x2!=y2*x1 || x1*z2!=x2*z1 || y1*z2!=y2*z1) ok = false;
            if (ok){
                cout << "YES\n";
                return;
            }
        }
    }
    while (next_permutation(ord.begin()+1,ord.end()));
    cout << "NO\n";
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