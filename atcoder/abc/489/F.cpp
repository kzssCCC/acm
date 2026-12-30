//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;
const ll MOD = 2e18;

struct info{
	int p; ll len;
	array<ll,6> a;
	info(int p=0,ll len=0,array<ll,6> a={}):p(p),len(len),a(a){}
};

void solve(){
   	string s; int k; ll w;
   	cin >> s >> k >> w;
   	if (k==0){
   		cout << 1 << '\n';
   		return;
   	}
   	vector<info> vec(k+1);
   	vec[0] = {0,1,{1,0,0,0,0,0}};
   	auto ck = [&](int x){
   		return (x%6+6)%6;
   	};
   	for (int i=1;i<=k;i++){
   		auto& p = vec[i].p;
   		auto& len = vec[i].len;
   		auto& a = vec[i].a;
   		a = {0,0,0,0,0,0};
   		for (auto& ch:s){
   			if (ch=='L'){
   				p = ck(p+1);
   				len++;
   				len = min(len,MOD);
   			}
   			else if (ch=='R'){
   				p = ck(p-1);
   				len++;
   				len = min(len,MOD);
   			}
   			else{
   				for (int j=0;j<6;j++){
   					a[ck(p+j)] += vec[i-1].a[j];
   					a[ck(p+j)] = min(a[ck(p+j)],MOD);
   				}
   				len += vec[i-1].len;
   				len = min(len,MOD);
   				p = ck(p+vec[i-1].p);
   			}
   		}
   	}
   	for (int i=0;i<=6;i++){
   		assert(*min_element(vec[i].a.begin(),vec[i].a.end())>=0);
   	}
   	assert(vec[k].len>=w);
   	function<array<ll,6>(int,ll)> dfs = [&](int layer,ll rem){
   		array<ll,6> a = {0,0,0,0,0,0};
   		assert(layer>0);
   		int p = 0;
   		for (auto& ch:s){
   			if (rem<=0) break;
   			if (ch=='L'){
   				p = ck(p+1);
   				rem--;
   			}
   			else if (ch=='R'){
   				p = ck(p-1);
   				rem--;
   			}
   			else{
   				if (rem>=vec[layer-1].len){
   					for (int j=0;j<6;j++){
   						a[ck(p+j)] += vec[layer-1].a[j];
   					}
   					p = ck(p+vec[layer-1].p);
   					rem -= vec[layer-1].len;
   				}
   				else{
   					auto b = dfs(layer-1,rem);
   					for (int j=0;j<6;j++){
   						a[ck(p+j)] += b[j];
   					}
   					rem = 0;
   					break;
   				}
   			}
   		}
   		return a;
   	};
   	auto a = dfs(k,w);
   	for (int i=0;i<6;i++){
   		assert(a[i]>=0);
   	}
   	array<ll,3> temp = {a[0]-a[3],a[2]-a[5],a[4]-a[1]};
	sort(temp.begin(),temp.end());
	ll med = temp[1];
	ll L = -INF, R = INF;
	L = max(L,-a[3]), R = min(R,a[0]);
	L = max(L,-a[5]), R = min(R,a[2]);
	L = max(L,-a[1]), R = min(R,a[4]);
	// cerr << "?? " << L << ' ' << R << '\n';
	ll res = 0, x = 0;;
	if (med>=L && med<=R) x = med;
	else if (med<L) x = L;
	else x = R;
	for (int i=0;i<3;i++){
		res += abs(x-temp[i]);
	}
	cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}