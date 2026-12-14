//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m,x,y;
    cin >> n >> m >> x >> y;

    vector<int> a(x+1),b(y+1);
    for (int i=1;i<=x;i++){
        cin >> a[i];
    }
    for (int i=1;i<=y;i++){
        cin >> b[i];
    }

    ll res = 0;
    int c0=0,c1=0,c2=0; 
    int i=x,j=y;

    while (c0<n+m-1){
        if (i<1 && j<1) break;
        if (i>=1 && j>=1 && a[i]==b[j]){
            res += a[i];
            c0++;
            i--,j--;
        }
        else if (j<1 || i>=1 && a[i]>b[j]){
            if (c1<n){
                res += a[i];
                c1++;
                c0++;
            }
            i--;
        }
        else{
            if (c2<m){
                res += b[j];
                c2++;
                c0++;
            }
            j--;
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}