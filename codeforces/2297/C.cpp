//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    if (n%4==3){
    	cout << 0 << "\n";
    }
    else if (n%4==0){
    	cout << 1 << "\n";
    }
    else if (n%4==1){
    	if (n==1) cout << 1 << '\n';
    	else cout << 2 << '\n';
    }
    else{
    	cout << 2 << '\n';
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