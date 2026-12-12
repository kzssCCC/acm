#include <bits/stdc++.h>
using namespace std;
namespace fs = std::filesystem;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 根据环长构造排列，并随机重编号。
vector<int> make_p(vector<int> lengths){
    int n = accumulate(lengths.begin(), lengths.end(), 0);
    vector<int> a(n), p(n + 1);

    iota(a.begin(), a.end(), 1);
    shuffle(a.begin(), a.end(), rng);
    shuffle(lengths.begin(), lengths.end(), rng);

    int pos = 0;
    for (int len : lengths){
        for (int j = 0; j < len; j++){
            p[a[pos + j]] = a[pos + (j + 1) % len];
        }
        pos += len;
    }

    return p;
}

vector<int> random_p(int n){
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin() + 1, p.end(), rng);
    return p;
}

int main(int, char* argv[]){
    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<pair<vector<int>, int>> cases;

    auto add = [&](vector<int> lengths, int k){
        cases.push_back({make_p(lengths), k});
    };

    auto add_random = [&](int n, int k){
        cases.push_back({random_p(n), k});
    };

    // 1~8：枚举 n<=2 的所有排列和所有合法 k。
    for (int n = 1; n <= 2; n++){
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);

        do{
            for (int k = 0; k <= n; k++){
                cases.push_back({p, k});
            }
        }while (next_permutation(p.begin() + 1, p.end()));
    }

    // 9~13：k=0，不同规模，答案均为 1。
    for (int n : {3, 17, 101, 2999, 3000}){
        add_random(n, 0);
    }

    // 14~21：单个奇环、偶环，包含有解和无解情况。
    add({3}, 1);
    add({3}, 2);
    add({4}, 1);
    add({4}, 2);
    add({2999}, 1);
    add({2999}, 1499);
    add({3000}, 1);
    add({3000}, 1500);

    // 22~31：配对、半圈旋转、组间合并和不可达状态。
    add({1, 1, 1, 1}, 2);
    add({2, 2}, 2);
    add({3, 3}, 3);
    add({3, 3, 3}, 4);
    add({4, 4, 4}, 4);
    add({3, 3, 2}, 2);
    add({3, 3, 2}, 4);
    add({1, 1, 2, 2, 3, 3}, 3);
    add({1, 3, 5, 7, 9}, 1);
    add({2, 4, 6, 8}, 5);

    // 32~39：最大规模压力数据，k=floor(n/2)。
    add(vector<int>(3000, 1), 1500);
    add(vector<int>(2999, 1), 1499);
    add(vector<int>(1500, 2), 1500);

    vector<int> lengths(1499, 2);
    lengths.push_back(1);
    add(lengths, 1499);

    add(vector<int>(1000, 3), 1500);
    add(vector<int>(750, 4), 1500);

    lengths = vector<int>(1000, 1);
    lengths.insert(lengths.end(), 500, 2);
    lengths.insert(lengths.end(), 200, 3);
    lengths.insert(lengths.end(), 100, 4);
    add(lengths, 1500);

    lengths = vector<int>(999, 3);
    lengths.insert(lengths.end(), 3, 1);
    add(lengths, 1500); // 最大可达 k=1498，此组无解。

    // 40~43：k>floor(n/2)，以及 k=n。
    add_random(2999, 1500);
    add_random(3000, 1501);
    add_random(2999, 2999);
    add_random(3000, 3000);

    // 44~50：普通随机数据，小、中、大规模。
    for (int n : {10, 50, 100, 300, 800, 1500, 3000}){
        int k = rng() % (n / 2 + 1);
        add_random(n, k);
    }

    assert(cases.size() == 50);

    fs::path dir = fs::absolute(argv[0]).parent_path() / "data";
    fs::create_directories(dir);

    for (int i = 0; i < 50; i++){
        auto& [p, k] = cases[i];
        int n = (int)p.size() - 1;

        ofstream fout(dir / (to_string(i + 1) + ".in"));
        if (!fout){
            cerr << "Failed to create" << i + 1 << ".in\n";
            return 1;
        }

        fout << n << ' ' << k << '\n';
        for (int j = 1; j <= n; j++){
            fout << p[j] << (j == n ? '\n' : ' ');
        }

        fout.close();
        if (!fout){
            cerr << "Failed to write" << i + 1 << ".in\n";
            return 1;
        }
    }

    cout << "Generated 50 input files.\n";
    return 0;
}