#include <bits/stdc++.h>
#include <filesystem>
using namespace std;
namespace fs = std::filesystem;

using Board = vector<string>;
const int INF = 100;
const int DX[4] = {0, 1, 1, 1};
const int DY[4] = {1, 0, 1, -1};
mt19937_64 rng;

int rnd(int l, int r) {
    return l + int(rng() % (uint64_t(r - l) + 1));
}

bool inside(int n, int x, int y) {
    return 0 <= x && x < n && 0 <= y && y < n;
}

// Only used by the generator when constructing boards.
bool localWin(const Board& s, int x, int y, int onlyDirection = -1) {
    if (s[x][y] == '.') return false;
    int n = int(s.size());
    for (int d = 0; d < 4; d++) {
        if (onlyDirection != -1 && d != onlyDirection) continue;
        int cnt = 1;
        for (int sign : {-1, 1}) {
            for (int t = 1; t <= 4; t++) {
                int a = x + sign * t * DX[d];
                int b = y + sign * t * DY[d];
                if (!inside(n, a, b) || s[a][b] != s[x][y]) break;
                cnt++;
            }
        }
        if (cnt >= 5) return true;
    }
    return false;
}

bool hasFive(const Board& s) {
    int n = int(s.size());
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) {
        for (int d = 0; d < 4; d++) {
            if (!inside(n, x + 4 * DX[d], y + 4 * DY[d])) continue;
            char ch = s[x][y];
            if (ch == '.') continue;
            bool same = true;
            for (int t = 1; t <= 4; t++)
                same &= (s[x + t * DX[d]][y + t * DY[d]] == ch);
            if (same) return true;
        }
    }
    return false;
}

int emptyCount(const Board& s) {
    int e = 0;
    for (const string& row : s) e += int(count(row.begin(), row.end(), '.'));
    return e;
}

// Independent answer solver: enumerate length-5 windows, then memoize
// ternary states. It does not share the contestant's local-check DFS.
struct Oracle {
    int e, all;
    vector<int> pow3;
    vector<int8_t> memo;
    vector<unsigned char> win[2];

    explicit Oracle(const Board& s) {
        int n = int(s.size()), black = 0, white = 0;
        if (n < 5 || n > 1000) throw runtime_error("n out of range");
        vector<vector<int>> id(n, vector<int>(n, -1));
        e = 0;
        for (int x = 0; x < n; x++) {
            if (int(s[x].size()) != n) throw runtime_error("bad row length");
            for (int y = 0; y < n; y++) {
                if (s[x][y] == '.') id[x][y] = e++;
                else if (s[x][y] == 'B') black++;
                else if (s[x][y] == 'W') white++;
                else throw runtime_error("invalid character");
            }
        }
        if (e > 10 || black != white) throw runtime_error("invalid counts");
        all = (1 << e) - 1;
        win[0].assign(1 << e, 0);
        win[1].assign(1 << e, 0);

        for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) {
            for (int d = 0; d < 4; d++) {
                if (!inside(n, x + 4 * DX[d], y + 4 * DY[d])) continue;
                int mask = 0, b = 0, w = 0;
                for (int t = 0; t < 5; t++) {
                    int a = x + t * DX[d], c = y + t * DY[d];
                    if (s[a][c] == '.') mask |= 1 << id[a][c];
                    else if (s[a][c] == 'B') b++;
                    else w++;
                }
                if (w == 0) win[0][mask] = 1;
                if (b == 0) win[1][mask] = 1;
            }
        }
        if (win[0][0] || win[1][0]) throw runtime_error("initial five exists");
        // win[color][mask]: occupying this set of initial holes makes five.
        for (int color = 0; color < 2; color++) {
            for (int bit = 0; bit < e; bit++) {
                for (int mask = 0; mask <= all; mask++) {
                    if (mask & (1 << bit))
                        win[color][mask] |= win[color][mask ^ (1 << bit)];
                }
            }
        }
        pow3.assign(e + 1, 1);
        for (int i = 1; i <= e; i++) pow3[i] = pow3[i - 1] * 3;
        memo.assign(pow3[e], -1);
    }

    // Return the minimum number of further BLACK moves needed to force a win.
    // INF also includes a draw or a forced white win.
    int dfs(int state, int b, int w, int turn) {
        if ((b | w) == all) return INF;
        if (memo[state] != -1) return memo[state];
        int ans = (turn == 0 ? INF : 0);
        for (int i = 0; i < e; i++) {
            int bit = 1 << i;
            if ((b | w) & bit) continue;
            int value;
            if (turn == 0) {
                value = win[0][b | bit] ? 1 :
                    min(INF, 1 + dfs(state + pow3[i], b | bit, w, 1));
                ans = min(ans, value);
                if (ans == 1) break;
            } else {
                value = win[1][w | bit] ? INF :
                    dfs(state + 2 * pow3[i], b, w | bit, 0);
                ans = max(ans, value);
                if (ans == INF) break;
            }
        }
        memo[state] = int8_t(ans);
        return ans;
    }

    int distance() { return dfs(0, 0, 0, 0); }
};

