//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;
    if (s.back()=='L'){
    	cout << -1 << "\n";
    	return;
    }
    int n = s.size();
    ll res = 1;
    for (int i=n-1;i>=0;i--){
    	if (s[i]=='S'){
    		res += res+1;
    	}
    	else{
    		res++;
    	}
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