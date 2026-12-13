//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	int n,m,x;
   	cin >> n >> m >> x;
   	vector<int> a(n+1),b(m+1);
   	for (int i=1;i<=n;i++){
   		cin >> a[i];
   	}
   	for (int i=1;i<=m;i++){
   		cin >> b[i];
   	}
   	sort(a.begin()+1,a.end(),greater<>());
   	sort(b.begin()+1,b.end());
   	int res = 0;
   	int i = 1;
   	while (i<=n && a[i]>=x) i++;
   	res += i-1;
   	int j = 1;
   	while (j<=m && b[j]<=x) j++;
   	res += j-1;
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