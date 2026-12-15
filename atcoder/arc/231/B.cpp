//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int a,b,c;
    cin >> a >> b >> c;
    vector<int> X,Y;
    for (int i=0;i<a;i++){
    	X.push_back(i);
    	if ((i^c)<b){
    		cout << "No\n";
    		return;
    	}
    }
    X.push_back(1<<10);
    for (int i=0;i<b;i++){
    	Y.push_back(i);
    }
    for (int i=0;i<c;i++){
    	Y.push_back((1<<10)^i);
    }
    cout << "Yes\n";
    cout << X.size() << ' ';
    for (auto& v:X){
    	cout << v << ' ';
    }
    cout << '\n';
    cout << Y.size() << ' ';
    for (auto& v:Y){
    	cout << v << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}