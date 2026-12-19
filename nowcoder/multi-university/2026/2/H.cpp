//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int erase(int x,int k){
    int low = x&((1<<k)-1);
    int high = x>>k+1<<k;
    return high|low;
}

int insert(int x,int k,int bit){
    int low = x&((1<<k)-1);
    int high = x>>k<<k;
    return (high<<1)|(bit<<k)|low;
}

void solve(){
    int n,a,b;
    cin >> n >> a >> b;

    if ((__builtin_popcount(a)&1)!=(__builtin_popcount(b)&1)){
        cout << "NO" << '\n';
        return;
    }
    cout << "YES" << '\n';

    int k = __builtin_ctz(a^b);
    int s = erase(a,k);
    int t = erase(b,k);

    vector<int> res(1<<n-1);
    function<void(int,int,int,int,int)> dfs = [&](int mask,int s,int t,int l,int r){
        if (r==l+1){
            res[l] = s;
            res[r] = t;
            return;
        } 

        int mid = l+r >> 1;
        int c = __builtin_ctz((s^t)&mask);
        int nmask = mask^(1<<c);
        int j = __builtin_ctz(nmask);
        int x = s^(1<<j);
        int y = x^(1<<c);
        dfs(nmask,s,x,l,mid);
        dfs(nmask,y,t,mid+1,r);
    };
    dfs((1<<n-1)-1,s,t,0,(1<<n-1)-1);

    vector<int> res1(1<<n-1),res2(1<<n-1);
    for (int i=0;i<1<<n-1;i++){
        res1[i] = insert(res[i],k,(__builtin_popcount(res[i])&1)^1);        
    }
    for (int i=0;i<1<<n-1;i++){
        res2[i] = insert(res[i],k,(__builtin_popcount(res[i])&1));        
    }

    if (__builtin_popcount(a)&1){
        for (int i=1;i<(1<<n-1)-1;i+=2){
            cout << res1[i] << ' ' << res1[i+1] << '\n';
        }    
        for (int i=0;i<1<<n-1;i+=2){
            cout << res2[i] << ' ' << res2[i+1] << '\n';
        }
    }   
    else{
        for (int i=1;i<(1<<n-1)-1;i+=2){
            cout << res2[i] << ' ' << res2[i+1] << '\n';
        }    
        for (int i=0;i<1<<n-1;i+=2){
            cout << res1[i] << ' ' << res1[i+1] << '\n';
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
