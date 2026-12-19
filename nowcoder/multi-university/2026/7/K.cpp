#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

void solve() {
    int n;
    cin >> n;
    cin.ignore();
    
    vector<vector<string>> s(n+1);
    vector<int> cur(n+1);
    for (int i=1;i<=n;i++){
        string temp;
        getline(cin,temp);
        stringstream ss(temp);
        
        vector<string> vec;
        string t;
        while (ss >> t){
            vec.push_back(t);
        }
        s[i] = vec;
    }   

    map<string,vector<int>> mp;
    vector<string> res(n+1);
    for (int i=1;i<=n;i++){
        string temp;
        for (auto& t:s[i]){
            temp += t.front();
        }
        mp[temp].push_back(i);
        res[i] = temp;
    }

    while (!mp.empty()){
        auto it = mp.begin();
        auto& vec  = it->second;
        if (vec.size()==1){
            res[vec.front()] = it->first;
            mp.erase(it);
            continue;
        }

        int len = it->first.size();
        vector<int> nvec;
        for (auto& i:vec){
            if (cur[i]>=s[i].size()){
                nvec.push_back(i);
                continue;
            }
            auto& t = s[i][cur[i]++];
            int cnt = 0;
            int pos;
            for (int j=0;j<len;j++){
                if (it->first[j]>='A' && it->first[j]<='Z'){
                    if (cnt++==cur[i]-1){
                        pos = j;
                        break;
                    }
                }
            }

            string ns = it->first.substr(0,pos)+t+it->first.substr(pos+1);
            if (ns!=it->first){
                mp[ns].push_back(i);
            }
            else{
                nvec.push_back(i);
            }
        }

        if (!nvec.empty()){
            it->second = nvec;
        }
        else{
            mp.erase(it);
        }
    }

    for (int i=1;i<=n;i++){
        cout << res[i] << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt