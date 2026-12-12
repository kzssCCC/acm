//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    string s;
    cin >> s;
    s = ' '+s;

    vector<int> last(10,n+1);
    vector<vector<int>> next(n+2,vector<int>(10,n+1));
    for (int i=n;i>=1;i--){
        last[s[i]-'0'] = i;
        for (int j=0;j<10;j++){
            next[i][j] = last[j];
        }
    }

    vector<ll> diff1(n+2),diff2(n+2);
    for (int l=1;l<=n;l++){
        int left=l,right=l;
        {
            left = next[left][2];
            left = next[left][0];
            left = next[left][2]; 
            left = next[left][5]; 
        }
        {
            right = next[right][2];
            right = next[right][0];
            right = next[right][2];
            right = next[right][6];
        }

        if (left>n) continue;
        right--;
        if (left>right) continue;

        diff2[l] += right-left+1;
        diff2[left+1] -= right-left+1;
        diff1[left+1] += -1;
        diff1[right+1] -= -1;
        diff2[left+1] += right+1;
        diff2[right+1] -= right+1; 
    }

    for (int i=1;i<=n;i++){
        diff1[i] += diff1[i-1];
        diff2[i] += diff2[i-1];
        cout << (ll)i*(n-i+1)-(diff1[i]*i+diff2[i]) << " \n"[i==n];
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
    