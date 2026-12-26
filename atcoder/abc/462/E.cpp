//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    ll a,b,x,y;
    cin >> a >> b >> x >> y;
    x=abs(x),y=abs(y);

    if (a==b){
        cout << (x+y)*a << '\n';
        return;
    }

    ll step = min(x,y);
    ll res = 2*step*min(a,b);
    x -= step;
    y -= step;

    if (x==0 && y==0){
        cout << res << '\n';
        return;
    }

    int angle1 = a<b?0:1;
    int angle2 = x>0?0:1;
    if (angle1==angle2){
        res += min(a,b);
        if (x>0) x--;
        else y--;
    }

    ll rem = max(x,y);
    if (4*min(a,b)<max(a,b)+min(a,b)){
        res += rem/2*4*min(a,b);
        rem &= 1;
    }
    else{
        res += rem/2*(min(a,b)+max(a,b));
        rem &= 1;
    }
    if (rem&1){
        res += min(3*min(a,b),max(a,b));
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
    