struct FixedCell { int x, y; char ch; };

Board smallRandom(int n, int e, const vector<FixedCell>& fixed = {}) {
    if ((n * n - e) % 2 || e < 0 || e > 10)
        throw runtime_error("bad small-board parameters");
    for (int attempt = 0; attempt < 20000; attempt++) {
        Board s(n, string(n, '?'));
        int b = (n * n - e) / 2, w = b, holes = e;
        for (auto cell : fixed) {
            if (!inside(n, cell.x, cell.y) || s[cell.x][cell.y] != '?')
                throw runtime_error("bad fixed cell");
            s[cell.x][cell.y] = cell.ch;
            if (cell.ch == 'B') b--;
            else if (cell.ch == 'W') w--;
            else if (cell.ch == '.') holes--;
            else throw runtime_error("bad fixed character");
        }
        if (b < 0 || w < 0 || holes < 0) throw runtime_error("too many fixed cells");
        string rest = string(b, 'B') + string(w, 'W') + string(holes, '.');
        shuffle(rest.begin(), rest.end(), rng);
        int pos = 0;
        for (auto& row : s) for (char& ch : row)
            if (ch == '?') ch = rest[pos++];
        if (!hasFive(s)) return s;
    }
    throw runtime_error("small-board construction failed");
}

Board transform(Board s, int type) {
    int n = int(s.size());
    if (type >= 4) for (auto& row : s) reverse(row.begin(), row.end());
    for (int t = 0; t < type % 4; t++) {
        Board a(n, string(n, '.'));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            a[j][n - 1 - i] = s[i][j];
        s.swap(a);
    }
    return s;
}

Board background(int n) {
    Board s(n, string(n, 'B'));
    int phase = rnd(0, 3);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        s[i][j] = ((i + 2 * j + phase) % 4 < 2 ? 'B' : 'W');
    return s;
}

// Repair fives introduced across an embedded patch boundary. Every accepted
// flip removes a five and creates no new five, so one sweep is sufficient.
bool heal(Board& s, const vector<vector<unsigned char>>& locked) {
    int n = int(s.size());
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) {
        for (int d = 0; d < 4; d++) {
            if (!inside(n, x + 4 * DX[d], y + 4 * DY[d])) continue;
            char ch = s[x][y];
            if (ch == '.') continue;
            bool same = true;
            for (int t = 1; t < 5; t++)
                same &= (s[x + t * DX[d]][y + t * DY[d]] == ch);
            if (!same) continue;
            vector<int> order = {0, 1, 2, 3, 4};
            shuffle(order.begin(), order.end(), rng);
            bool done = false;
            for (int t : order) {
                int a = x + t * DX[d], b = y + t * DY[d];
                if (locked[a][b]) continue;
                s[a][b] = (ch == 'B' ? 'W' : 'B');
                if (!localWin(s, a, b)) { done = true; break; }
                s[a][b] = ch;
            }
            if (!done) return false;
        }
    }
    return true;
}

// Flip only unlocked cells; each flip is checked in four directions.
bool balance(Board& s, const vector<vector<unsigned char>>& locked) {
    int diff = 0, n = int(s.size());
    for (const auto& row : s) for (char ch : row)
        diff += (ch == 'B') - (ch == 'W');
    if (diff % 2) return false;
    int trials = 0;
    while (diff != 0 && trials++ < 200000) {
        int x = rnd(0, n - 1), y = rnd(0, n - 1);
        char from = (diff > 0 ? 'B' : 'W');
        if (locked[x][y] || s[x][y] != from) continue;
        s[x][y] = (from == 'B' ? 'W' : 'B');
        if (localWin(s, x, y)) { s[x][y] = from; continue; }
        diff += (from == 'B' ? -2 : 2);
    }
    return diff == 0;
}

