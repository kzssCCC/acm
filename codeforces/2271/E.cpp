//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    auto check = [&](int c){
        int s = k+n+2*c-1;
        priority_queue<int> pq;

        for (int i=1;i<=n;i++){
            pq.push(a[i]);
        }

        int rem = c;
        while (!pq.empty()){
            int x = pq.top();
            pq.pop();

            if (x>s){
                if (rem==0){
                    return false;
                }

                rem--;
                pq.push((x+1)/2);
                pq.push((x+1)/2);
            }
            else{
                s--;
            }
        }

        return true;
    };

    int l=0,r=n;
    while (l<=r){
        int mid = l+r >> 1;
        if (check(mid)){
            r = mid-1;
        }
        else{
            l = mid+1;
        }
    }

    cout << n+2*l << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}