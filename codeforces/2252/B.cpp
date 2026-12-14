//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    string s;
    cin >> s;
    s = ' '+s;

    array<int,2> cnt = {0,0};
    vector<int> wait;

    int l = 1;
    while (l<=n){
        int r = l+1;
        while (r<=n && s[r]==s[l]){
            r++;
        }

        cnt[s[l]-'0'] += r-l-1;
        wait.push_back(s[l]-'0');
        l = r;
    }

    int take = min(cnt[0],cnt[1]);
    cnt[0] -= take;
    cnt[1] -= take;

    if (cnt[0]>=cnt[1]){
        int more = cnt[0]-cnt[1];
        int have = 0;
        if (wait.front()==1) have++;
        if (wait.size()>1 && wait.back()==1) have++;

        if (have+1>=more){
            cout << 2*take+max(0,more+more-1) << '\n';
        }
        else{
            cout << -1 << '\n';
        }
    }
    else{
        int more = cnt[1]-cnt[0];
        int have = 0;
        if (wait.front()==0) have++;
        if (wait.size()>1 && wait.back()==0) have++;

        if (have+1>=more){
            cout << 2*take+max(0,more+more-1) << '\n';
        }
        else{
            cout << -1 << '\n';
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
    