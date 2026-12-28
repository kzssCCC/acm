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
    int n; ll k;
    cin >> n >> k;
    vector<ll> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = pre[i-1]+a[i];
    }

    auto check = [&](ll V)->bool{
    	vector<ll> uni(1);
    	for (int i=1;i<=n;i++){
    		uni.push_back(V*i-pre[i]);
    	}
    	uni.push_back(0);
    	sort(uni.begin()+1,uni.end());
    	uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    	int m = uni.size()-1;
    	fenwick fw(m);
    	fw.update(lower_bound(uni.begin()+1,uni.end(),0)-uni.begin(),1);
    	ll res = 0;
    	for (int i=1;i<=n;i++){
    		int x = lower_bound(uni.begin()+1,uni.end(),V*i-pre[i])-uni.begin();
    		res += fw.query(x-1);
    		if (res>=k) return false;
    		fw.update(x,1);
    	}
    	return res<k;
    };

    ll l = 1, r = 1e9;
    while (l<=r){
    	ll mid = l+r >> 1;
    	if (check(mid)) l = mid+1;
    	else r = mid-1;
    }
    cout << r << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}