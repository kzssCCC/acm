//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int l,r;
    cin >> l >> r;

    int sum = (l+r)*(r-l+1)/2;
    int cnt = 0;

    while (1){
        if (sum<l){
            cnt++;
            sum -= l++;
        }
        else if (sum>r){
            cnt++;
            sum -= r--;
        }
        else break;
    }

    cout << cnt << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}