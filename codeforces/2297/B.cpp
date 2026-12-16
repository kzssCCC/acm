//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> F(int b){
	vector<int> fac;
   	for (int i=1;(ll)i*i<=b;i++){
   		if (b%i==0){
   			fac.push_back(i);
   			if (i*i!=b) fac.push_back(b/i);
   		}
   	}
   	sort(fac.begin(),fac.end());
   	return fac;
}
const int inf = 2e9;

void solve(){
    int a,b;
    cin >> a >> b;
    if (a==b){
    	cout << -1 << "\n";
    	return;
    }
    if (a>b) swap(a,b);
   	auto vec1 = F(a);
   	auto vec2 = F(b);
   	int res = inf;
   	set<int> st1(vec1.begin(),vec1.end());
   	set<int> st2(vec2.begin(),vec2.end());
   	for (auto& v:vec1){
   		if (!st2.count(v)){
   			res = min(res,v);
   			break;
   		}
   	}
   	for (auto& v:vec2){
   		if (!st1.count(v)){
   			res = min(res,v);
   			break;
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