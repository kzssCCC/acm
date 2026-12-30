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
    set<int> st(a.begin()+1,a.end());
   	int cnt = 0;
    for (int i=1;i<=n;i++){
    	bool ok = false;
    	for (int j=1;j<=n;j++){
    		if (j==i) continue;
    		if (st.count(a[i]-a[j])){
    			ok = true;
    			break;
    		}
    	}
    	if (ok) cnt++;
    }
    cout << cnt << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}