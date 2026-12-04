//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<string> s(n+1);
    for (int i=1;i<=n;i++){
    	cin >> s[i];
    	s[i] = ' '+s[i];
    }

    vector<bool> open(m+1,false);
    for (int i=1;i<=n;i++){
    	if (count(s[i].begin()+1,s[i].end(),'o')==0){
    		cout << "Faucet " << i << "\n";
    		return;
    	}
    	for (int j=1;j<=m;j++){
    		if (s[i][j]=='o') open[j] = true;
    	}
    }

    int pos = find(open.begin()+1,open.end(),false)-open.begin();
    cout << "Drain " << pos << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}