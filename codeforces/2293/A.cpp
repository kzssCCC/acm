//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; string s;
    cin >> n >> s;
    s = ' '+s;
    int res = 0;
   	int l = 1;
   	while (l<=n+1){
   		int r = l+1;
   		while (r<=n+1 && s[r]==s[r-1]) r++;
   		if (r-l>1) res++;
   		l = r;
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