    //author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int T = 1e4;
int m,m2;
int id[4][4][4];
int id2[4][4][4];
vector<array<int,3>> reff,reff2;
vector<vector<vector<double>>> dp;
vector<vector<double>> ctr;

const double eps = 1e-9;
const double INF = 9e18;

int sgn(double x){
    if (abs(x)<=eps) return 0;
    else if (x>eps) return 1;
    else return -1;
}

double dmin(double x,double y){
    return sgn(x-y)>=0?y:x;
}

double dmax(double x,double y){
    return sgn(x-y)>=0?x:y;
}

int score(int x,int y){
    if (x==y) return 1;
    else if ((x+1)%3==y) return 3;
    else return 0;
}

void init(){
    for (int x=0;x<=3;x++){
        for (int y=0;x+y<=3;y++){
            int z = 3-x-y;
            reff.push_back({x,y,z});
            id[x][y][z] = reff.size()-1;
        }
    }
    for (int x=0;x<=2;x++){
        for (int y=0;x+y<=2;y++){
            int z = 2-x-y;
            reff2.push_back({x,y,z});
            id2[x][y][z] = reff2.size()-1;
        }
    }
    m = reff.size();
    m2 = reff2.size();
    dp.assign(T+1,vector<vector<double>>(m,vector<double>(m)));
    ctr.assign(m2,vector<double>(m2));

    for (int t=1;t<=T;t++){
        for (int u=0;u<m2;u++){
            auto& stu1 = reff2[u];
            for (int v=0;v<m2;v++){
                auto& stu2 = reff2[v];
                ctr[u][v] = 0;

                for (int x=0;x<3;x++){
                    auto nstu1 = stu1;
                    nstu1[x]++;
                    int nu = id[nstu1[0]][nstu1[1]][nstu1[2]];
                    for (int y=0;y<3;y++){
                        auto nstu2 = stu2;
                        nstu2[y]++;
                        int nv = id[nstu2[0]][nstu2[1]][nstu2[2]];

                        ctr[u][v] += 1.0/9*dp[t-1][nu][nv];
                    }
                }
            }
        }

        for (int u=0;u<m;u++){
            auto& stu1 = reff[u];
            for (int v=0;v<m;v++){
                auto& stu2 = reff[v];
                double mx = -INF;
                for (int x=0;x<3;x++){
                    if (stu1[x]==0) continue;
                    auto nstu1 = stu1;
                    nstu1[x]--;
                    double minn = INF;
                    int nu = id2[nstu1[0]][nstu1[1]][nstu1[2]];
                    for (int y=0;y<3;y++){
                        if (stu2[y]==0) continue;
                        auto nstu2 = stu2;
                        nstu2[y]--;
                        int nv = id2[nstu2[0]][nstu2[1]][nstu2[2]];

                        double cur = score(x,y)+ctr[nu][nv];
                        minn = dmin(minn,cur);
                    }
                    mx = dmax(mx,minn);
                }
                dp[t][u][v] = mx;
            }
        }
    }
}

void solve(){
    int k;
    cin >> k;
    string s1,s2;
    cin >> s1 >> s2;
    array<int,3> stu1,stu2;
    stu1 = stu2 = {0,0,0};

    for (auto& ch:s1){
        if (ch=='R'){
            stu1[0]++;
        }
        else if (ch=='S'){
            stu1[1]++;
        }
        else{
            stu1[2]++;
        }
    }
    for (auto& ch:s2){
        if (ch=='R'){
            stu2[0]++;
        }
        else if (ch=='S'){
            stu2[1]++;
        }
        else{
            stu2[2]++;
        }
    }

    int u = id[stu1[0]][stu1[1]][stu1[2]];
    int v = id[stu2[0]][stu2[1]][stu2[2]];
    if (k<=T){
        cout << fixed << setprecision(12) << dp[k][u][v] << '\n';
    }
    else{
        double g = dp[T][u][v]-dp[T-1][u][v];
        double res = dp[T][u][v]+g*(k-T);
        cout << fixed << setprecision(12) << res << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    init();

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    