//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    vector<string> s(n+1);
    for (int i=1;i<=n;i++){
        cin >> s[i];
    }  

    sort(s.begin()+1,s.end(),[&](auto& p1,auto& p2){
        if (p1.size()!=p2.size()) return p1.size()>p2.size();
        return p1>p2;
    });

    auto temps = s;
    sort(s.begin()+1,s.begin()+k+1,[&](auto& p1,auto& p2){
        return p1+p2>p2+p1;
    });

    vector<string> wait;
    {
        vector<pair<int,string>> temp;
        for (int i=1;i<=k;i++){
            int pos = s[i].find_first_not_of('0');
            if (pos!=-1){
                temp.emplace_back(i,s[i].substr(pos));
            }
        }

        sort(temp.begin(),temp.end(),[&](auto& p1,auto& p2){
            auto& [id1,s1] = p1;
            auto& [id2,s2] = p2;
            if (s[id1].size()-s1.size()!=s[id2].size()-s2.size()) return s[id1].size()-s1.size()<s[id2].size()-s2.size();
            return id1<id2;
        });

        if (temp.empty()) goto FLAG;
        auto& [id,t] = temp[0];
        string cur;
        cur += t;
        for (int i=1;i<=k;i++){
            if (i!=id){
                cur += s[i];
            }
        }
        wait.push_back(cur);
    }

    FLAG:

    {
        s = temps;
        sort(s.begin()+1,s.begin()+k,[&](auto& p1,auto& p2){
            return p1+p2>p2+p1;
        });
        vector<pair<int,string>> temp;
        for (int i=k+1;i<=n;i++){
            int pos = s[i].find_first_not_of('0');
            if (pos!=-1){
                temp.emplace_back(i,s[i].substr(pos));
            }
        }

        sort(temp.begin(),temp.end(),[&](auto& p1,auto& p2){
            if (p1.second.size()!=p2.second.size()) return p1.second.size()>p2.second.size();
            return p1.second>p2.second;
        });     

        if (temp.empty()) goto FLAG2;
        auto& [id,t] = temp[0];
        string cur;

        cur += t;
        for (int i=1;i<k;i++){
            cur += s[i];
        }
        wait.push_back(cur);
    }

    FLAG2:

    wait.push_back("0");
    sort(wait.begin(),wait.end(),[&](auto& p1,auto& p2){
        if (p1.size()!=p2.size()) return p1.size()>p2.size();
        return p1>p2;
    });

    cout << wait[0] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    