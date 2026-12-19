//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct info{
    ll xl,xr,yl,yr,LT,LB,RT,RB;
    info(ll xl,ll xr,ll yl,ll yr,ll LT,ll LB,ll RT,ll RB):xl(xl),xr(xr),yl(yl),yr(yr),LT(LT),LB(LB),RT(RT),RB(RB){}
};

void solve(){
    int n;
    cin >> n;

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }    

    stack<info> stk;
    for (int i=1;i<=n;i++){
        info cur(i,i,p[i],p[i],0,0,0,0);
        while (!stk.empty()){
            auto top = stk.top();
            if (top.xr+1==cur.xl && top.yr+1==cur.yl){
                ll nLT = top.LT;
                ll nLB = max({top.LB+cur.xr-cur.xl+1,top.RB+top.yr-top.yl+cur.xr-cur.xl+1,cur.LT+cur.xr-cur.xl+top.yr-top.yl+1,cur.LB+top.yr-top.yl+1});
                ll nRT = max({top.RT+cur.yr-cur.yl+1,top.RB+top.xr-top.xl+cur.yr-cur.yl+1,cur.LT+cur.yr-cur.yl+top.xr-top.xl+1,cur.RT+top.xr-top.xl+1});
                ll nRB = cur.RB;
                info ncur(top.xl,cur.xr,top.yl,cur.yr,nLT,nLB,nRT,nRB);
                stk.pop();
                cur = ncur;
            }
            else if (top.xr+1==cur.xl && top.yl-1==cur.yr){
                ll nLT = max({top.LT+cur.yr-cur.yl+1,top.LB+top.xr-top.xl+cur.yr-cur.yl+1,cur.RT+cur.yr-cur.yl+top.xr-top.xl+1,cur.LT+top.xr-top.xl+1});
                ll nLB = cur.LB;
                ll nRT = top.RT;
                ll nRB = max({cur.RB+top.yr-top.yl+1,cur.RT+cur.xr-cur.xl+top.yr-top.yl+1,top.LB+top.yr-top.yl+cur.xr-cur.xl+1,top.RB+cur.xr-cur.xl+1});
                info ncur(top.xl,cur.xr,cur.yl,top.yr,nLT,nLB,nRT,nRB);
                stk.pop();
                cur = ncur;
            }
            else break;
        }
        stk.push(cur);
    }

    int sz = 0;
    ll res = 0;
    while (!stk.empty()){
        auto top = stk.top();
        stk.pop();
        sz++;
        res = max({top.LT,top.LB,top.RT,top.RB});
    }

    if (sz==1){
        cout << res << '\n';
    }
    else{
        cout << -1 << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
