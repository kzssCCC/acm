//author:kzssCCC

#pragma once

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class sieve{
public:
	int n;
	vector<int> prime,mu,phi;
	vector<bool> f;	
	sieve(int _n){
		n = _n;
		phi.assign(n+1,0);
		mu.assign(n+1,0);
		phi[1] = mu[1] = 1;
		f.assign(n+1,true);
		f[0] = f[1] = false;
		for (int i=2;i<=n;i++){
			if (f[i]){
				prime.push_back(i);
				phi[i] = i-1;
				mu[i] = -1;
			}
			for (auto& v:prime){
				if ((ll)v*i>n) break;
				f[v*i] = false;
				if (i%v==0){
					phi[v*i] = phi[i]*v;
					mu[v*i] = 0;
					break;
				}
				phi[v*i] = phi[i]*phi[v];
				mu[v*i] = mu[v]*mu[i];
			}
		}
	}
	vector<int> factorize(int x){
		vector<int> res;
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				res.push_back(v);
				while (x%v==0) x/=v;
			}
		}
		if (x>1) res.push_back(x);
		
		return res;
	}
	vector<pair<int,int>> factorize_cnt(ll x){
		vector<pair<int,int>> res;
		for (auto& v:prime){
			if ((ll)v*v>x) break;
			if (x%v==0){
				pair<int,int> pr{v,0};
				while (x%v==0){
					pr.second++;
					x/=v;
				}
				res.push_back(pr);
			}
		}
		if (x>1) res.emplace_back(x,1);
		return res;
	}
};
