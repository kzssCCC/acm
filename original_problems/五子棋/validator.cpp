/*
 * 检查：5 <= n <= 1000，1 <= k <= 5，空位数 <= 10；
 *       恰好 n 行棋盘，每行 n 个字符，仅允许 B/W/.；
 *       黑白棋子数量相等，初始局面不存在五连或更长的连续棋子；
 *       棋盘之后不允许额外的非空白内容。
 * 接受 LF、CRLF 行尾及文件末尾没有换行；允许末尾空白。
 * 退出码：0 = 全部合法，1 = 存在非法数据，2 = 文件打开或读取失败。
 */

#include <array>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Result {
    int code;
    string message;
};

// getline removes '\n'; remove the '\r' belonging to a CRLF line ending.
void stripCR(string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

Result validate(istream& in) {
    string line;
    if (!getline(in, line)) {
        if (in.bad()) return {2, "I/O error while reading the first line"};
        return {1, "missing first line: expected n and k"};
    }
    stripCR(line);
    istringstream header(line);
    long long inputN, inputK;
    string extra;
    if (!(header >> inputN >> inputK) || (header >> extra))
        return {1, "first line must contain exactly two integers: n k"};
    if (inputN < 5 || inputN > 1000)
        return {1, "n must be in [5, 1000]"};
    if (inputK < 1 || inputK > 5)
        return {1, "k must be in [1, 5]"};

    int n = static_cast<int>(inputN), k = static_cast<int>(inputK);
    vector<string> board(n);
    int black = 0, white = 0, empty = 0;

    for (int row = 0; row < n; row++) {
        if (!getline(in, board[row])) {
            if (in.bad()) return {2, "I/O error while reading the board"};
            return {1, "missing board row " + to_string(row + 1)};
        }
        stripCR(board[row]);
        if (board[row].size() != static_cast<size_t>(n)) {
            return {1, "board row " + to_string(row + 1) + " has length " +
                       to_string(board[row].size()) + "; expected " + to_string(n)};
        }
        for (int col = 0; col < n; col++) {
            char ch = board[row][col];
            if (ch == 'B') black++;
            else if (ch == 'W') white++;
            else if (ch == '.') empty++;
            else return {1, "invalid character at board row " + to_string(row + 1) +
                            ", column " + to_string(col + 1) + "; expected B, W or ."};
        }
    }

    // Extra blank lines/whitespace at EOF are harmless; extra tokens are not.
    char ch;
    while (in.get(ch)) {
        if (!isspace(static_cast<unsigned char>(ch)))
            return {1, "extra non-whitespace content after the board"};
    }
    if (in.bad()) return {2, "I/O error after reading the board"};

    if (empty > 10)
        return {1, "too many empty cells: E=" + to_string(empty) + "; maximum is 10"};
    if (black != white)
        return {1, "unequal stone counts: B=" + to_string(black) +
                   ", W=" + to_string(white)};

    const array<int, 4> dx = {0, 1, 1, 1};
    const array<int, 4> dy = {1, 0, 1, -1};
    const array<string, 4> direction = {"horizontal", "vertical", "diagonal \\", "diagonal /"};
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            if (board[row][col] == '.') continue;
            for (int d = 0; d < 4; d++) {
                int endRow = row + 4 * dx[d], endCol = col + 4 * dy[d];
                if (endRow < 0 || endRow >= n || endCol < 0 || endCol >= n) continue;
                bool same = true;
                for (int step = 1; step <= 4; step++) {
                    if (board[row + step * dx[d]][col + step * dy[d]] != board[row][col]) {
                        same = false;
                        break;
                    }
                }
                if (same) {
                    return {1, string("initial five-in-a-row for ") + board[row][col] +
                               " (" + direction[d] + "), from (" + to_string(row + 1) +
                               "," + to_string(col + 1) + ") to (" + to_string(endRow + 1) +
                               "," + to_string(endCol + 1) + ")"};
                }
            }
        }
    }

    return {0, "n=" + to_string(n) + " E=" + to_string(empty) + " k=" + to_string(k) +
               " B=" + to_string(black) + " W=" + to_string(white)};
}

void printResult(const string& name, const Result& result) {
    if (result.code == 0) cout << "VALID [" << name << "]: " << result.message << '\n';
    else cerr << (result.code == 1 ? "INVALID" : "ERROR") << " [" << name << "]: "
              << result.message << '\n';
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc == 2 && (string(argv[1]) == "--help" || string(argv[1]) == "-h")) {
        cout << "Usage:\n"
             << "  ./validator < input.in\n"
             << "  ./validator input1.in input2.in ...\n"
             << "  ./validator data/*.in\n"
             << "Exit codes: 0 = valid, 1 = invalid input, 2 = I/O error.\n";
        return 0;
    }

    if (argc == 1) {
        Result result = validate(cin);
        printResult("stdin", result);
        return result.code;
    }

    int valid = 0, invalid = 0, errors = 0;
    for (int i = 1; i < argc; i++) {
        ifstream in(argv[i], ios::binary);
        Result result = in ? validate(in) : Result{2, "cannot open input file"};
        printResult(argv[i], result);
        if (result.code == 0) valid++;
        else if (result.code == 1) invalid++;
        else errors++;
    }
    cout << "Checked " << argc - 1 << " file(s): " << valid << " valid, " << invalid
         << " invalid, " << errors << " I/O error(s).\n";
    return errors ? 2 : (invalid ? 1 : 0);
}
