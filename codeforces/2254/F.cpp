//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1),b(n+1);
    int s1=0,s2=0;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        s1 ^= a[i];
    }

    for (int i=1;i<=n;i++){
        cin >> b[i];
        s2 ^= b[i];
    }

    vector<int> A(n+1);
    A[0] = s1;
    for (int i=1;i<=n;i++){
        A[i] = a[i]^s1;
    }

    vector<int> B(n+1);
    B[0] = s2;
    for (int i=1;i<=n;i++){
        B[i] = b[i]^s2;
    } 

    sort(A.begin(),A.end());
    sort(B.begin(),B.end());

    if (A==B){
        cout << "YES" << '\n';
    }
    else{
        cout << "NO" << '\n';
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
    