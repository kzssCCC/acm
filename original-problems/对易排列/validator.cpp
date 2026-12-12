#include <bits/stdc++.h>
using namespace std;
using ll = long long;
namespace fs = std::filesystem;

bool check(const fs::path& path){
    ifstream fin(path);

    auto fail = [&](const string& message){
        cout << path.filename().string() << ": FAIL - "
             << message << '\n';
        return false;
    };

    if (!fin) return fail("cannot open file");

    ll n, k;
    if (!(fin >> n >> k)){
        return fail("cannot read n and k");
    }

    if (n < 1 || n > 3000){
        return fail("n is outside [1, 3000]");
    }

    if (k < 0 || k > n){
        return fail("k is outside [0, n]");
    }

    vector<bool> vis(n + 1, false);

    for (int i = 1; i <= n; i++){
        ll x;
        if (!(fin >> x)){
            return fail("cannot read p[" + to_string(i) + "]");
        }

        if (x < 1 || x > n){
            return fail("p[" + to_string(i) + "] is outside [1, n]");
        }

        if (vis[x]){
            return fail("duplicate element " + to_string(x));
        }

        vis[x] = true;
    }

    string extra;
    if (fin >> extra){
        return fail("extra data after the permutation");
    }

    cout << path.filename().string() << ": OK\n";
    return true;
}

int main(int, char* argv[]){
    ios::sync_with_stdio(false);
    cin.tie(0);

    // data 文件夹与可执行程序处于同一目录。
    fs::path dir = fs::absolute(argv[0]).parent_path() / "data";

    int passed = 0;
    for (int i = 1; i <= 50; i++){
        fs::path path = dir / (to_string(i) + ".in");
        if (check(path)) passed++;
    }

    cout << "Passed: " << passed << "/50\n";
    return passed == 50 ? 0 : 1;
}