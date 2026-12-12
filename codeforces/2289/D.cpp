//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct fenwick{
    int n;
    vector<int> a;

    fenwick(int _n){
        n = _n;
        a.assign(n+1,0);
    }

    void update(int pos,int val){
        for (int i=pos;i<=n;i+=i&-i){
            a[i] += val;
        }
    }

    int query(int pos){
        int res = 0;
        for (int i=pos;i>=1;i-=i&-i){
            res += a[i];
        }
        return res;
    }

    int query_range(int l,int r){
        if (l>r) return 0;
        return query(r)-query(l-1);
    }
};

void solve(){
    int n;
    cin >> n;

    vector<ll> a(n+1),pre(n+1),uni{0};
    for (int i=1;i<=n;i++){
        cin >> a[i];
        pre[i] = pre[i-1]+a[i];
        uni.push_back(pre[i]);
    }

    if (*min_element(pre.begin()+1,pre.end())<0){
        cout << -1 << '\n';
        return;
    }

    sort(uni.begin()+1,uni.end());
    uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
    int m = uni.size()-1;

    for (int i=1;i<=n;i++){
        pre[i] = lower_bound(uni.begin()+1,uni.end(),pre[i])-uni.begin();
    }

    fenwick fw(m);
    ll res = 0;

    for (int i=1;i<=n;i++){
        res += fw.query_range(pre[i]+1,m);
        fw.update(pre[i],1);
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}