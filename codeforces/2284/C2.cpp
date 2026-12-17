//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct sieve{
	int n;
	vector<bool> f;
	vector<int> prime;
	sieve(int _n){
		n = _n;
		f.assign(n+1,true);
		f[0] = f[1] = false;
		for (int i=2;i<=n;i++){
			if (f[i]) prime.push_back(i);
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;
				if (i%v==0) break;
			}
		}
	}
};
sieve se(1e6);
int p1,p2;

void init(){
	p1 = *upper_bound(se.prime.begin(),se.prime.end(),1e5);
	p2 = *upper_bound(se.prime.begin(),se.prime.end(),p1);
}

const int inf = 2e9;

void solve(){
    int a,b;
    cin >> a >> b;
   	if (a==b){
   		cout << 0 << '\n';
   		return;
   	}
   	if (__gcd(a,b)==1){
   		cout << 1 << '\n';
   		cout << b-a << "\n";
   		return;
   	}
    if (b>p2){
    	if (b%p1){
    		cout << 2 << '\n';
  			cout << p1-a << ' ' << b-p1 << '\n';  		
    	}	
    	else{
    		cout << 2 << '\n';
    		cout << p2-a << ' ' << b-p2 << '\n';
    	}
    	return;
    }
    int p = *(lower_bound(se.prime.begin(),se.prime.end(),b)-1);
    if (p>a){
    	cout << 2 << '\n';
    	cout << p-a << ' ' << b-p << '\n';
    	return;
    }
    vector<int> dp(b+1,inf);
    dp[a] = 0;
    for (int x=a+1;x<=b;x++){
    	for (int y=a;y<x;y++){
    		if (__gcd(x,y)==1 && dp[y]!=inf) dp[x] = min(dp[x],dp[y]+1);
    	}
    }
    cout << dp[b] << '\n';
    vector<int> vec{b};
    int x = b;
    while (x!=a){
    	int y = a;
    	while (dp[y]+1!=dp[x] || __gcd(x,y)!=1) y++;
    	vec.push_back(y);
    	x = y;
    }
    reverse(vec.begin(),vec.end());
    for (int i=1;i<vec.size();i++){
    	cout << vec[i]-vec[i-1] << " \n"[i==vec.size()-1];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}