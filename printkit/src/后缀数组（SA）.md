---
template-id: "009"
---

# 后缀数组（SA）

给定长为 $n$ 的字符串 $s$，约定 $i$ 的后缀为 $s[i\cdots n]$，$sa_i$ 表示第 $i$ 小的后缀，$rk_i$ 表示 $i$ 的后缀的排名.

## 求 sa 和 rk 数组

朴素做法直接对每个后缀排序，时间复杂度 $\mathcal{O}(n^2 \log n)$.

考虑倍增，若当前长度为 $k$，$i$ 的后缀表示为 $s[i\cdots i+k-1]$，$sa$ 和 $rk$ 此时维护的都是这个后缀.

考察 $k \to 2k$ 的变化，新后缀为两端后缀的拼接，此时只需要对 $(s[i\cdots i+k-1],s[i+k\cdots i+2k-1])$ 这个二元组排序即可，可以用计数排序优化，同时因为是增量的，存在进一步优化的可能.

先对第二关键字排序，发现只需要按顺序把 $i+k\gt n$ 的放在前面，随后按当前 $sa$ 的顺序放 $sa_i-k$ 即可.

按照这个索引做稳定计数排序，最后把排名离散化（本质相同的排名也应该相同），当不同的排名到达 $n$ 时，处理完成.

时间复杂度 $\mathcal{O}(n\log n)$.

### https://www.luogu.com.cn/problem/P3809

```cpp
//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    string s;
    cin >> s;
    int n = s.size();
    s = ' '+s;

    int m = max(255,n);
    vector<int> rk(n+1),ord(n+1),cnt(m+1),sa(n+1);

    for (int i=1;i<=n;i++){
        rk[i] = (unsigned char)s[i];
        cnt[rk[i]]++;
    }
    for (int i=1;i<=m;i++){
        cnt[i] += cnt[i-1];
    }
    for (int i=n;i>=1;i--){
        sa[cnt[rk[i]]--] = i;
    }

    for (int k=1;;k<<=1){
        int p = 1;
        for (int i=n-k+1;i<=n;i++){
            ord[p++] = i;
        }
        for (int i=1;i<=n;i++){
            if (sa[i]>k){
                ord[p++] = sa[i]-k;
            }
        }

        fill(cnt.begin(),cnt.begin()+m+1,0);
        for (int i=1;i<=n;i++){
            cnt[rk[ord[i]]]++;
        }
        for (int i=1;i<=m;i++){
            cnt[i] += cnt[i-1];
        }
        for (int i=n;i>=1;i--){
            sa[cnt[rk[ord[i]]]--] = ord[i];
        }

        swap(rk,ord);
        rk[sa[1]] = 1;
        for (int i=2;i<=n;i++){
            pair<int,int> p1 = {ord[sa[i-1]],sa[i-1]+k<=n?ord[sa[i-1]+k]:-1};
            pair<int,int> p2 = {ord[sa[i]],sa[i]+k<=n?ord[sa[i]+k]:-1};
            rk[sa[i]] = rk[sa[i-1]]+(p1<p2);
        }     

        if (rk[sa[n]]==n) break;
    }

    for (int i=1;i<=n;i++){
        cout << sa[i] << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
```
## height 数组

定义 $height_i = lcp(suf[sa_{i-1}],suf[sa_i])$，也就是排名为 $i-1$ 的后缀与排名为 $i$ 的后缀的最长公共前缀. 有一个重要的性质：

$$
lcp(suf[x],suf[y]) = \min_{rk_x+1 \le i \le rk_y}{height_i}
$$

这样就把求任意两后缀的 $lcp$ 变成了区间 $rmq$ 问题.

## Kasai 算法求 height 数组

根据结论：若 $height[rk_i]=k$，则 $height[rk_{i+1}] \ge k-1$，也就是说 $i+1$ 只需要从 $k-1$ 开始拓展，这就让复杂度变成线性的了.

按原顺序遍历，$i$ 需要匹配的后缀起点 $j=sa[rk_i-1]$.

时间复杂度 $\mathcal{O}(n)$.

```cpp
vector<int> height(n+1);
int k = 0;
for (int i=1;i<=n;i++){
    if (rk[i]==1) continue;
    int j = sa[rk[i]-1];

    while (i+k<=n && j+k<=n && s[i+k]==s[j+k]){
        k++;
    }
    height[rk[i]] = k;
    k = max(k-1,0);
}
```

## 模板
```hpp
//author:kzssCCC

#pragma once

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
```