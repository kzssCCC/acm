//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double eps = 1e-9;
const ll INF = 9e18;

void solve(){
    ll n,m;
    cin >> n >> m;

    ll step = (ll)(sqrt(1+8*(n+m))-1+eps)/2;
    vector<pair<ll,ll>> wait;

    ll tx = (step*(step+1)/2+n-m)/2;
    for (auto dx=-5;dx<=5;dx++){
        ll x = tx+dx;
        ll y = step*(step+1)/2-x;
        wait.emplace_back(x,y);
    }

    {
        ll x = max(0ll,step*(step+1)/2-m);
        ll y = step*(step+1)/2-x;
        wait.emplace_back(x,y);
    }
    {
        ll x = min(n,step*(step+1)/2);
        ll y = step*(step+1)/2-x;
        wait.emplace_back(x,y);
    }

    auto cal = [&](ll x,ll y){
        if (x<0 || x>n || y<0 || y>m || x+y!=step*(step+1)/2) return INF;
        return (n-x)*(n-x)+(m-y)*(m-y);
    };

    ll bestx=-1,besty=-1;
    ll minn = INF;
    for (auto& [x,y]:wait){
        ll dis = cal(x,y);
        if (dis<minn){
            minn = dis;
            bestx = x;
            besty = y;
        }
    }

    string res;
    while (step){
        if (bestx>=step){
            res += 'X';
            bestx -= step;
        }
        else{
            res += 'Y';
        }
        step--;
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    