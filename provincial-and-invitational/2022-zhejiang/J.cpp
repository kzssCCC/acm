//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double PI = acos(-1);
const double eps = 1e-12;
int sgn(double x){
    if (abs(x)<=eps) return 0;
    if (x>0) return 1;
    else return -1;
}

struct point{
    double x,y;
    point(double x=0,double y=0):x(x),y(y){}
    point operator+(const point& o)const{
        return {x+o.x,y+o.y};
    }
    point operator-(const point& o)const{
        return {x-o.x,y-o.y};
    }
    double operator^(const point& o)const{
    	return x*o.y-y*o.x;
    }
};

point rotate(const point& p,double angle){
	return {p.x*cos(angle)-p.y*sin(angle),p.y*cos(angle)+p.x*sin(angle)};
}

void solve(){
  	int ds,dt;
  	cin >> ds >> dt; 
 	point s = {cos(PI*ds/180.0),sin(PI*ds/180.0)};	
 	point t = {cos(PI*dt/180.0),sin(PI*dt/180.0)};
 	if (ds==dt){
 		cout << 0 << "\n";
 		cout << fixed << setprecision(12) << s.x << " " << s.y << "\n";
 		return;
 	}	
  	bool SWAP = false;
  	double angle = 0;
  	if (sgn(s^t)<0){
  		SWAP = true;
  		swap(s,t);
  		swap(ds,dt);
  	}

  	vector<point> res;
  	int theta = (dt-ds+360)%360;
  	if (theta<=90){
  		res.push_back(s);
  		res.push_back(s+t);
  		res.push_back(t);
  	}
  	else if (theta<=131){
  		double alpha = (theta/2.0)*PI/180.0;
  		angle = -alpha-(ds*PI/180.0);
  		s = rotate(s,angle);
  		t = rotate(t,angle);
  		double delta = 4*cos(alpha)*cos(alpha)-4*(-sin(alpha)+0.25);
  		double X = (2*cos(alpha)+sqrt(delta))/2.0;
  		res.push_back(s);
  		res.push_back({X,-0.5});
  		res.push_back({X,0.5});
  		res.push_back(t);
  	}
  	else{
  		auto t1 = rotate(s,PI/2.0);
  		res.push_back(s);
  		res.push_back(s+t1);
  		res.push_back(t1);
  		res.push_back(t1+t);
  		res.push_back(t);
  	}

  	for (auto& p:res){
  		p = rotate(p,-angle);
  	}
  	if (SWAP) reverse(res.begin(),res.end());
  	cout << res.size()-1 << '\n';
  	for (auto& p:res){
  		cout << fixed << setprecision(12) << p.x << ' ' << p.y << '\n'; 
  	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}