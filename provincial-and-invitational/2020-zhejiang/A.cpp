//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const vector<int> days = {0,31,28,31,30,31,30,31,31,30,31,30,31};

bool isspe(int year){
	return year%400==0 || year%4==0 && year%100!=0;
}

int getday(int year,int month){
	return days[month]+(isspe(year) && month==2);
}

struct info{
	int y,m,d;
	info(int y=0,int m=0,int d=0):y(y),m(m),d(d){}
	bool operator==(const info& o)const{
		return y==o.y && m==o.m && d==o.d;
	}
	bool operator!=(const info& o)const{
		return !(*this==o);
	}
	info next(){
		auto res = *this;
		int cur = getday(y,m);
		res.d++;
		if (res.d>cur){
			res.d = 1;
			res.m++;
			if (res.m==13){
				res.m = 1;
				res.y++;
			}
		}
		return res;
	}
	string gets(){
		assert(y<10000);
		string p1 = to_string(y);
		p1 = string(4-p1.size(),'0')+p1;
		string p2 = to_string(m);
		p2 = string(2-p2.size(),'0')+p2;
		string p3 = to_string(d);
		p3 = string(2-p3.size(),'0')+p3;
		string res = p1+p2+p3;
		return res;
	}
	bool valid(){
		string s = gets();
		return s.find("202")!=string::npos;
	}
};

int pre[8001][13][32];
int prey[8001];

void init(){
	for (int y=2000;y<10000;y++){
		{
			info q = {y+1,1,1};
			info p = {y,1,1};
			int res = 0;
			while (p!=q){
				res += p.valid();
				pre[y-2000+1][p.m][p.d] = res;
				p = p.next();
			}
		}
		prey[y-2000+1] = prey[y-2000+1-1]+pre[y-2000+1][12][31];
	}
}

void solve(){
    array<info,2> p;
    for (int i=0;i<2;i++){
    	int y,m,d;
    	cin >> y >> m >> d;
    	p[i] = {y,m,d};
    }
    int res = 0;
    if (p[0].y==p[1].y){
    	res = pre[p[1].y-2000+1][p[1].m][p[1].d]-pre[p[0].y-2000+1][p[0].m][p[0].d]+p[0].valid();
    }
    else{
    	res += pre[p[0].y-2000+1][12][31]-pre[p[0].y-2000+1][p[0].m][p[0].d]+p[0].valid();
    	res += pre[p[1].y-2000+1][p[1].m][p[1].d];
    	res += prey[p[1].y-1-2000+1]-prey[p[0].y-2000+1];
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}