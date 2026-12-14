//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    set<int> st1,st2;
    for (int i=1;i<=n;i++){
        int x;
        cin >> x;
        st1.insert(x);
    }
    for (int i=1;i<=m;i++){
        int x;
        cin >> x;
        st2.insert(x);
    }

    vector<int> temp;
    for (auto& v:st1){
        if (st2.count(v)){
            temp.push_back(v);
        }
    }
    for (auto& v:temp){
        st1.erase(v);
        st2.erase(v);
    }

    vector<int> A,B;
    for (auto& v:st1){
        A.push_back(v);
    }
    for (auto& v:st2){
        B.push_back(v);
    }

    int l1 = A.size();
    int l2 = B.size();
    if (l1<l2){
        cout << "NO" << '\n';
        return;
    }

    for (int i=0;i<l2;i++){
        if (A[i]>B[i]){
            cout << "NO" << '\n';
            return;
        }
    }

    int j = l2;
    for (int i=0;i<l2;i++){
        while (j<l1 && A[j]<B[i]){
            j++;
        }
        if (j>=l1){
            cout << "NO" << '\n';
            return;
        } 
        j++;
    }
    cout << "YES" << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    