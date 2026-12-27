//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double eps = 1e-6;
int sgn(double x){
	if (abs(x)<=1e-12) return 0;
	else if (x>0) return 1;
	else return -1;
}

void solve(){
    int n;
    cin >> n;
    array<vector<int>,3> w;
    array<int,3> b;
    for (int op=1;op<=2;op++){
    	w[op].assign(n,0);
    	for (int i=0;i<n;i++){
    		cin >> w[op][i];
    	}
    	cin >> b[op];
    }
    if (count(w[1].begin(),w[1].end(),0)==n){
    	swap(w[1],w[2]);
    	swap(b[1],b[2]);
    }
    if (count(w[1].begin(),w[1].end(),0)==n){
    	if (b[1]*b[2]>=0) cout << "No\n";
    	else{
    		for (int i=0;i<n;i++){
    			cout << 0 << " \n"[i==n-1];
    		}
    	}
    	return;
    }
    int p = 0;
    while (p<n && w[1][p]==0) p++;
    if (w[1][p]*b[2]!=w[2][p]*b[1]){
    	double h = w[1][p]*b[2]-w[2][p]*b[1];
    	double g1 = -eps*sgn(h*1.0/w[1][p]);
    	double x = (g1-b[1])*1.0/w[1][p];
    	for (int i=0;i<n;i++){
    		if (i==p) cout << fixed << setprecision(10) << x << " \n"[i==n-1];
    		else cout << 0 << " \n"[i==n-1]; 
    	}
    }
    else{
    	int j = 0;
    	while (j<n && (j==p || w[1][p]*w[2][j]==w[2][p]*w[1][j])) j++;
    	if (j>=n){
    		if (w[1][p]*w[2][p]>=0) cout << "No\n";
    		else{
    			for (int i=0;i<n;i++){
    				cout << (i==p && b[1]==0) << " \n"[i==n-1];
    			}
    		}
    		return;
    	}
    	double h = w[1][p]*w[2][j]-w[2][p]*w[1][j];
    	double g1 = -eps*sgn(h*1.0/w[1][p]);
    	double x = (g1-b[1]-w[1][j])*1.0/w[1][p];
    	for (int i=0;i<n;i++){
    		if (i==p) cout << fixed << setprecision(10) << x << " \n"[i==n-1];
    		else if (i==j) cout << 1 << " \n"[i==n-1];
    		else cout << 0 << " \n"[i==n-1]; 
    	}
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}