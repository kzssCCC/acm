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
sieve se(N);
vector<int> fac[N+1];
bool C[N+1];
vector<int> S[N+1];

void init(){
	for (int i=1;i<=N;i++){
		auto facp = se.factorize_cnt(i);
		C[i] = true;
		fac[i].push_back(1);
		for (auto& [p,c]:facp){
			if (c>1) C[i] = false;
			int sz = fac[i].size();
			int pw = p;
			for (int t=0;t<c;t++){
				for (int j=0;j<sz;j++){
					fac[i].push_back(fac[i][j]*pw);
				}
				if (t+1<c) pw*=p;
			}
		}
	}	
	for (int i=1;i<=N;i++){
		S[i].assign(N/i+1,0);
		for (int j=1;i*j<=N;j++){
			S[i][j] = S[i][j-1]+C[i*j];
		}
	}
}

const double eps = 1e-12;

void solve(){
	int n;
	cin >> n;

	auto F = [&](int x){
		return (int)(sqrt(n*1.0/x)+eps);
	};

	ll res = 0;
	for (int v=1;(ll)v*v<=n;v++){
		if (!C[v]) continue;
		for (int u=1;u<=v;u++){
			if (!C[u] || __gcd(u,v)>1) continue;
			auto P = [&](int x){
				ll sum = 0;
				for (auto& d:fac[u*v]){
					sum += se.mu[d]*S[d][x/d];
				}
				return sum;
			};

			int L = v+1;
			while ((ll)v*L<=n){
				int A = F(u*L), B = F(v*L);
				int R = min(n/(u*A*A),n/(v*B*B));
				res += (ll)F(u*v)*A*B*(P(R)-P(L-1))*(u==v?3:6);
				L = R+1;
			}
		}
	}

	int temp = F(1);
	res += (ll)temp*temp*temp;
	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}