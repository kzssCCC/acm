#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

const vector<pair<int,int>> dir = {{-1,0},{0,1},{1,0},{0,-1}};

void solve() {
    int n,m;
    cin >> n >> m;

    vector<vector<int>> a(n+1,vector<int>(m+1));
    vector<pair<int,int>> wait;
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            cin >> a[i][j];
            wait.emplace_back(i,j);
        }
    }

    sort(wait.begin(),wait.end(),[&](auto& p1,auto& p2){
        return a[p1.first][p1.second]>a[p2.first][p2.second]; 
    });

    auto pd = [&](int x,int y){
        return x>=1 && x<=n && y>=1 && y<=m;
    };

    vector<vector<bool>> stu(n+1,vector<bool>(m+1));
    for (auto& [x,y]:wait){
        int lose=0,win=0;
        for (auto& [dx,dy]:dir){
            int nx = x+dx;
            int ny = y+dy;
            if (pd(nx,ny) && a[nx][ny]>a[x][y]){
                if (stu[nx][ny]){
                    win++;
                }
                else{
                    lose++;
                }
            }
            if (lose){
                stu[x][y] = true;
            }
            else{
                stu[x][y] = false;
            }
        }
    }

    int q;
    cin >> q;
    while (q--){
        int x,y;
        cin >> x >> y;
        if (stu[x][y]){
            cout << "First" << '\n';
        }
        else{
            cout << "Second" << '\n';
        }
    }
}

signed main() {
    ios::sync_with_stdio(true);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt