//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    }

    vector<int> a,b;
    ll res = 0;

    auto get = [&](int x){
    	int l = 0, r = b.size()-1;
		while (l<=r){
			int mid = l+r >> 1;
			if (x>b[mid]) r = mid-1;
			else l = mid+1;
		}
		return b.size()-l;
    };

    for (int i=1;i<=n;i++){
    	{
    		int pos = lower_bound(a.begin(),a.end(),p[i])-a.begin();
    		if (pos==a.size()){
    			a.push_back(p[i]);
    		}
    		else{
    			res -= get(a[pos]);
    			a[pos] = p[i];
    		}
   			res += get(p[i]); 		
    	}
    	{
    		int pos;
    		{
    			int l = 0, r = b.size()-1;
    			while (l<=r){
    				int mid = l+r >> 1;
    				if (b[mid]>p[i]) l = mid+1;
    				else r = mid-1;
    			}
    			pos = l;
    		}
    		if (pos==b.size()){
    			b.push_back(p[i]);
    		}
    		else{
    			res -= a.end()-upper_bound(a.begin(),a.end(),b[pos]);
    			b[pos] = p[i];
    		}
    		res += a.end()-upper_bound(a.begin(),a.end(),p[i]);
    	}
    	cout << res << " \n"[i==n];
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