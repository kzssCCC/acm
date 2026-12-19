//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double eps = 1e-2+1e-9;

void solve(){
	int n;
	cin >> n;
	
	vector<pair<double,double>> res;
	int cnt = 1;
	res.emplace_back(0.0,0.0);
	for (int d=1;cnt<n;d++){
		for (int x=-d;x<=d && cnt<n;x++){
			res.emplace_back(x*eps,d*eps);			
			cnt++;			
		}
		for (int x=-d;x<=d && cnt<n;x++){
			res.emplace_back(x*eps,-d*eps);			
			cnt++;			
		}
		for (int y=-d+1;y<d && cnt<n;y++){
			res.emplace_back(d*eps,y*eps);			
			cnt++;			
		}
		for (int y=-d+1;y<d && cnt<n;y++){
			res.emplace_back(-d*eps,y*eps);			
			cnt++;			
		}
	}

	cout << 2*n << '\n';
	for (auto& [x,y]:res){
		cout << fixed << setprecision(12) << x << ' ' << y << ' ' << 0 << '\n'; 
	}
	for (auto& [x,y]:res){
		cout << fixed << setprecision(12) << x << ' ' << y << ' ' << 1 << '\n'; 
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int t = 1;
	cin >> t;
	while (t--) solve();

	return 0;
}
    