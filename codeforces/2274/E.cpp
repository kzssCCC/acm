//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
    int n;
    vector<vector<ll>> vec;

    fenwick(int _n){
        n = _n;
        vec.assign(n+1,vector<ll>(n+1));
    }

    void update(int x,int y,int val){
        for (int i=x;i<=n;i+=i&-i){
            for (int j=y;j<=n;j+=j&-j){
                vec[i][j] += val;
            }
        }
    }

    ll query(int x,int y){
        ll res = 0;
        for (int i=x;i>=1;i-=i&-i){
            for (int j=y;j>=1;j-=j&-j){
                res += vec[i][j];
            }
        }
        return res;
    }

    ll query_range(int x1,int y1,int x2,int y2){
        return query(x2,y2)-query(x2,y1-1)-query(x1-1,y2)+query(x1-1,y1-1);
    }
};


void solve(){
    int n,q;
    cin >> n >> q;

    vector<vector<int>> a(n+1,vector<int>(n+1)),b(n+1,vector<int>(n+1)),D(n+1,vector<int>(n+1));
    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++){
            cin >> a[i][j];
        }
    }

    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++){
            cin >> b[i][j];
            D[i][j] = a[i][j]-b[i][j];
        }
    }

    vector<vector<int>> P(n+2,vector<int>(n+2));
    fenwick fw(n+1);

    for (int i=2;i<=n;i++){
        for (int j=2;j<=n;j++){
            P[i][j] = D[i][j]+D[i-1][j-1]-D[i-1][j]-D[i][j-1];
            fw.update(i,j,P[i][j]==0?0:1);
        }
    } 

    auto update = [&](int x,int y,int val){
        if (P[x][y]!=0) fw.update(x,y,-1);
        P[x][y] += val;
        if (P[x][y]!=0) fw.update(x,y,1);
    };

    while (q--){
        char op;
        int r1,c1,r2,c2;
        cin >> op >> r1 >> c1 >> r2 >> c2;

        if (op=='U'){
            int x;
            cin >> x;

            update(r1,c1,x);
            update(r2+1,c1,-x);
            update(r1,c2+1,-x);
            update(r2+1,c2+1,x);
        }
        else{
            if (r1==r2 || c1==c2 || fw.query_range(r1+1,c1+1,r2,c2)==0){
                cout << "Yes" << '\n';
            }
            else{
                cout << "No" << '\n';
            }
        }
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
    