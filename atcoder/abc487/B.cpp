//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int a,b;
    cin >> a >> b;
    if (b>=a<<1){
    	cout << -1 << '\n';
    	return;
    }

    int n = 1;
    while ((1<<n)*(2*a-b)<2*a) n++;
    cout << n << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}