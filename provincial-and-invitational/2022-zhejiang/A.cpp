//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int a,b;
    cin >> a >> b;
    if (a==b){
    	cout << 0 << '\n';
    }
    else if (a<b){
    	if ((a&1)!=(b&1)) cout << 1 << '\n';
    	else if ((b-a)/2&1) cout << 2 << '\n';
    	else cout << 3 << '\n';
    }
    else{
    	if ((a&1)==(b&1)) cout << 1 << '\n';
    	else cout << 2 << '\n';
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