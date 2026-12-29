//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct point{
    ll x,y;
    point(ll x=0,ll y=0):x(x),y(y){}
    point operator+(const point& o)const{
        return {x+o.x,y+o.y};
    }
    point operator-(const point& o)const{
        return {x-o.x,y-o.y};
    }
    bool operator==(const point& o)const{
        return x==o.x && y==o.y;
    }
    ll dis(){
        return x*x+y*y;
    }
};

double getdis(point& a,point& b){
    return sqrt((a-b).dis());
}

const double INF = 1e30;
const double eps = 1e-12;
int sgn(double x){
    if (abs(x)<=eps) return 0;
    if (x>0) return 1;
    else return -1;
}

void solve(){
    int n;
    cin >> n;
    vector<point> p(n+1);
    for (int i=1;i<=n;i++){
        int x,y;
        cin >> x >> y;
        p[i] = {x,y};
    }
    {
        int x,y;
        cin >> x >> y;
        p.push_back({x,y});
        cin >> x >> y;
        p.push_back({x,y});
    }
    ll v1,v2;
    cin >> v1 >> v2;
    int s = n+1, t = n+2;
    n += 2;

    vector<vector<double>> dis(n+1,vector<double>(n+1));
    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++){
            dis[i][j] = getdis(p[i],p[j]);
        }
    }

    vector<double> dp(n+1,INF);
    dp[s] = 0;
    priority_queue<pair<double,int>,vector<pair<double,int>>,greater<>> pq;
    pq.emplace(0,s);
    while (!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if (sgn(d-dp[u])>0) continue;
        for (int v=1;v<=n;v++){
            if (v==u) continue;
            double cost;
            if (u==s){
                cost = dis[u][v]/v1;
            }  
            else{
                double len = dis[u][v]; 
                if (sgn(v2*3-len)>=0){
                    cost = len/v2;
                }
                else{
                    cost = (len-3*v2)/v1+3;
                }
            }
            if (sgn(d+cost-dp[v])<0){
                dp[v] = d+cost;
                pq.emplace(dp[v],v);
            }
        }
    }
    cout << fixed << setprecision(12) << dp[t] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}