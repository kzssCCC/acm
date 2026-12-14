//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> res(n+1);
    auto check = [&](int mid){
        int cur = n;
        int tot = 1;

        for (int i=mid;i>=1;i--){
            int take = mid/i*i;
            for (int t=0;t<mid/i;t++){
                int cnt = i;
                while (tot<=n && cnt){
                    res[tot++] = cur;
                    cnt--;
                }

                if (tot>n) return true;
                if (--cur<1) return false;
            }
        }

        return tot>n;
    };

    int l=1,r=n;
    while (l<=r){
        int mid = l+r >> 1;
        if (check(mid)){
            r = mid-1;
        }
        else{
            l = mid+1;
        }
    }

    cout << l << '\n';
    check(l);
    for (int i=1;i<=n;i++){
        cout << res[i] << " \n"[i==n];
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
    