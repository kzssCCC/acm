//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 5e5;
const int B = 500;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i] >> b[i];
    }
    
    vector<ll> f(N+1),g(N+1);
    vector<vector<int>> diff(B+1,vector<int>(N+1));
    for (int i=1;i<=n;i++){
    	if (b[i]>B){
    		int x = b[i]-a[i];
    		while (x<=N){
    			g[x] += b[i];
    			x += b[i];
    		}
    	}
    	else{
    		diff[b[i]][b[i]-a[i]]++;
    	}
    }
    for (int k=1;k<=B;k++){
    	for (int i=1;i<=N;i++){
    		if (i-k>=0) diff[k][i] += diff[k][i-k];
    		g[i] += (ll)diff[k][i]*k;
    	}
    }
    f[0] = accumulate(a.begin()+1,a.end(),0ll);
    for (int i=1;i<=N;i++){
    	f[i] = f[i-1]+n-g[i];
    }
    int q;
    cin >> q;
    while (q--){
    	int x;
    	cin >> x;
    	cout << f[x] << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}