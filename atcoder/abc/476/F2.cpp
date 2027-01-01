//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,M;
    cin >> n >> M;
    vector<ll> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> b[i];
    }
    vector<pair<int,int>> idx;
    for (int i=1;i<=n;i++){
    	for (int j=1;j<=n;j++){
    		idx.push_back({i+j,i-j});
    	}
    }
    auto g = [&](int u,int v){
    	assert((u+v)%2==0);
    	assert((u-v)%2==0);
    	int x = (u+v)/2;
    	int y = (u-v)/2;
    	return a[x]*b[y]%M;
    };
    vector<ll> A(n<<1|1),B(n<<1|1),F(n<<1|1),G(n<<1|1);
    for (auto& [u,v]:idx){
    	A[u] += g(u,v);
    	B[v+n] += g(u,v);
    }
    {
    	vector<array<ll,2>> P(2*n+1,{0,0}),Q(2*n+2,{0,0});
    	for (int i=2;i<=2*n;i++){
    		P[i][0] = P[i-1][0]+A[i];
    		P[i][1] = P[i-1][1]+(ll)i*A[i];
    	}
    	for (int i=2*n;i>=2;i--){
    		Q[i][0] = Q[i+1][0]+A[i];
    		Q[i][1] = Q[i+1][1]+(ll)i*A[i];
    	}
    	for (int i=2;i<=n<<1;i++){
    		F[i] = i*P[i][0]-P[i][1]+Q[i][1]-i*Q[i][0];
    	}
    }
    {
    	vector<array<ll,2>> P(n<<1|1,{0,0}),Q(n<<1|1,{0,0});
    	for (int i=1-n;i<=n-1;i++){
    		P[i+n][0] = P[i-1+n][0]+B[i+n];
    		P[i+n][1] = P[i-1+n][1]+(ll)i*B[i+n];
    	}
    	for (int i=n-1;i>=1-n;i--){
    		Q[i+n][0] = Q[i+1+n][0]+B[i+n];
    		Q[i+n][1] = Q[i+1+n][1]+(ll)i*B[i+n];
    	}
    	for (int i=1-n;i<=n-1;i++){
    		G[i+n] = i*P[i+n][0]-P[i+n][1]+Q[i+n][1]-i*Q[i+n][0];
    	}
    }
    ll res = 0;
    for (auto& [x,y]:idx){
    	ll cur = (F[x]+G[y+n])/2;
    	int u = (x+y)/2;
    	int v = (x-y)/2;
    	cur += (ll)(u-1)*n+v-1;
    	res ^= cur;
    }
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