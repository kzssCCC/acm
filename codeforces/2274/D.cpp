//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> res;
    int s = 1;

    auto ck = [&](int x){
        return (x%3+3)%3;
    };

    for (int a=0;a<3;a++){
        int v = n<<1;
        while (ck(v-s)!=a){
            v--;
        }

        while (v>=2){
            res.push_back(v);
            s++;
            v -= 2;
        }
    }

    cout << res.size() << '\n';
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
