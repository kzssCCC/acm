//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<ll> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> b[i];
    }

    auto check0 = [&](int i){
    	return i<=n && i-1>=1 && (a[i]-b[i]<a[i-1]-b[i-1] || a[i-1]+b[i-1]>a[i]+b[i]);
    };

    auto check1 = [&](int i){
    	return i-1>=1 && i+1<=n && a[i]-b[i]>a[i-1]-b[i-1] && a[i]-b[i]<a[i-1]+b[i-1] && a[i]+b[i]>a[i+1]-b[i+1] && a[i]+b[i]<a[i+1]+b[i+1];
    };

    array<int,2> cnt = {0,0};
    for (int i=1;i<=n;i++){
		if (check0(i)) cnt[0]++;
		if (check1(i)) cnt[1]++;    	
    }

    int q;
    cin >> q;
    while (q--){
    	int pos; ll val;
    	cin >> pos >> val;
    	if (check0(pos)) cnt[0]--;
    	if (check0(pos+1)) cnt[0]--;
    	if (check1(pos)) cnt[1]--;	
    	if (check1(pos-1)) cnt[1]--;	
    	if (check1(pos+1)) cnt[1]--;
    	b[pos] = val;
    	if (check0(pos)) cnt[0]++;	
    	if (check0(pos+1)) cnt[0]++;
    	if (check1(pos)) cnt[1]++;	
    	if (check1(pos-1)) cnt[1]++;	
    	if (check1(pos+1)) cnt[1]++;
    	if (cnt[0]+cnt[1]==0) cout << "Yes\n";
    	else cout << "No\n";	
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