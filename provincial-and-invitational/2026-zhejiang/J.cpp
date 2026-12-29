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

	int kth(int K){
		int pos = 0, sum = 0;
		for (int k=20;k>=0;k--){
			if (pos+(1<<k)<=n && sum+vec[pos+(1<<k)]<K){
				sum += vec[pos+(1<<k)];
				pos += 1<<k;
			}
		}
		return pos+1;
	}
};

void solve(){
	int q,c;
	cin >> q >> c;
	int N = 5e5+10;
	vector<int> V1(N+1),V2(N+1);
	vector<array<int,3>> que(q+3);
	que[1] = {1,0,c};
	que[2] = {2,0,c};
	for (int i=3;i<=q+2;i++){
		int op,x,y;
		cin >> op >> x >> y;
		que[i] = {op,x,y};
	}

	fenwick fw1(N),fw2(N);
	for (int i=1;i<=N;i++){
		fw1.update(i,1);
		fw2.update(i,1);
	}

	vector<pair<int,int>> ask(q+3);
	for (int i=q+2;i>=1;i--){
		auto& [op,x,y] = que[i];
		if (op==1){
			int pos = fw1.kth(x+1);
			V1[pos] = i;
			fw1.update(pos,-1);
		}
		else if (op==2){
			int pos = fw2.kth(x+1);
			V2[pos] = i;
			fw2.update(pos,-1);
		}
		else{
			ask[i] = {fw1.kth(x),fw2.kth(y)};
		}
	}

	for (int i=1;i<=q+2;i++){
		auto& [op,x,y] = que[i];
		if (op==3){
			int id1 = V1[ask[i].first];
			int id2 = V2[ask[i].second];
			cout << (id1>id2?que[id1][2]:que[id2][2]) << "\n";
		}
	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}