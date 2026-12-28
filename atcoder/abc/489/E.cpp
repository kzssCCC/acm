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
    int n,m;
    cin >> n >> m;
    vector<pair<int,int>> a(n+1);
    for (int i=1;i<=n;i++){
    	int s,l;
    	cin >> s >> l;
    	a[i] = {s,s+l-1};
    } 
    sort(a.begin()+1,a.end(),[&](auto& p1,auto& p2){
    	return p1.second<p2.second;
    });
    priority_queue<pair<int,int>> pq;
    fenwick fw(m<<1);

    auto rev = [&](int x){
    	return 2*m+1-x;
    };

    ll res = 0;
    for (int i=n;i>=1;i--){
    	while (!pq.empty()){
    		auto [d,id] = pq.top();
    		if (d<=a[i].second+1) break;
    		fw.update(rev(a[id].second),-1);
    		pq.pop();
    	}
    	res += fw.query(rev(m+a[i].first-1));
    	fw.update(rev(a[i].second),1);
    	pq.push({a[i].first,i});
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