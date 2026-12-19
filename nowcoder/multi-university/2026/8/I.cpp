#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

const double eps = 1e-9;
int sgn(double x){
    if (abs(x)<=eps) return 0;
    else if (x>eps) return 1;
    else return -1;
}

void solve() {
    int n;
    ll m;
    cin >> n >> m;

    vector<ll> a(2*n+1);
    for (int i=1;i<=2*n;i++){
        cin >> a[i];
    }

    int c1=0,c2=0;
    {
        ll t = a[1]+m;
        if (a[2]>t) c1++;

        for (int i=2;i<=n;i++){
            ll p = a[2*i-1];
            ll q = a[2*i];

            ll tp = p;
            ll tq = q;
            ll take = min(max(p,q)-min(p,q),m);
            if (p<q) tp += take;
            else tq += take;

            if (sgn(tp+(m-take)/2.0-t)<=0 && sgn(tq+(m-take)/2.0-t)<=0){
                continue;
            }
            else if (min(p,q)<=t){
                c1++;
            }
            else{
                c1 += 2;
            }
        }
    }
    {
        ll t = a[1];
        if (a[2]+m>t) c2++;

        for (int i=2;i<=n;i++){
            ll p = a[2*i-1];
            ll q = a[2*i];

            ll tp = p;
            ll tq = q;
            ll take = min(max(p,q)-min(p,q),m);
            if (p<q) tp += take;
            else tq += take;
            
            if (sgn(tp+(m-take)/2.0-t)>0 && sgn(tq+(m-take)/2.0-t)>0){
                c2 += 2;
            }
            else if (max(p,q)+m>t){
                c2++;
            }
        }
    }

    cout << c1 << ' ' << c2 << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt