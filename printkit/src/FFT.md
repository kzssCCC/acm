---
template-id: "026"
---

# FFT

```hpp
//author:kzssCCC

#pragma once

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using cd = complex<double>;
const double pi = acos(-1);

void fft(vector<cd>& A,int n,int op){
	int B = 31-__builtin_clz(n);
	for (int i=0;i<n;i++){
		int rev = 0;
		for (int j=0;j<B;j++){
			rev <<= 1;
			rev |= i>>j&1;
		}
		if (i<rev){
			swap(A[i],A[rev]);
		}
	}

	for (int len=2;len<=n;len<<=1){
		cd w(cos(2*pi/len),sin(2*pi/len*(op==1?1:-1)));
		for (int i=0;i<n;i+=len){
			cd cur(1,0);
			for (int j=0;j<len/2;j++){
				cd u = A[i+j];
				cd v = A[i+j+len/2];
				A[i+j] = u+cur*v;
				A[i+j+len/2] = u-cur*v;
				cur*=w;
			}
		}
	}

	if (op==-1){
		for (int i=0;i<n;i++){
			A[i] /= n;
		}
	}
}
```