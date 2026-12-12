//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
	int n;
	cin >> n;

	vector<int> C(n+1);
	for (int i=1;i<=n;i++){
		cin >> C[i];
	}

	vector<int> left(n+1),right(n+1);
	{
		int i = 1;
		while (i<=n){
			int j = i;
			while (j<=n && C[j]==C[i]){
				left[j] = i-1;
				j++;
			}
			i = j;
		}
	}	
	{
		int i = n;
		while (i>=1){
			int j = i;
			while (j>=1 && C[j]==C[i]){
				right[j] = i+1;
				j--;
			}
			i = j;
		}
	}

	for (int i=1;i<=n;i++){
		int dl = left[i]>=1?i-left[i]:inf;
		int dr = right[i]<=n?right[i]-i:inf;
		cout << min(dl,dr) << " \n"[i==n];
	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}