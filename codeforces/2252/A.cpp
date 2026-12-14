//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    map<int,int> mp;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        mp[a[i]]++;
    }

    int pos = -1;
    int mxcnt = 0;
    for (auto& [v,c]:mp){
        if (c>mxcnt){
            pos = v;
            mxcnt = c;
        }
    }

    if (mxcnt*2>n+2){
        int other = n-mxcnt;
        int sum = 0;
        for (int i=1;i<=n;i++){
            if (a[i]!=pos){
                sum += a[i];
            }
        }

        cout << sum+(other+2)*pos << '\n';
    }   
    else{
        cout << accumulate(a.begin()+1,a.end(),0) << '\n';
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