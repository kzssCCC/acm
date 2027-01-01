//author:kzssCCC

#pragma once

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct DSU{
	int n;
	vector<int> p,sz;
	DSU(int _n){
		n = _n;
		p.resize(n+1);
		iota(p.begin()+1,p.end(),1);
		sz.assign(n+1,1);
	}
	int find(int u){
		int v = u;
		while (p[v]!=v) v = p[v];
		while (u!=v){
			int next = p[u];
			p[u] = v;
			u = next;
		}
		return v;
	}
	void unite(int u,int v){
		u = find(u);
		v = find(v);
		if (u==v) return;
		if (sz[v]>sz[u]) swap(u,v);
		sz[u] += sz[v];
		p[v] = u;
	}
};