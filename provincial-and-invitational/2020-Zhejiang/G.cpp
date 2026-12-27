//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double INF = 1e30;

struct point{
	ll x,y;
	point(ll x=0,ll y=0):x(x),y(y){}
	point operator+(const point& o)const{
		return {x+o.x,y+o.y};
	}
	point operator-(const point& o)const{
		return {x-o.x,y-o.y};
	}
	ll dis(){
		return x*x+y*y;
	}
};

void solve(){
	point s,t; ll vf,vp,vh; int n;
	cin >> s.x >> s.y >> t.x >> t.y >> vf >> vp >> vh >> n;
	vector<pair<point,ll>> p(n+1);
	for (int i=0;i<=n;i++){
		int x,y,v;
		cin >> x >> y >> v;
		p[i] = {{x,y},v};
	}
	sort(p.begin()+1,p.end(),[&](auto& p1,auto& p2){
		return p1.second < p2.second;
	});
	vector<double> dp(n+1,INF);
	dp[0] = 0;
	for (int i=1;i<=n;i++){
		if (p[i].second<=vp) continue;
		for (int j=0;j<i;j++){
			if (p[j].second<=vp) continue;
			double t1 = sqrt((p[i].first-p[j].first).dis())/vh;
			double rise = t1*vp;
			double t2 = rise/(p[j].second-vp);
			dp[i] = min(dp[i],dp[j]+t1+t2);
		}
	}
	double res = INF;
	for (int i=0;i<=n;i++){
		if (p[i].second<=vp) continue;
		double t1 = sqrt((t-p[i].first).dis())/vh;
		double rise = t1*vp;
		double t2 = rise/(p[i].second-vp);
		res = min(res,dp[i]+t1+t2);
	}
	cout << fixed << setprecision(12) << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}