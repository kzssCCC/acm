//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
	int m;
	cin >> m;
	vector<int> a(m+1),b(m+1);
	for (int i=1;i<=m;i++){
		cin >> a[i];
	}
	for (int i=1;i<=m;i++){
		cin >> b[i];
	}
	for (int i=1;i<=m;i++){
		if (3*a[i]<b[i]){
			cout << i << '\n';
			return;
		}
	}
	cout << -1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}