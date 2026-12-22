//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k; string s;
    cin >> n >> k >> s;
    s = ' '+s;
    int res = 0;
    vector<int> pre(n+1);
    for (int i=1;i<=n;i++){
    	pre[i] = pre[i-1]+(s[i]=='o');
    }
    vector<int> suf(n+2);
    for (int i=n;i>=1;i--){
    	suf[i] = suf[i+1]+(s[i]=='l');
    }
    for (int i=2;i<=n-1;i++){
    	int rem = k;
    	if (s[i]!='w') rem--;
    	if (suf[i+1]==0) rem--;
    	if (rem<0) continue;
    	int t = min(i-1,pre[i-1]+rem);
    	if (t) res = max(res,2+t);
    	// cerr << "!!! " << i << " " << 2+t << "\n";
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