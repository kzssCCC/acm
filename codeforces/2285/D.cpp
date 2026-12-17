//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template<int MOD>
struct modint {
    int val;
    
    modint() : val(0) {}
    modint(long long v) {
        val = v % MOD;
        if (val < 0) val += MOD;
    }
    
    modint& operator++() { val = (val + 1 == MOD ? 0 : val + 1); return *this; }
    modint& operator--() { val = (val == 0 ? MOD - 1 : val - 1); return *this; }
    modint operator++(int) { modint res = *this; ++*this; return res; }
    modint operator--(int) { modint res = *this; --*this; return res; }
    
    modint& operator+=(const modint& o) { val += o.val; if (val >= MOD) val -= MOD; return *this; }
    modint& operator-=(const modint& o) { val -= o.val; if (val < 0) val += MOD; return *this; }
    modint& operator*=(const modint& o) { val = 1LL * val * o.val % MOD; return *this; }
    modint& operator/=(const modint& o) { return *this *= o.inv(); }
    
    friend modint operator+(modint a, const modint& b) { return a += b; }
    friend modint operator-(modint a, const modint& b) { return a -= b; }
    friend modint operator*(modint a, const modint& b) { return a *= b; }
    friend modint operator/(modint a, const modint& b) { return a /= b; }

    friend bool operator==(const modint& a, const modint& b) { return a.val == b.val; }
    friend bool operator!=(const modint& a, const modint& b) { return a.val != b.val; }
    modint operator-() const { modint res = *this; res.val = (res.val == 0 ? 0 : MOD - res.val); return res;};
    modint operator+() const { return *this; };
    
    modint qpow(long long p) const {
        modint res = 1, a = *this;
        while (p > 0) {
            if (p & 1) res *= a;
            a *= a;
            p >>= 1;
        }
        return res;
    }

    modint inv() const {
        return qpow(MOD - 2);
    }
    
    friend std::ostream& operator<<(std::ostream& os, const modint& m) { return os << m.val; }
    friend std::istream& operator>>(std::istream& is, modint& m) { long long v; is >> v; m = modint(v); return is; }
};
const int MOD = 1e9+7;
using Z = modint<MOD>;

template<class Mint>
struct binom{
    int n;
    vector<Mint> fac,ifac;

    binom(int _n){
        n = _n;
        fac.assign(n+1,0);
        ifac.assign(n+1,0);
        
        fac[0] = 1;
        for (int i=1;i<=n;i++){
            fac[i] = fac[i-1]*i;
        }       
        ifac[n] = fac[n].inv();
        for (int i=n-1;i>=0;i--){
            ifac[i] = ifac[i+1]*(i+1);
        }
    }

    Mint C(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[b]*ifac[a-b];
    }

    Mint A(int a,int b){
        if (a<0 || a>n || b<0 || b>n || a<b) return 0;
        return fac[a]*ifac[a-b];
    }
};

struct Q{
	int i,v,id; Z ans;
	Q(int i=0,int v=0,int id=0,Z ans=0):i(i),v(v),id(id),ans(ans){}
};

binom<Z> bn(2e5+5);

void solve(){
    int n,m,q;
    cin >> n >> m >> q;
    vector<ll> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = pre[i-1]+a[i];
    }
   	vector<int> idx;
   	for (int i=1;i<n;i++){
   		if (pre[i]+pre[n-i]==pre[n]) idx.push_back(i);	
   	}

   	vector<Q> que(q+1);
   	for (int t=1;t<=q;t++){
   		int i,x;
   		cin >> i >> x;
   		que[t] = {i,x,t};
   	}
   	sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
   		return p1.i<p2.i;
   	});

   	int lim = 1;
   	while (lim<=q && que[lim].i<=n-que[lim].i) lim++;
   	{
   		int l = 1, r = n-1;
   		map<ll,int> mp;
   		for (int i=1;i<=n-1;i++){
   			mp[pre[i]+pre[n-i]-pre[n]]++;
   		}
   		for (int t=1;t<lim;t++){
   			int j = que[t].i;
   			while (l<j){
   				auto it = mp.find(pre[l]+pre[n-l]-pre[n]);
   				assert(it!=mp.end());
   				it->second--;
   				if (it->second==0) mp.erase(it);
   				l++;
   			}
   			while (r>n-j){
   				auto it = mp.find(pre[r]+pre[n-r]-pre[n]);
   				assert(it!=mp.end());
   				it->second--;
   				if (it->second==0) mp.erase(it);
   				r--;
   			}
   			int cur = 0;
   			cur += lower_bound(idx.begin(),idx.end(),j)-idx.begin();
   			cur += idx.end()-upper_bound(idx.begin(),idx.end(),n-j);
   			auto it = mp.find(-que[t].v);
   			if (it!=mp.end()) cur += it->second;
   			que[t].ans = bn.C(cur,m-1);
   		}
   	}
   	if (lim<=q){
   		map<ll,int> mp;
   		int l = que[lim].i-1, r = que[lim].i;
   		for (int t=lim;t<=q;t++){
   			int j = que[t].i;
   			while (l>n-j){
   				mp[pre[l]+pre[n-l]-pre[n]]++;
   				l--;
   			}
   			while (r<j){
   				mp[pre[r]+pre[n-r]-pre[n]]++;
   				r++;
   			}
   			int cur = 0;
   			cur += upper_bound(idx.begin(),idx.end(),n-j)-idx.begin();
   			cur += idx.end()-lower_bound(idx.begin(),idx.end(),j);
   			auto it = mp.find(que[t].v);
   			if (it!=mp.end()) cur += it->second;
   			que[t].ans = bn.C(cur,m-1);
   		}
   	}
   	sort(que.begin()+1,que.end(),[&](auto& p1,auto& p2){
   		return p1.id<p2.id;
   	});
   	for (int t=1;t<=q;t++){
   		cout << que[t].ans << "\n";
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