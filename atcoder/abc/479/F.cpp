//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
	int n;
	vector<int> vec;

	fenwick(int _n){
		n = _n;
		vec.assign(n+1,0);
	}

	void update(int pos,int val){
		for (int i=pos;i<=n;i+=i&-i){
			vec[i] += val;
		}
	}

	int query(int pos){
		int res = 0;
		for (int i=pos;i>=1;i-=i&-i){
			res += vec[i];
		}
		return res;
	}
};

void solve(){
    int n;
    cin >> n;
    vector<ll> S(n+1),T(n+1);
    for (int i=1;i<=n;i++){
    	cin >> S[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> T[i];
    }
    vector<int> ord1(n+1),ord2(n+1);
    iota(ord1.begin()+1,ord1.end(),1);
    iota(ord2.begin()+1,ord2.end(),1);
    sort(ord1.begin()+1,ord1.end(),[&](int i,int j){
    	return S[i]<S[j];
    });
    sort(ord2.begin()+1,ord2.end(),[&](int i,int j){
    	return T[i]<T[j];
    });
    vector<int> rk1(n+1),rk2(n+1);
    for (int i=1;i<=n;i++){
    	rk1[ord1[i]] = i;
    	rk2[ord2[i]] = i;
    }
   	ll res = 0;
   	fenwick fw(n);

   	auto rev = [&](int x){
   		return n-x+1;
   	};

   	for (int i=1;i<=n;i++){
   		res += fw.query(rev(rk2[ord1[i]]));
   		fw.update(rev(rk2[ord1[i]]),1);
   		res += abs(S[i]-rk1[i]-(T[i]-rk2[i]));
   	}
   	cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}