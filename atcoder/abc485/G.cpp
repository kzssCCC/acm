//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct SA{
	int n,K; const int inf = 2e9;
	vector<int> a,sa,rk,height,lg;
	vector<vector<int>> st;

	template<typename T>
	SA(int _n,const vector<T>& vec){
		n = _n;
		a = discretize(vec);
		build_sa();
		build_height();
		build_st();
	}

	template<typename T>
	vector<int> discretize(const vector<T>& vec){
		vector<T> uni(1);
		for (int i=1;i<=n;i++){
			uni.push_back(vec[i]);
		}

		sort(uni.begin()+1,uni.end());
		uni.erase(unique(uni.begin()+1,uni.end()),uni.end());
		int m = uni.size()-1;
		vector<int> a(n+1);

		for (int i=1;i<=n;i++){
			a[i] = lower_bound(uni.begin()+1,uni.end(),vec[i])-uni.begin();
		}

		return a;
	}

	void build_sa(){
		sa.resize(n+1);
		iota(sa.begin()+1,sa.end(),1);
		sort(sa.begin()+1,sa.end(),[&](int i,int j){
			return a[i]<a[j];
		});
		rk = a;

		vector<int> cnt(n+1),ord(n+1);
		for (int len=1;len<n;len<<=1){
			{
				int p = 1;
				for (int i=n-len+1;i<=n;i++){
					ord[p++] = i;
				}

				for (int i=1;i<=n;i++){
					if (sa[i]-len>=1) ord[p++] = sa[i]-len;
				}
			}

			fill(cnt.begin(),cnt.end(),0);
			for (int i=1;i<=n;i++){
				cnt[rk[i]]++;
			}

			for (int i=1;i<=n;i++){
				cnt[i] += cnt[i-1];
			}

			for (int i=n;i>=1;i--){
				sa[cnt[rk[ord[i]]]--] = ord[i];
			}

			vector<int> nrk(n+1);
			nrk[sa[1]] = 1;
			for (int i=2;i<=n;i++){
				pair<int,int> p1 = {rk[sa[i-1]],sa[i-1]+len<=n?rk[sa[i-1]+len]:-1};
				pair<int,int> p2 = {rk[sa[i]],sa[i]+len<=n?rk[sa[i]+len]:-1};
				nrk[sa[i]] = nrk[sa[i-1]]+(p1<p2);
			}
			swap(rk,nrk);
		}
	}

	void build_height(){
		height.assign(n+1,0);
		int h = 0;	
		for (int i=1;i<=n;i++){
			if (rk[i]==1) continue;
			int j = sa[rk[i]-1];
			while (i+h<=n && j+h<=n && a[i+h]==a[j+h]) h++;
			height[rk[i]] = h;
			h = max(0,h-1);
		}
	}

	void build_st(){
		lg.assign(n+1,0);
		for (int i=2;i<=n;i++){
			lg[i] = lg[i>>1]+1;
		}

		K = lg[n];
		st.assign(K+1,vector<int>(n+1,inf));
		for (int i=1;i<=n;i++){
			st[0][i] = height[i];
		}

		for (int k=1;k<=K;k++){
			int len = 1<<k;
			int half = len>>1;
			for (int i=1;i+len-1<=n;i++){
				st[k][i] = min(st[k-1][i],st[k-1][i+half]);			
			}
		}
	}

	int query(int l,int r){
		if (l>r) return inf;
		int len = r-l+1, k = lg[len];
		return min(st[k][l],st[k][r-(1<<k)+1]);
	}

	int lcp(int l,int r){
		if (l==r) return n-l+1;
		return query(min(rk[l],rk[r])+1,max(rk[l],rk[r]));
	}
};

const int inf = 2e9;

void solve(){
	int n;
	cin >> n;
	vector<int> a(n+1);
	for (int i=1;i<=n;i++){
		cin >> a[i];
	}	

	auto rev = [&](int x){
		return n+1-x;
	};

	auto b = a;
	reverse(b.begin()+1,b.end());
	SA g(n,a),rg(n,b);
	ll res = 0;
	for (int d=1;d<=n/2;d++){
		for (int k=d;k<=n;k+=d){
			int l1 = k-d, l2 = k-d, r1 = min(n-d,k+d-1)+1, r2 = min(n-d,k+d-1)+1;
			{
				int lim = k-d+1;
				int pos = min(k-1,n-d);
				if (pos>=lim){
					pos -= rg.lcp(rev(pos),rev(pos+d));
					if (pos>=lim){
						l2 = pos--;
						if (pos>=lim){
							pos -= rg.lcp(rev(pos),rev(pos+d));
							if (pos>=lim) l1 = pos;
						}
					}
				}	
			}
			{
				int lim = min(n-d,k+d-1);
				int pos = k;
				if (pos<=lim){
					pos += g.lcp(pos,pos+d);
					if (pos<=lim){
						r1 = pos++;
						if (pos<=lim){
							pos += g.lcp(pos,pos+d);
							if (pos<=lim) r2 = pos;
						}
					}
				}
			}

			if (l2!=k-d){
				int L = max({l1+1,l2-d+1,k-d+1});
				int R = min({l2,r1-d,k});
				res += max(0,R-L+1);
			}
			if (r1!=min(n-d,k+d-1)+1){
				int L = max({l2+1,r1-d+1,k-d+1});
				int R = min({r1,r2-d,k});
				res += max(0,R-L+1);
			}
		}
	}

	cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}