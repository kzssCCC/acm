//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct sieve{
	int n;
	vector<bool> f;
	vector<int> prime;
	sieve(int _n){
		n = _n;
		f.assign(n+1,true);
		f[0] = f[1] = false;
		for (int i=2;i<=n;i++){
			if (f[i]) prime.push_back(i);
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;
				if (i%v==0) break;
			}
		}
	}
};
sieve se(3e5);

void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=n;i++){
    	b[i] = *lower_bound(se.prime.begin(),se.prime.end(),a[i]);
    	cout << b[i] << " \n"[i==n];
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