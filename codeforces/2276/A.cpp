//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int a,b;
    cin >> a >> b;

    if (a<=b){
        cout << -1 << '\n';
        return;
    }

    auto check = [&](int mid){
        int p = b/mid;
        int q = b%mid;
        return a>=(p+2)*q+(p+1)*(mid-q);
    };

    int l=1,r=b;
    while (l<=r){
        int mid = l+r >> 1;
        if (check(mid)){
            l = mid+1;
        }
        else{
            r = mid-1;
        }
    }

    cout << r << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    