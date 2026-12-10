//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    int odd=0,even=0;
    for (int i=1;i<=n;i++){
        int x;
        cin >> x;
        if (x&1) odd++;
        else even++;
    }

    if (odd&1^1){
        cout << "Moggity" << '\n';
        return;
    }

    if (odd==1){
        if (even==0 || even>1){
            cout << "Moggity" << '\n';
        }
        else{
            cout << "Larpity" << '\n';
        }
    }
    else if (odd==3){
        if (even){
            cout << "Moggity" << '\n';
        }
        else{
            cout << "Larpity" << '\n';
        }
    }
    else{
        cout << "Moggity" << '\n';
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
    