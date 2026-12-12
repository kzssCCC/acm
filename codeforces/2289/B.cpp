//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    } 

    int cnt = 0;
    multiset<int> st;

    for (int i=1;i<=n-k+1;i++){
        st.insert(a[i]);
    }

    for (int i=1;i<=k;i++){
        int l = i;
        int r = n-k+i;
        assert(!st.empty());
        if (*st.begin()==*st.rbegin()) cnt++;
        st.extract(a[l]);
        if (r+1<=n) st.insert(a[r+1]);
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