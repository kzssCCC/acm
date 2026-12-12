//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> b[i];
    }

    int x = 1, y = n;
    while (x<=n && a[x]==b[x]) x++;
    while (y>=1 && a[y]==b[y]) y--;
    if (x>y){
    	cout << "Yes\n";
    	return;
    }

   	auto check1 = [&](vector<int> a){
   		int temp = a[x];
   		for (int i=x;i<y;i++){
   			a[i] = a[i+1];
   		}
   		a[y] = temp;
   		return a==b;
   	};

   	auto check2 = [&](vector<int> a){
   		int temp = a[y];
   		for (int i=y;i>x;i--){
   			a[i] = a[i-1];
   		}
   		a[x] = temp;
   		return a==b;
   	};

   	if (check1(a) || check2(a)) cout << "Yes\n";
   	else cout << "No\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}