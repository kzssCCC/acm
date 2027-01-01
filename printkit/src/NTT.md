---
template-id: "027"
---

# NTT
```hpp
//author:kzssCCC

#pragma once

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 998244353;

ll qpow(ll a,ll b){
	ll res = 1;
	while (b){
		if (b&1){
			res = res*a%MOD;
		}
		a = a*a%MOD;
		b >>= 1;
	}
	return res;
}

const int g = 3;
const int invg = qpow(g,MOD-2);

void ntt(vector<ll>& vec,int n,int op){
	int B = 31-__builtin_clz(n);
	for (int i=0;i<n;i++){
		int rev = 0;
		for (int j=0;j<B;j++){
			rev <<= 1;
			rev |= i>>j&1;
		}
		if (i<rev){
			swap(vec[i],vec[rev]);
		}
	}

	for (int len=2;len<=n;len<<=1){
		ll w = qpow(op==1?g:invg,(MOD-1)/len);
		for (int i=0;i<n;i+=len){
			ll cur = 1;
			for (int j=0;j<len/2;j++){
				ll u = vec[i+j];
				ll v = vec[i+j+len/2];
				vec[i+j] = (u+cur*v%MOD)%MOD;
				vec[i+j+len/2] = (u-cur*v%MOD+MOD)%MOD;
				cur = cur*w%MOD;
			}	
		}
	}

	if (op==-1){
        ll in = qpow(n,MOD-2);
		for (int i=0;i<n;i++){
			vec[i] = vec[i]*in%MOD;
		}
	}
}
```