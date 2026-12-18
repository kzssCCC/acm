//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class sieve{
public:
	int n;
	vector<int> prime;
	vector<bool> f;
	vector<int> phi;
	vector<int> mu;
	
	sieve(int _n){
		n = _n;

		phi = vector<int>(n+1);
		phi[1] = 1;

		mu = vector<int>(n+1);
		mu[1] = 1;

		f = vector<bool>(n+1,true);
		f[0] = f[1] = false;
		
		for (int i=2;i<=n;i++){
			if (f[i]){
				prime.push_back(i);
				phi[i] = i-1;
				mu[i] = -1;
			}
			
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;

				if (i%v==0){
					phi[v*i] = phi[i]*v;
					mu[v*i] = 0;
					break;
				}

				phi[v*i] = phi[i]*phi[v];
				mu[v*i] = mu[v]*mu[i];
			}
		}
	}
	
	vector<int> factorize(int x){
		vector<int> res;
		
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				res.push_back(v);
				while (x%v==0) x/=v;
			}
		}
		if (x>1) res.push_back(x);
		
		return res;
	}
	
	vector<pair<int,int>> factorize_cnt(ll x){
		vector<pair<int,int>> res;
		
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				pair<int,int> pr{v,0};
				while (x%v==0){
					pr.second++;
					x/=v;
				}
				res.push_back(pr);
			}
		}
		if (x>1) res.emplace_back(x,1);
		return res;
	}
};

const int N = 1e6;
const int inf = 2e9;
sieve se(N);

void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1),b(n+1,1);
    map<int,int> mp;
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	auto vec = se.factorize_cnt(a[i]);
    	for (auto& [p,c]:vec){
    		if (c&1) b[i] *= p; 
    	}
    	mp[b[i]]++;
    }
    ll res = 0;
    set<int> st;
    for (int i=1;i<=n;i++){
    	auto vec = se.factorize_cnt(a[i]);
    	for (auto& [p,c]:vec){
    		if (c&1){
    			if (!st.insert(p).second) st.erase(p);
    		}
    	}
    	if (st.size()<=7){
    		ll mul = 1;
    		for (auto& v:st){
    			mul *= v;
    			if (mul>N){
    				mul = inf;
    				break;
    			}
    		}
    		auto it = mp.find(mul);
    		if (it!=mp.end()) res += it->second;
    	}
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}