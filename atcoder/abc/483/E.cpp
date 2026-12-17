//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;
    vector<string> s(n+1);
    for (int i=1;i<=n;i++){
    	cin >> s[i];
    	s[i] = ' '+s[i];
    }

    auto cal = [&](vector<string>& vec){
    	sort(vec.begin(),vec.end());
    	ll res = 0;
    	int l = 0;
    	while (l<vec.size()){
    		int r = l+1;
    		while (r<vec.size() && vec[r]==vec[l]) r++;
    		int len = r-l;
    		res += (ll)len*(len-1)/2;
    		l = r;
    	}
    	return res;
    };

	ll c0,c1,c2;
	c0 = c1 = c2 = 0;
	{
		vector<string> vec;
		for (int i=1;i<=n;i++){
			vec.push_back(s[i]);
		}
		c0 = cal(vec);
	}
	{
		vector<string> vec;
		for (int i=1;i<=n;i++){
			for (int j=1;j<=m;j++){
				auto t = s[i];
				t[j] = '#';
				vec.push_back(t);
			}
		}
		c1 = cal(vec);
		c1 -= c0*m;
	}
	{
		vector<string> vec;
		for (int i=1;i<=n;i++){
			for (int j=1;j<=m;j++){
				for (int k=j+1;k<=m;k++){
					auto t = s[i];
					t[j] = t[k] = '#';
					vec.push_back(t);
				}
			}
		}
		c2 = cal(vec);
		c2 -= (ll)m*(m-1)/2*c0;
		c2 -= (m-1)*c1;
	}
	cout << c0+c1+c2 << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}