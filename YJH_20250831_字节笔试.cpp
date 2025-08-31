#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // 判断字符 c 是否为十六进制字符
    static bool isHexChar(char c) {
        return (c >= '0' && c <= '9')
            || (c >= 'a' && c <= 'f')
            || (c >= 'A' && c <= 'F');
    }

    // 统计字符串 s 中完整的 "#RRGGBB" 格式 HEX 代码数量
    int countHex(const string &s) {
        int n = (int)s.size();
        int cnt = 0;
        for (int i = 0; i + 6 < n; ++i) {
            if (s[i] != '#') continue;
            bool ok = true;
            for (int j = 1; j <= 6; ++j) {
                if (!isHexChar(s[i + j])) {
                    ok = false;
                    break;
                }
            }
            if (ok) ++cnt;
        }
        return cnt;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 读取所有输入行
    vector<string> lines;
    string line;
    while (std::getline(cin, line)) {
        // 保留原样（包括空格行），但去掉可能的 '\r'（Windows 换行）
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }

    // 选择候选字符串 s 的策略（鲁棒处理多种输入格式）：
    // 1) 如果至少两行且第一行为整数 len 且第二行长度等于 len -> 使用第二行
    // 2) 否则：优先选择第一行中包含 '#' 的行（从上到下），否则选择最后一行非空行，若都没有则取连接所有行
    string s;
    if (lines.size() >= 2) {
        // 检查第一行是否为整数
        bool firstIsNumber = true;
        for (char c : lines[0]) if (!isdigit((unsigned char)c)) { 
            firstIsNumber = false; 
            break; 
        }
        if (firstIsNumber) {
            try {
                int expected = stoi(lines[0]);
                if ((int)lines[1].size() == expected) {
                    s = lines[1];
                }
            } catch (...) {
                // stoi 失败则忽略
            }
        }
    }

    if (s.empty()) {
        // 找到第一行包含 '#' 的行
        bool found = false;
        for (auto &ln : lines) {
            if (ln.find('#') != string::npos) {
                s = ln;
                found = true;
                break;
            }
        }
        if (!found) {
            // 尝试最后一个非空行
            for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
                if (!it->empty()) { s = *it; found = true; break; }
            }
            if (!found) {
                // 万一没读到任何行，合并所有行作为备选
                string all;
                for (auto &ln : lines) { 
                    if (!all.empty()) all.push_back('\n'); 
                    all += ln; 
                }
                s = all;
            }
        }
    }

    Solution sol;
    int ans = sol.countHex(s);
    cout << ans << '\n';
    return 0;
}



//////////////////////////
// 2
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    void solve() {

        int T; 
        cin >> T;
        while (T--) {
            int n; 
            cin >> n;
            vector<string> mat(n);
            for (int i = 0; i < n; i++) cin >> mat[i];

            auto idx = [](char c) {
                return (c >= 'A' && c <= 'Z') ? c - 'A' : 26 + (c - 'a');
            };

            const int ALPHA = 52;
            vector<int> total(ALPHA, 0);
            vector<vector<int>> rowCount(n, vector<int>(ALPHA, 0));
            vector<vector<int>> colCount(n, vector<int>(ALPHA, 0));

            // 统计总数、行、列
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    int id = idx(mat[i][j]);
                    total[id]++;
                    rowCount[i][id]++;
                    colCount[j][id]++;
                }
            }

            int best = 0;
            long long ways = 0;

            // 枚举行列
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    int chCell = idx(mat[r][c]);

                    for (int ch = 0; ch < ALPHA; ch++) {
                        // 默认情况：减去交点（因为它可能被算两次）
                        int val = total[ch] + (n - rowCount[r][ch]) + (n - colCount[c][ch]) - 1;

                        // 如果正好是交点的字符，则不减
                        if (ch == chCell) val++;

                        if (val > best) {
                            best = val;
                            ways = 1;
                        } else if (val == best) {
                            ways++;
                        }
                    }
                }
            }

            cout << best << " " << ways << "\n";
        }
    }
};

int main() {
    Solution sol;
    sol.solve();
    return 0;
}

////////////////////////
// 3

using namespace std;
using int64 = long long;

struct Slot {
    int idx;        // 属于哪个 a_i
    int pos;        // 位的位置（从低位到高位）
    int64 weight;   // 权重 = b[i] * 10^pos
    bool operator<(const Slot &o) const {
        return weight > o.weight; // 降序
    }
};

class Solution {
public:
    void solve() {
        int n;
        cin >> n;
        vector<string> A(n);
        for (int i = 0; i < n; i++) cin >> A[i];
        vector<int64> B(n);
        for (int i = 0; i < n; i++) cin >> B[i];

        // 1. 收集所有数位
        vector<int> digits;
        for (int i = 0; i < n; i++) {
            for (char c : A[i]) digits.push_back(c - '0');
        }
        sort(digits.begin(), digits.end(), greater<int>());

        // 2. 构建所有槽位
        vector<Slot> slots;
        for (int i = 0; i < n; i++) {
            int len = (int)A[i].size();
            for (int pos = 0; pos < len; pos++) {
                int exp = len - 1 - pos; // 从高位到低位
                int64 w = B[i] * (int64)pow(10, exp);
                slots.push_back({i, pos, w});
            }
        }
        sort(slots.begin(), slots.end()); // 按 weight 降序

        // 3. 贪心分配
        vector<vector<int>> assigned(n); // 每个数的各位
        int ptr = 0;
        for (auto &s : slots) {
            assigned[s.idx].push_back(digits[ptr++]);
        }

        // 4. 重组数字并计算答案
        int64 ans = 0;
        for (int i = 0; i < n; i++) {
            sort(assigned[i].begin(), assigned[i].end(), greater<int>());
            int64 num = 0;
            for (int d : assigned[i]) num = num * 10 + d;
            ans += num * B[i];
        }

        cout << ans << "\n";
    }
};

int main() {
    Solution sol;
    sol.solve();
    return 0;
}



////////////////////////
// 4
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n) : n(n), bit(n+1, 0) {}
    void update(int idx, int delta) {
        for (; idx <= n; idx += idx & -idx)
            bit[idx] += delta;
    }
    int query(int idx) { // prefix sum
        int res = 0;
        for (; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    }
    int rangeQuery(int l, int r) {
        return query(r) - query(l-1);
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    // 按 a 排序
    vector<pair<int,int>> arr(n);
    for (int i = 0; i < n; i++) arr[i] = {a[i], b[i]};
    sort(arr.begin(), arr.end());

    // 离散化 b
    vector<int> vals;
    for (auto &p : arr) vals.push_back(p.second);
    vector<int> comp = vals;
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    for (auto &p : arr) {
        p.second = int(lower_bound(comp.begin(), comp.end(), p.second) - comp.begin()) + 1; 
    }
    int m = comp.size();

    vector<long long> leftGreater(n, 0), rightSmaller(n, 0);

    // 计算左边大于 b 的数量
    {
        Fenwick fenw(m);
        for (int i = 0; i < n; i++) {
            int bval = arr[i].second;
            int seen = fenw.query(m);
            int notGreater = fenw.query(bval);
            leftGreater[i] = seen - notGreater;
            fenw.update(bval, 1);
        }
    }

    // 计算右边小于 b 的数量
    {
        Fenwick fenw(m);
        for (int i = n-1; i >= 0; i--) {
            int bval = arr[i].second;
            rightSmaller[i] = fenw.query(bval-1); 
            fenw.update(bval, 1);
        }
    }

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        ans += leftGreater[i] * rightSmaller[i];
    }
    cout << ans << "\n";

    return 0;
}