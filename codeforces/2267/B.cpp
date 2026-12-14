//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1),cnt(101);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        cnt[a[i]]++;
    }

    vector<int> A(101);
    vector<int> res;

    for (int i=100;i>=1;i--){
        while (cnt[i]){
            res.push_back(i);
            cnt[i]--;
            A[i]++;
        }

        for (int j=i-1;j>=1;j--){
            while (cnt[j] && A[j]<A[i]){
                cnt[j]--;
                res.push_back(j);
                A[j]++;
            } 
        }
    }

    for (auto& v:res){
        cout << v << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    