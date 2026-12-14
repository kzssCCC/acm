//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class sieve{
public:
    int n;
    vector<int> prime;
    vector<bool> f;
    vector<int> phi;
    vector<int> mu;
    
    sieve(int _n){
        n = _n;

        phi = vector<int>(n+1);
        phi[1] = 1;

        mu = vector<int>(n+1);
        mu[1] = 1;

        f = vector<bool>(n+1,true);
        f[0] = f[1] = false;
        
        for (int i=2;i<=n;i++){
            if (f[i]){
                prime.push_back(i);
                phi[i] = i-1;
                mu[i] = -1;
            }
            
            for (auto& v:prime){
                if ((ll)v*i>n) break;
                f[v*i] = false;

                if (i%v==0){
                    phi[v*i] = phi[i]*v;
                    mu[v*i] = 0;
                    break;
                }

                phi[v*i] = phi[i]*phi[v];
                mu[v*i] = mu[v]*mu[i];
            }
        }
    }
    
    vector<int> factorize(int x){
        vector<int> res;
        
        for (auto& v:prime){
            if ((ll)v*v>x) break;
            if (x%v==0){
                res.push_back(v);
                while (x%v==0) x/=v;
            }
        }
        if (x>1) res.push_back(x);
        
        return res;
    }
    
    vector<pair<int,int>> factorize_cnt(ll x){
        vector<pair<int,int>> res;
        
        for (auto& v:prime){
            if ((ll)v*v>x) break;
            if (x%v==0){
                pair<int,int> pr{v,0};
                while (x%v==0){
                    pr.second++;
                    x/=v;
                }
                res.push_back(pr);
            }
        }
        if (x>1) res.emplace_back(x,1);
        return res;
    }
};

sieve se(3e5);

void solve(){
    int n,x;
    cin >> n >> x;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    auto vec = se.factorize(x);
    ll mx = 0;

    for (auto& v:vec){
        ll cur = 0;
        for (int i=1;i<=n;i++){
            if (a[i]%v==0){
                cur += a[i];
            }
        }
        mx = max(mx,cur);
    }
    cout << mx << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    