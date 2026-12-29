//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; string s;
    cin >> n >> s;
    vector<int> next(n);
    for (int i=1;i<n;i++){
    	int j = next[i-1];
    	while (j && s[j]!=s[i]) j = next[j-1];
    	next[i] = j+(s[j]==s[i]);
    }
    if (*max_element(next.begin(),next.end())) cout << "Wrong Answer\n";
    else cout << "Correct\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}