// Certified padded versions of the depth-3 and depth-5 puzzles.
// Each hole is >= 4 cells from the boundary. All windows involving holes
// preserve the original puzzle; fixed stones around it block extra wins.
Board paddedPuzzle(int distance) {
    if (distance == 3) return {
        "WBBWWWBBBBWWBBBWW",
        "WWWWBWBBBWWBWBBBW",
        "WBBWWBBWWWBBWBWWB",
        "WBWBBBWBBWWWWBBBW",
        "BBWWWBBBWBBWBWWWB",
        "BBWWBWBBBWWWBWBWW",
        "WWBBBBW.WB.BWBWWB",
        "BBWWWB.WWB.BWWWBB",
        "BWBWWWB.B..WBBBWW",
        "WWBBBWWBW.BBBWWBW",
        "BBWWBB.WWBBWWBBBW",
        "WBBBWWBBBWWWBWWWB",
        "BBWWBBWWWBBBWBBBW",
        "WWBBWWBBBWWBBBWWB",
        "WWWWBBWWWBBWWBBWW",
        "BWBWBWBWBWBWBBWWW",
        "BWBWBWBWBBBWBWWWB",
    };
    if (distance == 5) return {
        "BBWWBWBBBWBWBWBWBB",
        "WBBBBWWWWBBBWBBWBB",
        "BBWWWBWBBBWBWBWBWW",
        "BWWBWBWBBWBWWBWBBW",
        "BWBWWBWWWBWBBWBWBW",
        "WBBWBWBWWBWWWWBWBW",
        "BWWWBWBWBWWWBBBBWB",
        "WBWWWWB...BWWWWBBW",
        "WWBBWBWB...BWBWWBB",
        "WWWWBBBBWBWWWBWBBB",
        "WWBWBWBBW..BBWBWBW",
        "BBWWBWW.WBW.WBBWWB",
        "WBBBWWBWBWBBWWWBBB",
        "BWWBBBBWBWBWBBBWWB",
        "WBBWWWWBWBWBWWBBBW",
        "WBWWBBWBWBWBWBWWWB",
        "BWBWBWBWBWBWBWBWWW",
        "BWBWBWBWBWBBBWBBWB",
    };
    throw runtime_error("unknown padded puzzle");
}

Board embedLarge(const Board& patch, int n, int ox, int oy, int distance) {
    int m = int(patch.size());
    for (int attempt = 0; attempt < 100; attempt++) {
        Board s = background(n);
        vector<vector<unsigned char>> locked(n, vector<unsigned char>(n, 0));
        for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) {
            s[ox + i][oy + j] = patch[i][j];
            locked[ox + i][oy + j] = 1;
        }
        if (!heal(s, locked) || !balance(s, locked)) continue;
        if (Oracle(s).distance() == distance) return s;
    }
    throw runtime_error("large-board embedding failed");
}

Board inertBoard(int n, int e) {
    Board s = background(n);
    vector<vector<unsigned char>> locked(n, vector<unsigned char>(n, 0));
    // These cells are > 8 apart. A length-5 window contains at most one hole.
    for (int i = 0; i < e; i++) {
        int x = 5 + 9 * (i / 5), y = 5 + 9 * (i % 5);
        s[x][y] = '.';
        for (int a = x - 4; a <= x + 4; a++)
            for (int b = y - 4; b <= y + 4; b++) locked[a][b] = 1;
    }
    if (!balance(s, locked) || Oracle(s).distance() != INF)
        throw runtime_error("inert-board construction failed");
    return s;
}

struct Writer {
    fs::path dir;
    ofstream manifest;
    int total = 0, yes = 0;

    explicit Writer(fs::path path) : dir(std::move(path)) {
        if (fs::exists(dir) && !fs::is_empty(dir))
            throw runtime_error("output directory must be empty (existing files are not overwritten)");
        fs::create_directories(dir);
        manifest.open(dir / "manifest.csv");
        if (!manifest) throw runtime_error("cannot write manifest");
        manifest << "id,n,E,k,min_black_moves,answer,tag\n";
    }

