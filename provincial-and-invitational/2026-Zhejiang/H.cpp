//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;
    if (s.size()<9){
    	cout << "NO\n";
    	return;
    }
    if (s.substr(0,9)!="ucup-team"){
    	cout << "NO\n";
    	return;
    }
    string t = s.substr(9);
    for (auto& ch:t){
    	if (!isdigit(ch)){
    		cout << "NO\n";
    		return;
    	}
    }
    if (t.size()<3 || t[0]=='0'){
    	cout << "NO\n";
    	return;
    }
    cout << "YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}