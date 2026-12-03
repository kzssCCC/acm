//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }

    vector<int> left(n+1),right(n+1);
    stack<int> stk;

    for (int i=1;i<=n;i++){
        while (!stk.empty() && p[stk.top()]>p[i]){
            stk.pop();
        }
        left[i] = stk.empty()?0:stk.top();
        stk.push(i);
    }

    while (!stk.empty()) stk.pop();

    for (int i=n;i>=1;i--){
        while (!stk.empty() && p[stk.top()]>p[i]){
            stk.pop();
        }
        right[i] = stk.empty()?n+1:stk.top();
        stk.push(i);
    }

    ll res = n;
    for (int i=1;i<=n;i++){
        int l = left[i]+1;
        int r = right[i]-1;
        if (i==l || i==r){
            res += r-l;
        }
        else{
            res += r-l+1>1;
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