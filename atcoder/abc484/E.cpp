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

	int query_range(int l,int r){
		if (l>r) return 0;
		return query(r)-query(l-1);
	}
};

void solve(){
    int n; ll L,R;
    cin >> n >> L >> R;
    vector<ll> a(n+1),pre(n+1),uni(1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = pre[i-1]+a[i];
    	uni.push_back(pre[i]);
    }
    uni.push_back(0);
    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    int m = uni.size()-1;
    fenwick fw(m);

    auto get = [&](ll x){
    	return lower_bound(uni.begin()+1,uni.end(),x)-uni.begin();
    };
    fw.update(get(0),1);

  	ll res = 0;
  	for (int i=1;i<=n;i++){
  		int left = lower_bound(uni.begin()+1,uni.end(),pre[i]-R)-uni.begin();
  		int right = upper_bound(uni.begin()+1,uni.end(),pre[i]-L)-uni.begin()-1;
  		res += fw.query_range(left,right);
  		fw.update(get(pre[i]),1);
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