//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
  	vector<string> f(7);
  	for (int i=1;i<=6;i++){
  		cin >> f[i];
  	} 
  	int res = 4;
  	if (f[1]==f[4]) res++;
  	if (f[2]==f[5]) res++;
  	if (f[3]==f[6]) res++;
  	if (f[1]==f[4] && f[2]==f[5] && f[3]==f[6] && !(f[1]==f[3] && f[2]!=f[3])) res++;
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