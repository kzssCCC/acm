//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using LL = __int128;
const ll INF = 9e18;

void solve(){
    int n; ll m;
    cin >> n >> m;

    vector<ll> A(n+1),B(n+1);
    for (int i=1;i<=n;i++){
        cin >> A[i] >> B[i];
    }

    vector<int> ord(n+1);
    iota(ord.begin(),ord.end(),0);
    sort(ord.begin()+1,ord.end(),[&](int i,int j){
        return A[i]<A[j];
    });

    ll res = n;
    auto check = [&](ll V){
        stack<pair<ll,ll>> stk;
        LL sum = 0; res = n; 
        for (int i=1;i<=n;i++){
            stk.emplace(A[ord[i]],B[ord[i]]-1);
            ll bl = A[ord[i]]+1, br = i==n?INF:A[ord[i+1]]-1;
            while (!stk.empty() && bl<=br){
                auto [s,cnt] = stk.top();
                stk.pop();
                ll x = min({V+s,br,bl+cnt-1});
                if (x<bl) continue;

                res += x-bl+1;
                sum += (LL)(bl-s+x-s)*(x-bl+1)/2;
                if (sum>m) return false;
                cnt -= x-bl+1;
                if (cnt) stk.emplace(s,cnt);
                bl = x+1;
            } 
        }

        res += (m-(ll)sum)/(V+1);
        return true;
    };

    ll lo = 1, ri = m;
    while (lo<=ri){
        ll mid = lo+(ri-lo>>1);
        if (check(mid)) lo = mid+1;
        else ri = mid-1;
    }

    check(ri);
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}