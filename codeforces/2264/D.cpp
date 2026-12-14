//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

string cal(int n){
    int p = (n+1)/3;
    int q = (n+1)%3;
    
    vector<int> vec;
    for (int i=0;i<q;i++){
        vec.push_back(p+1);
    }
    for (int i=0;i<3-q;i++){
        vec.push_back(p);
    }

    int pos = 0;
    while (pos<3 && vec[pos]&1){
        pos++;
    }

    string res(n+1,'0');
    if (pos==3){
        res[1] = res[1+vec[0]] = res[2*vec[0]] = '1';
    }
    else{
        swap(vec[1],vec[pos]);
        res[vec[0]] = res[vec[0]+vec[1]] = '1';
    }

    res.erase(res.begin());
    return res;
}

void solve(){
    int n;
    cin >> n;

    if (n==1){
        cout << "1" << '\n';
        return;
    }

    if (n==2){
        cout << "10" << '\n';
        return;
    }

    auto s = cal(n);
    cout << s << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    