#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const vector<pair<int,int>> dir = {{0,1},{1,1},{1,0},{1,-1}};

void solve(){
    int n,k;
    cin >> n >> k;

    vector<string> s(n+1);
    vector<pair<int,int>> vec;

    for (int i=1;i<=n;i++){
        cin >> s[i];
        s[i] = ' '+s[i];
        for (int j=1;j<=n;j++){
            if (s[i][j]=='.'){
                vec.emplace_back(i,j);
            }
        }
    }
    int len = vec.size();

    auto valid = [&](int x,int y){
        return x>=1 && x<=n && y>=1 && y<=n;
    };

    auto check = [&](int x,int y){
        for (auto& [dx,dy]:dir){
            int cnt = 1;
            for (int d=1;d<=4;d++){
                int nx = x+dx*d;
                int ny = y+dy*d;
                if (valid(nx,ny) && s[nx][ny]==s[x][y]) cnt++;
                else break;
            }
            for (int d=-1;d>=-4;d--){
                int nx = x+dx*d;
                int ny = y+dy*d;
                if (valid(nx,ny) && s[nx][ny]==s[x][y]) cnt++;
                else break;
            }
            if (cnt>=5) return true;
        }
        return false;
    };
    
    vector<bool> vis(len,false);

    function<bool(int,int)> dfs = [&](int op,int cnt){
        if (cnt>=k) return false;
        bool ok = op?false:true;
        bool move = false;

        for (int i=0;i<len;i++){
            if (vis[i]) continue;
            auto& [x,y] = vec[i];
            vis[i] = true;
            move = true;

            if (op){
                s[x][y] = 'B';
                if (check(x,y) || dfs(op^1,cnt+1)) ok = true;
                s[x][y] = '.';
            }
            else{
                s[x][y] = 'W';
                if (check(x,y) || !dfs(op^1,cnt)) ok = false;
                s[x][y] = '.';
            }

            vis[i] = false;
            if (op && ok || op==0 && !ok) break;
        }
        return move && ok;
    };

    if (dfs(1,0)){
        cout << "YES" << '\n';
    }
    else{
        cout << "NO" << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}