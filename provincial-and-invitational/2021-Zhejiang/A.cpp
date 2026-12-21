//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	ll a = 0, b = 0;
   	for (int i=0;i<5;i++){
   		int x;
   		cin >> x;
   		a += x;
   	} 
   	for (int i=0;i<5;i++){
   		int x;
   		cin >> x;
   		b += x;
   	} 
   	if (a>=b) cout << "Blue\n";
   	else cout << "Red\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}