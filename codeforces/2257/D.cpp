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
    
    vector<ll> factorize(ll x){
        vector<ll> res;
        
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
    
    vector<pair<ll,int>> factorize_cnt(ll x){
        vector<pair<ll,int>> res;
        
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

sieve se(1e6);

void solve(){
    ll s;
    int q;
    cin >> s >> q;

    auto temp = se.factorize_cnt(s);
    vector<ll> fac{1};
    for (auto& [p,c]:temp){
        int sz = fac.size();
        ll cur = 1;
        for (int i=0;i<c;i++){
            cur *= p;
            for (int j=0;j<sz;j++){
                fac.push_back(fac[j]*cur);
            }
        }      
    }

    sort(fac.begin(),fac.end());
    int m = fac.size();
    vector<ll> pre(m);

    for (int i=0;i<m;i++){
        pre[i] = (i-1>=0?pre[i-1]:0)+(fac[i]-(i==0?0:fac[i-1]))*(s/fac[i]);
    }

    while (q--){
        ll x,y;
        cin >> x >> y;

        int p = upper_bound(fac.begin(),fac.end(),x)-fac.begin()-1;

        int l=0,r=p;
        while (l<=r){
            int mid = l+r >> 1;
            if (s/fac[mid]>=y){
                l = mid+1;
            }   
            else{
                r = mid-1;
            }
        }

        ll res = y*fac[r]+pre[p]-pre[r]+(x-fac[p])*(p+1<m?min(y,s/fac[p+1]):0);
        cout << res << '\n';       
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
    