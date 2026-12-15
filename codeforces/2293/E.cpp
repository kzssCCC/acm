//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u128 = __uint128_t;

struct Random {
    using u64 = uint64_t;
    using u128 = __uint128_t;
    using i128 = __int128_t;
    using result_type = u64;

    std::mt19937_64 rng;

    Random(u64 seed = std::chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}

    static u64 mix(u64 x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    static constexpr u64 min() {
        return std::numeric_limits<u64>::min();
    }

    static constexpr u64 max() {
        return std::numeric_limits<u64>::max();
    }

    u64 operator()() {
        return mix(rng());
    }

    void seed(u64 x) {
        rng.seed(x);
    }

    template<class T = u64>
    T get() {
        if constexpr (std::is_floating_point_v<T>) {
            return get<T>(0, 1);
        } else {
            return get<T>(
                std::numeric_limits<T>::lowest(),
                std::numeric_limits<T>::max()
            );
        }
    }

    template<class T>
    T get(T l, T r) {
        assert(l <= r);

        if (l == r) return l;

        if constexpr (std::is_same_v<T, u128> ||
                      std::is_same_v<T, i128>) {

            u128 range = u128(r) - u128(l) + 1;

            if (range == 0)
                return T(raw128());

            u128 threshold = -range % range;
            u128 x;

            do {
                x = raw128();
            } while (x < threshold);

            return T(u128(l) + x % range);

        } else if constexpr (std::is_integral_v<T>) {

            using U = std::conditional_t<
                std::is_signed_v<T>, int64_t, uint64_t
            >;

            return T(std::uniform_int_distribution<U>(l, r)(*this));

        } else if constexpr (std::is_floating_point_v<T>) {

            return std::uniform_real_distribution<T>(l, r)(*this);

        } else {
            static_assert(std::is_arithmetic_v<T>, "Unsupported type");
        }
    }

private:
    u128 raw128() {
        u64 hi = (*this)();
        u64 lo = (*this)();
        return (u128(hi) << 64) | lo;
    }
};

Random rng;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<string> s(n+1);
    vector<vector<int>> a(n+1,vector<int>(m+2));
    for (int i=1;i<=n;i++){
    	cin >> s[i];
    	s[i] = '0'+s[i];
    	for (int j=1;j<=m;j++){
    		a[i][j] = (s[i][j-1]-'0')^(s[i][j]-'0');
    	}
    	a[i][m+1] = s[i][m]-'0';
    }

    vector<u128> w(m+2);
    for (int i=1;i<=m+1;i++){
    	w[i] = rng.get<u128>();
    }
    vector<u128> pre(n+1);
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m+1;j++){
            pre[i] ^= a[i][j]?w[j]:0;
        }
    }
    vector<u128> vec1,vec2;
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m+1;j++){
            vec1.push_back(pre[i]^w[j]);
        }
        vec2.push_back(pre[i]);
    }
    sort(vec1.begin(),vec1.end());
    sort(vec2.begin(),vec2.end());
    ll res = 0;
    {
        int l = 0;
        while (l<vec1.size()){
            int r = l+1;
            while (r<vec1.size() && vec1[r]==vec1[l]) r++;
            int len = r-l;
            res += (ll)len*(len-1)/2;
            l = r;
        }
    }
    {
        int l = 0;
        while (l<vec2.size()){
            int r = l+1;
            while (r<vec2.size() && vec2[r]==vec2[l]) r++;
            int len = r-l;
            res -= (ll)len*(len-1)/2*(m+1);
            l = r;
        }
    }
    cout << res/2 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}