//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double INF = 1e30;

void solve(){
    int n,H,M;
    cin >> n >> H >> M;
    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    }
    vector<bool> spe(n+1,false);
    int k;
    cin >> k;
    for (int i=0;i<k;i++){
    	int x;
    	cin >> x;
    	spe[x] = true;
    }
    int t1,t2;
    cin >> t1 >> t2;

   	vector<vector<double>> dp(H+1,vector<double>(M+1));
   	for (int i=n;i>=1;i--){
   		vector<vector<double>> ndp(H+1,vector<double>(M+1,INF));
   		if (spe[i] && M && t1<t2){
   			vector<double> f(H+1);
   			for (int r=2;r<=H;r++){
   				f[r] = (1+p[i]/100.0*dp[r][M]+((100-p[i])/100.0)*t1)/(p[i]/100.0);
   			}
   			for (int r=2;r<=H;r++){
   				for (int h=r;h>=1;h--){
   					ndp[h][M] = min(ndp[h][M],f[r]+t1*(r-h));
   				}
   			}
   			for (int r=2;r<=H;r++){
   				double g = f[r];
   				for (int h=r+1;h<=H;h++){
   					g = 1+p[i]/100.0*dp[h][M]+((100-p[i])/100.0)*g;
   					ndp[h][M] = min(ndp[h][M],g);
   				}
   			}
   			for (int h=1;h<=H;h++){
   				for (int m=0;m<M;m++){
   					ndp[h][m] = ndp[h][M];
   				}
   			}
   		}
   		else{
   			for (int m=0;m<=M;m++){
   				for (int h=1;h<=H;h++){
   					if (h>=2) ndp[h][m] = 1+p[i]/100.0*dp[h][m]+(100-p[i])/100.0*ndp[h-1][m];
   					else{
   						if (t1<t2){
   							if (m>=1) ndp[1][m] = t1+ndp[2][m-1];
   							else ndp[1][0] = (t2+1+p[i]/100.0*dp[2][0])/(p[i]/100.0);
   						}
   						else{
   							ndp[1][m] = (t2+1+p[i]/100.0*dp[2][m])/(p[i]/100.0);
   						}
   					}
   				}
   			}
   		}
   		swap(dp,ndp);
   	}
   	cout << fixed << setprecision(12) << dp[H][M] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}