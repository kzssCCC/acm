//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lll = __int128;

struct point{
	ll x,y;
	point(ll x=0,ll y=0):x(x),y(y){}
	point operator+(const point& o)const{
		return {x+o.x,y+o.y};
	}
	point operator-(const point& o)const{
		return {x-o.x,y-o.y};
	}
	point operator-()const{
		return {-x,-y};
	}
	lll operator^(const point& o)const{
		return (lll)x*o.y-(lll)y*o.x;
	}
};

int half(const point& p){
	return p.y<0 || p.y==0 && p.x<0;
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
    sort(p.begin()+1,p.end(),[&](auto& p1,auto& p2){
    	if (half(p1)!=half(p2)) return half(p1)<half(p2);
    	return (p1^p2)>0;
    });
    for (int i=1;i<=n;i++){
    	p.push_back(p[i]);
    }
    int mx = 0;
    int j = 1;
    for (int i=1;i<=n;i++){
    	j = max(j,i+1);
    	while (j<=i+n-1 && (p[j]^-p[i])>0) j++;
    	mx = max(mx,j-i);
    }
    cout << mx << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}