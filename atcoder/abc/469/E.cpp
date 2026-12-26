//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const double eps = 1e-9;

int sgn(double x){
    if (abs(x)<=eps) return 0;
    else if (x>eps) return 1;
    else return -1;
}

void solve(){
    int n,k;
    cin >> n >> k;

    string s;
    cin >> s;
    s = ' '+s;

    vector<int> p{0};
    for (int i=1;i<=n;i++){
        if (s[i]=='o'){
            p.push_back(i);
        }
    }  

    int m = p.size()-1;
    vector<double> pre(m+1,-9e18);

    auto check = [&](double ans){
        for (int i=1;i<=m;i++){
            pre[i] = max(pre[i-1],ans*p[i]-i);
        }

        for (int i=1;i<=m;i++){
            if (i-k+1>=1 && sgn(pre[i-k+1]-(ans*p[i]-i+ans-1))>=0){
                return true;
            }
        }

        return false;
    };

    double l=0,r=1;
    while (sgn(r-l)>0){
        double mid = (l+r)/2.0;
        if (check(mid)){
            l = mid;
        }
        else{
            r = mid;
        }
    } 

    cout << fixed << setprecision(12) << r << '\n'; 
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    