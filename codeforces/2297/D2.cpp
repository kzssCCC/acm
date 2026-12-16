//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void exgcd(ll a,ll b,ll& x,ll& y){
    if (b==0){
        x = 1, y = 0;
    }
    else{
        exgcd(b,a%b,y,x);
        y -= a/b*x;
    }
}

void solve(){
    int n,m;
    cin >> n >> m;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    if (n==1){
    	cout << a[1] << "\n";
        cout << 0 << '\n';
    	return;
    }
    ll A = accumulate(a.begin()+1,a.end(),0ll);
    ll N = (ll)n*(m-1);
    ll g = __gcd(n-1,m);
    ll res = A+((N-A)/g*g);
    ll x,y;
    exgcd((n-1)/g,m/g,x,y);
    ll M = m/g;
    x = (x%M+M)%M;
    ll k = ((res-A)/g%M+M)%M*x%M;
    vector<ll> b(n+1,m-1);
    b[1] = res-(ll)(n-1)*(m-1);

    cout << res << '\n';
    vector<ll> c(n+1);
    for (int i=1;i<=n;i++){
        c[i] = ((a[i]+k)%m-b[i]+m)%m;
        cout << c[i] << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}