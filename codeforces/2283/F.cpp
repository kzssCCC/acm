//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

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
    int n;
    cin >> n;
    vector<int> L(n+1),R(n+1);
    vector<vector<array<int,2>>> ev(n+2);
    for (int i=2;i<=n;i++){
    	cin >> L[i] >> R[i];
    	ev[L[i]].push_back({i,0});
    	ev[R[i]+1].push_back({i,1});
    }

    vector<int> minn(n+1,inf);
    vector<vector<int>> wait(n+1);
    multiset<int> st;
    for (int i=1;i<=n;i++){
    	for (auto& [to,op]:ev[i]){
    		if (op==0) st.insert(to);
    		else st.extract(to);
    	}
    	minn[i] = st.empty()?inf:*st.begin();
    	if (minn[i]!=inf) wait[minn[i]].push_back(i);
    }

 	fenwick fw(n);
 	for (int i=1;i<=n;i++){
 		fw.update(i,1);
 	}
 	vector<int> ord(n+1);
 	iota(ord.begin()+1,ord.end(),1);
 	sort(ord.begin()+1,ord.end(),[&](int i,int j){
 		return R[i]<R[j];
 	});
 	int j = 1;
 	ll res = 0;
 	for (int i=1;i<=n;i++){
 		while (j<=R[ord[i]]){
 			for (auto& id:wait[j]){
 				fw.update(id,-1);
 			}
 			j++;
 		}
 		res += fw.query_range(L[ord[i]],R[ord[i]]);
 	}
 	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}