//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	int n;
   	cin >> n;
   	vector<int> a(n+1);
   	for (int i=1;i<=n;i++){
   		cin >> a[i];
   	}

   	ll res = 1;
   	int l = 1;
   	vector<int> b(n+1);
   	while (l<=n){
   		int r = l+1;
   		while (r<=n && a[r]==a[l]) r++;
   		res += l-1-b[a[l]];
   		b[a[l]] += r-l;
   		l = r;
   	}
   	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}