//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    if (n==1){
        cout << 0 << '\n';
    }
    else if (n==2){
        cout << 1 << '\n';
        cout << 1 << ' ' << 1 << '\n';
    }
    else{
        vector<pair<int,int>> res;
        int mid = (n+1)/2;
        res.emplace_back(1,mid);
        
        int l=2,r=n-1;
        while (l<=r){
            res.emplace_back(l,r);
            l++,r--;
        }

        cout << res.size() << '\n';
        for (auto& [l,r]:res){
            cout << l << ' ' << r << '\n';
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    