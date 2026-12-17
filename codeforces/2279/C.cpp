//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;
const double eps = 1e-12;

void solve(){
    int n; ll L;
    cin >> n >> L;
    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    sort(a.begin()+1,a.end());
   	vector<ll> pre(n+1);
   	for (int i=1;i<=n;i++){
   		pre[i] = pre[i-1]+a[i];
   	}

    ll res = accumulate(a.begin()+1,a.begin()+n,0ll);
    for (int V=1;V<ceil(sqrt(L)-eps);V++){
    	ll lim = (L+V-1)/V-1;
    	ll sum = max(0ll,a[n]-lim);
    	int pos = lower_bound(a.begin()+1,a.end(),V)-a.begin();
    	if (pos<=n-1) sum += pre[n-1]-pre[pos-1]-(ll)V*(n-pos);
    	res = min(res,sum);
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}