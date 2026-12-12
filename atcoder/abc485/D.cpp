//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; string s;
    cin >> n >> s;
    s = ' '+s;

    array<set<int>,3> st;
    for (int i=1;i<=n;i++){
    	st[s[i]-'A'].insert(i);
    }

    ll res = 0;
    array<int,3> cnt = {0,0,0};
    int x = 1;
    while (x<=n){
    	cnt[s[x]-'A']++;
    	st[s[x]-'A'].erase(x);
    	if (*min_element(cnt.begin(),cnt.end())) break;
    	x++;
    }

    for (int i=x;i<=n;i++){
    	st[s[i]-'A'].erase(i);
    	if (st[0].size()<2 || st[1].size()<2 || st[2].size()<2) break;
    	int l = max({*st[0].begin(),*st[1].begin(),*st[2].begin()});
    	int r = min({*st[0].rbegin(),*st[1].rbegin(),*st[2].rbegin()})-1;
    	res += max(0,r-l+1);
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}