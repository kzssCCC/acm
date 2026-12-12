//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    string s;
    cin >> s;
    s = ' '+s;

    vector<int> cnt(n+1),A(n+1),B(n+1);
    for (int i=1;i<=n;i++){
        cnt[i] = cnt[i-1]+(s[i]=='(');
        A[i] = i-cnt[i];
        B[i] = 2*cnt[i]-i;
    }

    int mx = 0;
    deque<int> dq{0};
    multiset<int> st{0};

    for (int r=1;r<=n;r++){
        while (!dq.empty() && A[dq.front()]<A[r]-k){
            st.extract(B[dq.front()]);
            dq.pop_front();
        }

        if (!st.empty()){
            mx = max(mx,B[r]-*st.begin());
        }

        dq.push_back(r);
        st.insert(B[r]);

        if (A[r]<=k){
            mx = max(mx,min(B[r]+k,n/2));
        }
    }

    cout << mx << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    