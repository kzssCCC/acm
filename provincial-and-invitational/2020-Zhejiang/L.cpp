//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937_64 rng(random_device{}());

ll rnd(ll l,ll r){
	uniform_int_distribution<ll> dist(l,r);
	return dist(rng);
}

struct Sieve{
	int n;
	vector<bool> f;
	vector<int> prime;
	vector<vector<pair<int,int>>> factors;

	Sieve(int _n){
		n = _n;
		f.assign(n+1,true);
		factors.assign(n+1,{});
		f[0] = f[1] = false;
		for (int i=2;i<=n;i++){
			if (f[i]) prime.push_back(i);
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;
				if (i%v==0) break;
			}
		}
		for (int i=2;i<=n;i++){
			factors[i] = factorize(i);
		}
	}

	vector<pair<int,int>> factorize(ll x){
		vector<pair<int,int>> res;
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				int cnt = 0;
				while (x%v==0){
					cnt++;
					x /= v;
				}
				res.push_back({v,cnt});
			}
		}
		if (x>1) res.push_back({x,1});
		return res;
	}
};

Sieve se(1e6);

int cmp(int x1,int x2,int x3,int x4){
	int i1 = 0, i2 = 0, i3 = 0, i4 = 0;
	if ((ll)x1*x2==(ll)x3*x4) return 0;
	auto& vec1 = se.factors[x1];
	auto& vec2 = se.factors[x2];
	auto& vec3 = se.factors[x3];
	auto& vec4 = se.factors[x4];
	while (i1<vec1.size() || i2<vec2.size() || i3<vec3.size() || i4<vec4.size()){
		if (i1==vec1.size() && i2==vec2.size()){
			return -1;
		}
		if (i3==vec3.size() && i4==vec4.size()){
			return 1;
		}
		int p1,c1,p2,c2,b1,b2;
		if (i1<vec1.size() && i2<vec2.size() && vec1[i1].first==vec2[i2].first){
			p1 = vec1[i1].first;
			c1 = vec1[i1].second+vec2[i2].second;
			b1 = 3;
		}
		else if (i2==vec2.size() || i1!=vec1.size() && vec1[i1].first<vec2[i2].first){
			p1 = vec1[i1].first;
			c1 = vec1[i1].second;
			b1 = 1;
		}
		else{
			p1 = vec2[i2].first;
			c1 = vec2[i2].second;
			b1 = 2;
		}
		if (i3<vec3.size() && i4<vec4.size() && vec3[i3].first==vec4[i4].first){
			p2 = vec3[i3].first;
			c2 = vec3[i3].second+vec4[i4].second;
			b2 = 3;
		}
		else if (i4==vec4.size() || i3!=vec3.size() && vec3[i3].first<vec4[i4].first){
			p2 = vec3[i3].first;
			c2 = vec3[i3].second;
			b2 = 1;
		}
		else{
			p2 = vec4[i4].first;
			c2 = vec4[i4].second;
			b2 = 2;
		}
		if (p1<p2) return 1;
		else if (p1>p2) return -1;
		if (c1<c2) return -1;
		else if (c1>c2) return 1;
		if (b1==1) i1++;
		else if (b1==2) i2++;
		else i1++, i2++;
		if (b2==1) i3++;
		else if (b2==2) i4++;
		else i3++, i4++;
	}
	return 0;
}

bool cmparr(const vector<pair<int,int>>& vec1,const vector<pair<int,int>>& vec2){
	int i = 0, j = 0;
	while (i<vec1.size() || j<vec2.size()){
		if (i==vec1.size()) return true;
		if (j==vec2.size()) return false;
		if (vec1[i].first!=vec2[j].first){
			return vec1[i].first>vec2[j].first;
		}
		else{
			if (vec1[i].second!=vec2[j].second){
				return vec1[i].second<vec2[j].second;
			}
		}
		i++, j++;
	}
	return false;
}

bool cmpint(int x,int y){
	if (x==y) return false;
	auto& vec1 = se.factors[x];
	auto& vec2 = se.factors[y];
	return cmparr(vec1,vec2);	
}

void solve(){
    int n,m; ll k;
    cin >> n >> m >> k;
   	vector<ll> a(n+1),b(m+1);
   	for (int i=1;i<=n;i++){
   		cin >> a[i];
   	}
   	for (int i=1;i<=m;i++){
   		cin >> b[i];
   	}
   	sort(a.begin()+1,a.end(),cmpint);
   	sort(b.begin()+1,b.end(),cmpint);
   	vector<int> L(n+1,1),R(n+1,m);

   	auto cal = [&](ll X,int x,int y,int op){
   		ll res = 0;
   		int j = m;
   		for (int i=1;i<=n;i++){
   			while (j>=1 && (op==0 && cmp(a[i],b[j],x,y)>=0 || op==1 && cmp(a[i],b[j],x,y)>0)) j--;
   			res += j;
   		}
   		return res;
   	};

   	while (1){
   		ll total = 0;
   		for (int i=1;i<=n;i++){
   			total += R[i]-L[i]+1;
   		}
   		assert(total>0);
   		ll t = rnd(1,total);
   		ll X; int x,y;
   		vector<pair<int,int>> facX;
   		for (int i=1;i<=n;i++){
   			if (t<=R[i]-L[i]+1){
   				assert(L[i]+t-1<=R[i]);
   				X = a[i]*b[L[i]+t-1];
   				x = a[i], y = b[L[i]+t-1];
   				break;
   			}
   			t -= R[i]-L[i]+1;
   		}
   		ll c0 = cal(X,x,y,0);
   		ll c1 = cal(X,x,y,1);
   		if (c0>=k){
   			int j = m;
   			for (int i=1;i<=n;i++){
   				j = min(j,R[i]);
   				//cmparr(facX,Merge(se.factors[a[i]],se.factors[b[j]]))
   				while (j>=L[i] && (X==a[i]*b[j] || cmp(x,y,a[i],b[j])<0)) j--;
   				R[i] = j;
   			}
   		}
   		else if (c1<k){
   			int j = m;
   			for (int i=1;i<=n;i++){
   				j = min(j,R[i]);
   				//cmparr(facX,Merge(se.factors[a[i]],se.factors[b[j]]))
   				while (j>=L[i] && cmp(x,y,a[i],b[j])<0) j--;
   				L[i] = j+1;
   			}
   		}
   		else{
   			cout << X << "\n";
   			return;
   		}
   	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}