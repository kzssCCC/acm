#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

const int MAXN = 2e5;
vector<bool> f(MAXN+1,true);
vector<int> prime;

void init(){
    f[0] = f[1] = false;
    for (int i=2;i<=MAXN;i++){
        if (f[i]){
            prime.push_back(i);
        }

        for (auto& v:prime){
            if ((ll)v*i>MAXN) break;
            f[v*i] = false;
            if (i%v==0) break;
        }
    }
}


void solve() {
    int n;
    cin >> n;

    auto pd = [&](int x)->bool{
        if (x<2) return false;
        else return f[x];
    };

    if (!pd(n-1)){
        for (int i=1;i<=n;i++){
            cout << i << ' ';
        }
        cout << '\n';
        return;
    }

    int x = n-1;
    while (x>=1 && (pd(n-x) || pd(x))){
        x--;        
    }

    if (x<1){
        cout << -1 << '\n';
    }
    else{
        for (int i=1;i<=x;i++){
            cout << i << ' ';
        }
        for (int i=n;i>x;i--){
            cout << i << ' ';
        }
        cout << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    init();

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt