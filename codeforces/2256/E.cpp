//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int inv(int p,int m){
    int x,y;
    function<void(int,int)> exgcd = [&](int a,int b){
        if (b==0){
            x = 1;
            y = 0;
            return;
        }

        exgcd(b,a%b);
        int nx = y;
        int ny = x-a/b*y;
        x = nx;
        y = ny; 
    };
    exgcd(p,m);
    return (x%m+m)%m;
};


void solve1(){
    int n;
    cin >> n;

    int r=0,c=0,w=0;

    auto ck = [&](int x){
        return (x%n+n)%n;
    };

    vector<string> s(n);
    for (int i=0;i<n;i++){
        cin >> s[i];
        for (int j=0;j<n;j++){
            if (s[i][j]=='#'){
                r = ck(r+i);
                c = ck(c+j);
                w++;
            }
        }
    }

    int x,y;
    cin >> x >> y;
    x--,y--;

    int diffx = ck(x*w-r); 
    int diffy = ck(y*w-c);

    if (diffx==0 && diffy==0){
        cout << 1 << ' ' << 1 << ' ' << 1 << ' ' << 1 << endl;
        return;
    }

    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            if (s[i][j]=='#' && s[ck(i+diffx)][ck(j+diffy)]=='.'){
                cout << i+1 << ' ' << j+1 << ' ' << ck(i+diffx)+1 << ' ' << ck(j+diffy)+1 << endl;
                return;
            }
        }
    } 
}

void solve2(){
    int n;
    cin >> n;

    vector<string> s(n);
    int r=0,c=0,w=0;
    for (int i=0;i<n;i++){
        cin >> s[i];
        for (int j=0;j<n;j++){
            if (s[i][j]=='#'){
                r = (r+i)%n;
                c = (c+j)%n;
                w++;
            }
        }
    }

    r = r*inv(w,n)%n;
    c = c*inv(w,n)%n;
    cout << r+1 << ' ' << c+1 << endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string op;
    cin >> op;

    int t = 1;
    cin >> t;
    while (t--){
        if (op=="first") solve1();
        else solve2();
    }

    return 0;
}
    