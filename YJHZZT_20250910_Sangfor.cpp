// exam 1
#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

const int MAXN = 1005;  // 员工数量上限
const int MAXM = 1005;  // 部门数量上限

int n, m;
int deptCapacity[MAXM];
vector<int> adj[MAXN];
int match[MAXM * 10]; // 部门拆点后的匹配情况
bool visited[MAXM * 10];

bool dfs(int u) {
    for(int v : adj[u]) {
        if(!visited[v]) {
            visited[v] = true;
            if(match[v] == -1 || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    vector<int> deptStart(m+1); // 部门拆点起始编号
    int totalNodes = 0;
    for(int i = 1; i <= m; i++) {
        cin >> deptCapacity[i];
        deptStart[i] = totalNodes;
        totalNodes += deptCapacity[i]; // 每个部门拆成容量个节点
    }

    for(int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        for(int j = 0; j < k; j++) {
            int d;
            cin >> d;
            // 将员工 i 与部门 d 的每个可用名额节点相连
            for(int x = 0; x < deptCapacity[d]; x++)
                adj[i].push_back(deptStart[d] + x);
        }
    }

    memset(match, -1, sizeof(match));
    int ans = 0;
    for(int i = 1; i <= n; i++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(i)) ans++;
    }

    cout << ans << endl;
    return 0;
}


// exam 2
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct State {
    int hp;   // Boss剩余血量
    int mp;   // 当前法力值
    int time; // 已经消耗时间
};

int main() {
    int n, m;
    cin >> n;
    cin.ignore(); // 忽略逗号
    cin >> m;
    cin.ignore();

    vector<int> harms(n), costs(n);
    for(int i = 0; i < n; i++) {
        cin >> harms[i];
        if(i != n-1) cin.ignore(); // 忽略逗号
    }
    for(int i = 0; i < n; i++) {
        cin >> costs[i];
        if(i != n-1) cin.ignore();
    }

    int k;
    cin >> k;

    int regen = max(1, m / 10);

    // BFS
    queue<State> q;
    vector<vector<bool>> visited(1001, vector<bool>(101, false)); // hp x mp
    q.push({k, m, 0});
    visited[k][m] = true;

    while(!q.empty()) {
        State cur = q.front(); q.pop();
        if(cur.hp <= 0) {
            cout << cur.time << endl;
            return 0;
        }

        // 尝试释放技能
        for(int i = 0; i < n; i++) {
            if(cur.mp >= costs[i]) {
                int next_hp = cur.hp - harms[i];
                int next_mp = cur.mp - costs[i];
                next_mp = min(next_mp + regen, m); // 释放技能1秒结束法力恢复
                if(!visited[max(0,next_hp)][next_mp]) {
                    visited[max(0,next_hp)][next_mp] = true;
                    q.push({next_hp, next_mp, cur.time + 1});
                }
            }
        }

        // 如果无法释放任何技能，选择等待
        bool can_cast = false;
        for(int i = 0; i < n; i++) if(cur.mp >= costs[i]) can_cast = true;
        if(!can_cast) {
            int next_mp = min(cur.mp + regen, m);
            if(!visited[cur.hp][next_mp]) {
                visited[cur.hp][next_mp] = true;
                q.push({cur.hp, next_mp, cur.time + 1});
            }
        }
    }

    return 0;
}
