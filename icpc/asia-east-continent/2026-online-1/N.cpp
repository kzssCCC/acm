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
		vec.assign(n+1,-inf);
	}

	void update(int pos,int val){
		for (int i=pos;i<=n;i+=i&-i){
			vec[i] = max(vec[i],val);
		}
	}

	int query(int pos){
		int res = -inf;
		for (int i=pos;i>=1;i-=i&-i){
			res = max(res,vec[i]);
		}
		return res;
	}
};

void solve(){
    int n;
    cin >> n;
    vector<array<int,3>> a(n+1),pre(n+1,{0,0,0});
    for (int i=1;i<=n;i++){
    	for (int j=0;j<3;j++){
    		cin >> a[i][j];
    		pre[i][j] = pre[i-1][j]+a[i][j];
    	}
    }

    auto cmp = [&](int i,int j){
    	return pre[i][0]-pre[i][1]<pre[j][0]-pre[j][1];
    };

    vector<int> dp(n+1,-inf);
    dp[0] = 0;
    function<void(int,int)> cdq = [&](int l,int r){
    	if (l==r) return;
    	int mid = l+r >> 1;
    	cdq(l,mid);
    	vector<int> vec1,vec2,wait,uni(1);
    	for (int i=l;i<=mid;i++){
    		vec1.push_back(i);
    		uni.push_back(pre[i][0]-pre[i][2]);
    	}
    	for (int i=mid+1;i<=r;i++){
    		vec2.push_back(i);
    		uni.push_back(pre[i][0]-pre[i][2]);
    	}
    	sort(vec1.begin(),vec1.end(),cmp);
    	sort(vec2.begin(),vec2.end(),cmp);
    	sort(uni.begin()+1,uni.end());
	    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
	    int m = uni.size()-1;
 		fenwick fw(m);
 	   	int j = 0;

 	   	auto get = [&](int x){
 	   		return lower_bound(uni.begin()+1,uni.end(),x)-uni.begin();
 	   	};

    	for (int i=0;i<vec2.size();i++){
    		while (j<vec1.size() && pre[vec2[i]][0]-pre[vec2[i]][1]>=pre[vec1[j]][0]-pre[vec1[j]][1]){
    			if (dp[vec1[j]]!=-inf){
    				int x = get(pre[vec1[j]][0]-pre[vec1[j]][2]);
    				fw.update(x,dp[vec1[j]]-vec1[j]);
    			}
    			j++;
    		}
    		int temp = fw.query(get(pre[vec2[i]][0]-pre[vec2[i]][2]));
    		if (temp!=-inf) dp[vec2[i]] = max(dp[vec2[i]],vec2[i]+temp);
    	}
    	for (int i=mid+1;i<=r;i++){
    		dp[i] = max(dp[i],dp[i-1]);
    	}
    	cdq(mid+1,r);
    };
    cdq(0,n);
    cout << dp[n] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}