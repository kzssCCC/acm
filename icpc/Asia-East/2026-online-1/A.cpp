//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<pair<char,int>> a(n+1);
    map<int,vector<int>> mp;
    for (int i=1;i<=n;i++){
        cin >> a[i].first >> a[i].second;
        mp[a[i].second].push_back(a[i].first);
    }

    for (auto& [v,vec]:mp){
        reverse(vec.begin(),vec.end());
    }

    string res;
    stack<int> stk;

    for (int i=1;i<=n;i++){
        auto& [op,x] = a[i];
        if (op=='+'){
            res += '+';
            stk.push(x);
        }
        else{
            res += '?';
        }

        mp[x].pop_back();
        if (mp[x].empty()) mp.erase(x);

        while (!stk.empty()){
            int u = stk.top();
            stk.pop();

            if (mp.count(u) && mp[u].back()=='T'){
                stk.push(u);
                break;
            }
            res += '-';
        }      
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    