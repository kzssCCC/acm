//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;
vector<int> last(1<<18,-INF),first(1<<18,INF);

void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        pre[i] = pre[i-1]^a[i];
    }

    vector<int> left(n+1),right(n+1);
    stack<int> stk;

    for (int i=1;i<=n;i++){
        while (!stk.empty() && a[i]>=a[stk.top()]){
            stk.pop();
        }
        left[i] = stk.empty()?0:stk.top();
        stk.push(i);
    }

    while (!stk.empty()){
        stk.pop();
    }

    for (int i=n;i>=1;i--){
        while (!stk.empty() && a[i]>a[stk.top()]){
            stk.pop();
        }
        right[i] = stk.empty()?n+1:stk.top();
        stk.push(i);
    }

    vector<int> b(n+1);
    int res = 0;
    vector<int> wait;

    for (int k=17;k>=0;k--){
        res |= 1<<k;
        for (int i=0;i<=n;i++){
            b[i] = pre[i]&res;
        }

        bool ok = false;
        int j = 0;
        for (int i=1;i<=n && !ok;i++){
            if ((a[i]&res)!=res) continue;
            if (right[i]-i>i-left[i]) continue;

            while (j<=i-2){
                if (last[b[j]]==-INF){
                    wait.push_back(b[j]);
                }
                last[b[j]] = j;
                j++;
            }     

            for (int r=i;r<right[i];r++){
                int need = b[r]^res;
                if (last[need]>=left[i] || r>i && (b[r]^b[i-1])==res){
                    ok = true;
                    break;
                }
            }
        }

        for (auto& v:wait){
            last[v] = -INF;
        }
        wait.clear();
 
        j = n;
        for (int i=n;i>=1 && !ok;i--){
            if ((a[i]&res)!=res) continue;
            if (i-left[i]>=right[i]-i) continue;

            while (j>i){
                if (first[b[j]]==INF){
                    wait.push_back(b[j]);
                }
                first[b[j]] = j;
                j--;
            }    

            for (int l=left[i];l<i;l++){
                int need = b[l]^res;
                if (first[need]<right[i] || l<i-1 && (b[l]^b[i])==res){
                    ok = true;
                    break;
                }
            }
        }

        for (auto& v:wait){
            first[v] = INF;
        }
        wait.clear();

        if (!ok){
            res ^= 1<<k;
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    