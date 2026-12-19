//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int x,y,z;
    cin >> x >> y >> z;

    vector<vector<string>> s(x+1,vector<string>(y+1));
    for (int i=1;i<=x;i++){
        for (int j=1;j<=y;j++){
            cin >> s[i][j];
            s[i][j] = ' '+s[i][j];
        }
    }

    auto id = [&](char ch,int i){
        if (ch=='R') return i;
        else if (ch=='G') return x+i;
        else return x+y+i;
    };

    auto ref = [&](int i)->pair<char,int>{
        char ch;
        int pos;
        if (i<=x){
            ch = 'R';
            pos = i;
        }
        else if (i<=x+y){
            ch = 'G';
            pos = i-x;
        }
        else{
            ch = 'B';
            pos = i-x-y;
        }

        return {ch,pos};
    };

    int N = x+y+z;
    set<int> st;
    for (int i=1;i<=N;i++){
        st.insert(i);
    }

    for (int i=1;i<=x;i++){
        for (int j=1;j<=y;j++){
            for (int k=1;k<=z;k++){
                int pos;
                char ch = s[i][j][k];
                if (ch=='R') pos = i;
                else if (ch=='G') pos = j;
                else pos = k;

                st.erase(id(ch,pos));
            }
        }
    }

    pair<char,int> f = ref(*st.begin());
    vector<vector<int>> adj(N+1);

    auto add = [&](vector<pair<char,int>>& vec){
        int i = id(vec[0].first,vec[0].second);
        int j = id(vec[1].first,vec[1].second);
        int k = id(vec[2].first,vec[2].second);
        adj[i].push_back(j);
        adj[j].push_back(k);
    };

    if (f.first=='R'){
        for (int j=1;j<=y;j++){
            for (int k=1;k<=z;k++){
                char ch = s[f.second][j][k];
                if (ch=='G'){
                    vector<pair<char,int>> vec;
                    vec.emplace_back('G',j);
                    vec.emplace_back('B',k);

                    for (int i=1;i<=x;i++){
                        char ch = s[i][j][k];
                        auto temp = vec;
                        pair<char,int> pr = {'R',i};

                        if (ch=='R'){
                            temp.insert(temp.begin()+1,pr);
                        }
                        else if (ch=='G'){
                            temp.insert(temp.begin(),pr);
                        }
                        else{
                            temp.push_back(pr);
                        }

                        add(temp);
                    }
                }
                else{
                    vector<pair<char,int>> vec;
                    vec.emplace_back('B',k);
                    vec.emplace_back('G',j);

                    for (int i=1;i<=x;i++){
                        char ch = s[i][j][k];
                        auto temp = vec;
                        pair<char,int> pr = {'R',i};

                        if (ch=='R'){
                            temp.insert(temp.begin()+1,pr);
                        }
                        else if (ch=='G'){
                            temp.push_back(pr);
                        }
                        else{
                            temp.insert(temp.begin(),pr);
                        }

                        add(temp);
                    }
                }
            }
        }
    }
    else if (f.first=='G'){
        for (int i=1;i<=x;i++){
            for (int k=1;k<=z;k++){
                char ch = s[i][f.second][k];
                if (ch=='R'){
                    vector<pair<char,int>> vec;
                    vec.emplace_back('R',i);  
                    vec.emplace_back('B',k);

                    for (int j=1;j<=y;j++){
                        char ch = s[i][j][k];
                        auto temp = vec;
                        pair<char,int> pr = {'G',j};
                        
                        if (ch=='R'){
                            temp.insert(temp.begin(),pr);
                        }
                        else if (ch=='G'){
                            temp.insert(temp.begin()+1,pr);
                        }
                        else{
                            temp.push_back(pr);
                        }

                        add(temp);
                    }  
                }
                else{
                    vector<pair<char,int>> vec;
                    vec.emplace_back('B',k);
                    vec.emplace_back('R',i);
                    
                    for (int j=1;j<=y;j++){
                        auto temp = vec;
                        pair<char,int> pr = {'G',j};
                        char ch = s[i][j][k];

                        if (ch=='R'){
                            temp.push_back(pr);
                        }
                        else if (ch=='G'){
                            temp.insert(temp.begin()+1,pr);
                        }
                        else{
                            temp.insert(temp.begin(),pr);
                        }

                        add(temp);
                    }
                }
            }
        }
    }
    else{
        for (int i=1;i<=x;i++){
            for (int j=1;j<=y;j++){
                char ch = s[i][j][f.second];
                if (ch=='R'){
                    vector<pair<char,int>> vec;
                    vec.emplace_back('R',i);
                    vec.emplace_back('G',j);

                    for (int k=1;k<=z;k++){
                        auto temp = vec;
                        pair<char,int> pr = {'B',k};
                        char ch = s[i][j][k];

                        if (ch=='R'){
                            temp.insert(temp.begin(),pr);
                        }
                        else if (ch=='G'){
                            temp.push_back(pr);
                        }
                        else{
                            temp.insert(temp.begin()+1,pr);
                        }

                        add(temp);
                    }
                }
                else{
                    vector<pair<char,int>> vec;
                    vec.emplace_back('G',j);
                    vec.emplace_back('R',i);

                    for (int k=1;k<=z;k++){
                        auto temp = vec;
                        pair<char,int> pr = {'B',k};
                        char ch = s[i][j][k];

                        if (ch=='R'){
                            temp.push_back(pr);
                        }
                        else if (ch=='G'){
                            temp.insert(temp.begin(),pr);
                        }
                        else{
                            temp.insert(temp.begin()+1,pr);
                        }
                        
                        add(temp);
                    }
                }
            }
        }
    }

    vector<int> topo;
    vector<int> ing(N+1);
    for (int i=1;i<=N;i++){
        for (auto& j:adj[i]){
            ing[j]++;
        }
    }

    queue<int> q;
    for (int i=1;i<=N;i++){
        if (ing[i]==0){
            q.push(i);
        }
    }

    while (!q.empty()){
        int u = q.front();
        q.pop();
        topo.push_back(u);

        for (auto& v:adj[u]){
            if (--ing[v]==0){
                q.push(v);
            }
        }
    }

    vector<int> rk(N+1);
    int tot = 1;
    for (auto& v:topo){
        rk[v] = tot++;
    }

    for (int i=1;i<=x;i++){
        cout << rk[i] << ' ';
    }
    cout << '\n';
    for (int i=1;i<=y;i++){
        cout << rk[i+x] << ' ';
    }
    cout << '\n';
    for (int i=1;i<=z;i++){
        cout << rk[i+x+y] << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
