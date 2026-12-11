//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,r;
    cin >> n >> r;
    vector<int> a(n+1),c(n+1);
    vector<ll> pre(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = (pre[i-1]+a[i])%r;
    }
    for (int i=1;i<=n;i++){
    	cin >> c[i];
    }

   	vector<int> left(n+1);
   	map<int,int> mp;
   	int use = 0, j = 1;
   	for (int i=1;i<=n;i++){
   		if (mp[pre[i]]++==0) use++;
   		while (use==r){
   			if (--mp[pre[j]]==0) use--;
   			j++;
   		}
   		left[i] = j;
   	}

   	vector<ll> dp(n+1);
   	multiset<ll> st{c[1]};
   	j = 0;
   	bool ok = true;
   	for (int i=1;i<=n;i++){
   		if (pre[i]==0) ok = false;
   		if (ok) dp[i] = 0;
   		else{
			while (j<left[i]-1){
				st.extract(dp[j]+c[j+1]);
				j++;
			}   			
			dp[i] = *st.begin();
   		}
   		if (i+1<=n) st.insert(dp[i]+c[i+1]);
   	}
   	cout << dp[n] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}