    void add(const Board& s, int k, const string& tag, int expected = -1) {
        if (k < 1 || k > 5) throw runtime_error("k out of range");
        Oracle oracle(s); // Full validation occurs before writing every input.
        int d = oracle.distance();
        if (expected != -1 && d != expected) throw runtime_error("unexpected distance: " + tag);
        bool answer = (d <= k);
        ostringstream name;
        name << ++total;
        ofstream in(dir / (name.str() + ".in"));
        ofstream out(dir / (name.str() + ".out"));
        if (!in || !out) throw runtime_error("cannot open case files");
        in << s.size() << ' ' << k << '\n';
        for (const auto& row : s) in << row << '\n';
        out << (answer ? "YES\n" : "NO\n");
        in.close(); out.close();
        if (!in || !out) throw runtime_error("failed to write case files");
        yes += answer;
        manifest << name.str() << ',' << s.size() << ',' << oracle.e << ',' << k << ',';
        if (d == INF) manifest << "INF"; else manifest << d;
        manifest << ',' << (answer ? "YES" : "NO") << ',' << tag << '\n';
        cerr << name.str() << "  n=" << s.size() << " E=" << oracle.e
             << " k=" << k << "  " << (answer ? "YES" : "NO") << "  " << tag << '\n';
    }

    void finish(uint64_t seed) {
        manifest.close();
        if (!manifest) throw runtime_error("failed to write manifest");
        ofstream info(dir / "seed.txt");
        info << "seed=" << seed << "\ncases=" << total << "\nYES=" << yes
             << "\nNO=" << total - yes << '\n';
        info.close();
        if (!info) throw runtime_error("failed to write seed info");
        cerr << "Done: " << total << " cases, " << yes << " YES, " << total - yes << " NO.\n";
    }
};

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    try {
        if (argc > 3) throw runtime_error("usage: generator [output_directory] [seed]");
        if (argc > 1 && string(argv[1]) == "--help") {
            cout << "Usage: generator [output_directory=data] [seed=20261110]\n"
                 << "Requires an empty output directory. Writes one case per .in.\n";
            return 0;
        }
        uint64_t seed = 20261110;
        if (argc > 2) {
            string arg = argv[2]; size_t used = 0;
            if (arg.empty() || !all_of(arg.begin(), arg.end(), [](char c) { return c >= '0' && c <= '9'; }))
                throw runtime_error("seed must be an unsigned decimal integer");
            seed = stoull(arg, &used);
            if (used != arg.size()) throw runtime_error("bad seed");
        }
        rng.seed(seed);
        Writer writer(argc > 1 ? fs::path(argv[1]) : fs::path("data"));

        // 001: statement sample.
        writer.add({"BBBB.", "WWBWW", "BWBWB", "WBWBW", "..W.."}, 1, "sample", 1);

        // 002-003: draw boundaries, including the full-board base case.
        Board full(6, string(6, 'B'));
        for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++)
            full[i][j] = ((i + 2 * j) % 4 < 2 ? 'B' : 'W');
        writer.add(full, 5, "full_board_draw", INF);
        for (;;) {
            Board s = smallRandom(5, 1);
            if (Oracle(s).distance() == INF) {
                writer.add(s, 5, "one_empty_draw", INF); break;
            }
        }

        // 004-015: exactly one winning axis; gap at start/middle/end.
        const char* axis[4] = {"horizontal", "vertical", "diagonal_down", "diagonal_up"};
        for (int d = 0; d < 4; d++) for (int gap : {0, 2, 4}) {
            int sx = 0, sy = (d == 3 ? 4 : 0);
            vector<FixedCell> fixed;
            for (int t = 0; t < 5; t++)
                fixed.push_back({sx + t * DX[d], sy + t * DY[d], t == gap ? '.' : 'B'});
            bool found = false;
            for (int attempt = 0; attempt < 20000; attempt++) {
                Board s = smallRandom(5, 1, fixed);
                int x = sx + gap * DX[d], y = sy + gap * DY[d];
                s[x][y] = 'B';
                int mask = 0;
                for (int z = 0; z < 4; z++) if (localWin(s, x, y, z)) mask |= 1 << z;
                s[x][y] = '.';
                if (mask != (1 << d)) continue;
                writer.add(s, 1, string(axis[d]) + "_gap_" + to_string(gap), 1);
                found = true; break;
            }
            if (!found) throw runtime_error("direction case construction failed");
        }

        // 016: six consecutive stones also win (the rule is >= 5).
        vector<FixedCell> overline;
        for (int j = 0; j < 6; j++) overline.push_back({0, j, j == 2 ? '.' : 'B'});
        overline.push_back({5, 5, '.'});
        writer.add(smallRandom(6, 2, overline), 1, "six_in_a_row", 1);

        // 017-018: black creates an open four but still needs a further move.
        vector<FixedCell> openFour;
        string pattern = ".BBB..";
        for (int j = 0; j < 6; j++) openFour.push_back({0, j, pattern[j]});
        bool built = false;
        for (int attempt = 0; attempt < 20000; attempt++) {
            Board s = smallRandom(7, 3, openFour);
            if (Oracle(s).distance() != 2) continue;
            writer.add(s, 1, "open_four_deadline", 2);
            writer.add(s, 2, "open_four_win", 2);
            built = true; break;
        }
        if (!built) throw runtime_error("open-four construction failed");

        // 019-020: white can win next move; black must win or stop it.
        vector<FixedCell> whiteThreat;
        for (int j = 0; j < 5; j++) whiteThreat.push_back({0, j, j == 4 ? '.' : 'W'});
        built = false;
        for (int attempt = 0; attempt < 20000; attempt++) {
            Board s = smallRandom(6, 10, whiteThreat);
            Oracle oracle(s);
            bool blackImmediate = false;
            for (int i = 0; i < oracle.e; i++) blackImmediate |= oracle.win[0][1 << i];
            if (blackImmediate || oracle.distance() != INF) continue;
            writer.add(s, 5, "white_counter_win", INF);
            Board swapped = s;
            for (auto& row : swapped) for (char& ch : row)
                if (ch != '.') ch = (ch == 'B' ? 'W' : 'B');
            writer.add(swapped, 1, "immediate_win_before_defense", 1);
            built = true; break;
        }
        if (!built) throw runtime_error("white-threat construction failed");

        // Certified small puzzles, minimum black moves respectively 2,3,4,5.
        vector<Board> puzzle(6);
        puzzle[2] = {".BWBWB", "BWBBWW", "WB..BB", "WB..BW", "BW.B.W", ".WW..W"};
        puzzle[3] = {"W.WB.", ".WWB.", "B.B..", "WBW.B", ".WWBB"};
        puzzle[4] = {"BWWW.B", "BBW.W.", ".B....", "WWWBWW", "BBBW..", "WBWBBB"};
        puzzle[5] = {"BWBWWW", "B...BW", "WB...B", "BBWBWW", "BBW..B", "W.WBW."};

        // 021-040: same board at all five deadlines.
        for (int d = 2; d <= 5; d++) for (int k = 1; k <= 5; k++)
            writer.add(puzzle[d], k, "minimum_" + to_string(d) + "_deadline_" + to_string(k), d);

        // 041-054: all other dihedral symmetries, on both sides of k=5.
        for (int type = 1; type < 8; type++) {
            Board s = transform(puzzle[5], type);
            writer.add(s, 4, "symmetry_" + to_string(type) + "_too_shallow", 5);
            writer.add(s, 5, "symmetry_" + to_string(type) + "_deep_win", 5);
        }

        // 055-084: random boards; cover E=0..10 and k=1..5.
        for (int i = 0; i < 30; i++) {
            int e = i % 11;
            int n = (e % 2 ? 5 + 2 * rnd(0, 2) : 6 + 2 * rnd(0, 2));
            writer.add(smallRandom(n, e), i % 5 + 1, "random_" + to_string(i + 1));
        }

        // 085-091: large boards. Deep outcomes are checked again after padding.
        Board pad5 = paddedPuzzle(5);
        Board large5 = embedLarge(pad5, 1000, 0, 0, 5);
        writer.add(large5, 4, "large_minimum_5_deadline_4", 5);
        writer.add(large5, 5, "large_minimum_5_deadline_5", 5);
        Board pad3 = paddedPuzzle(3);
        Board large3 = embedLarge(pad3, 999, 970, 970, 3);
        writer.add(large3, 2, "large_minimum_3_deadline_2", 3);
        writer.add(large3, 3, "large_minimum_3_deadline_3", 3);
        writer.add(inertBoard(1000, 10), 5, "large_ten_empty_draw", INF);
        writer.add(inertBoard(999, 9), 5, "large_nine_empty_draw", INF);
        writer.add(inertBoard(1000, 0), 5, "large_full_draw", INF);
        writer.finish(seed);
        return 0;
    } catch (const exception& ex) {
        cerr << "ERROR: " << ex.what() << '\n';
        cerr << "Generation did not finish. Use a new empty directory for a retry.\n";
        return 1;
    }
}
