#include <iostream>
#include <vector>
#include <string>
#include <climits>
#include <algorithm>
#include <queue>
#include <map>

using namespace std;

const int INF = INT_MAX;
const int N = 16; // 节点总数 (A-G共16个)

// 邻接矩阵存储图: graph[u][v] = weight
int graph[N][N];

// 节点名字映射
string nodeNames[N] = {
    "A",
    "B1", "B2",
    "C1", "C2", "C3", "C4",
    "D1", "D2", "D3",
    "E1", "E2", "E3",
    "F1", "F2",
    "G"
};

// 初始化图数据 (根据提供的图片硬编码)
void initGraph() {
    // 初始化为无穷大
    for(int i=0; i<N; i++)
        for(int j=0; j<N; j++)
            graph[i][j] = INF;

    // Stage 1: A -> B
    graph[0][1] = 5; graph[0][2] = 3;

    // Stage 2: B -> C
    graph[1][3] = 1; graph[1][4] = 3; graph[1][5] = 6;
    graph[2][4] = 8; graph[2][5] = 7; graph[2][6] = 6;

    // Stage 3: C -> D
    graph[3][7] = 6; graph[3][8] = 8;
    graph[4][7] = 3; graph[4][8] = 5;
    graph[5][8] = 3; graph[5][9] = 3;
    graph[6][8] = 8; graph[6][9] = 4;

    // Stage 4: D -> E
    graph[7][10] = 2; graph[7][11] = 2;
    graph[8][11] = 1; graph[8][12] = 2;
    graph[9][11] = 3; graph[9][12] = 3;

    // Stage 5: E -> F
    graph[10][13] = 3; graph[10][14] = 5;
    graph[11][13] = 5; graph[11][14] = 2;
    graph[12][13] = 6; graph[12][14] = 6;

    // Stage 6: F -> G
    graph[13][15] = 4;
    graph[14][15] = 3;
}

// ---------------------------------------------------------
// 算法 1: 贪心算法 (Greedy)
// 策略：每一步只选择当前连接的权值最小的边，不管后续
// ---------------------------------------------------------
void solveGreedy() {
    cout << "--- [贪心算法 Greedy] ---" << endl;
    int current = 0; // 从 A 开始
    int totalCost = 0;
    vector<string> path;
    path.push_back(nodeNames[current]);

    while (current != 15) { // 直到到达 G
        int minW = INF;
        int nextNode = -1;

        // 找邻居中边权最小的
        for (int i = 0; i < N; i++) {
            if (graph[current][i] != INF) {
                if (graph[current][i] < minW) {
                    minW = graph[current][i];
                    nextNode = i;
                }
            }
        }

        if (nextNode == -1) {
            cout << "死路，无法到达终点。" << endl;
            return;
        }

        totalCost += minW;
        current = nextNode;
        path.push_back(nodeNames[current]);
    }

    cout << "路径: ";
    for (int i = 0; i < path.size(); i++) cout << path[i] << (i == path.size() - 1 ? "" : " -> ");
    cout << "\n总花费: " << totalCost << endl;
    cout << "分析: 贪心算法可能陷入局部最优。" << endl << endl;
}

// ---------------------------------------------------------
// 算法 2: 动态规划 (Dynamic Programming)
// 策略：反向递推。Dist[i] = min(weight[i][j] + Dist[j])
// ---------------------------------------------------------
void solveDP() {
    cout << "--- [动态规划 Dynamic Programming] ---" << endl;
    
    vector<int> dist(N, INF);
    vector<int> nextNode(N, -1);
    
    // 终点 G 到 G 的距离为 0
    dist[15] = 0;

    // 因为是多阶段图，我们可以简单地按节点编号逆序遍历 (14 down to 0)
    // 只要保证计算当前层时，下一层已经计算完毕即可
    for (int u = 14; u >= 0; u--) {
        for (int v = 0; v < N; v++) {
            if (graph[u][v] != INF) {
                // 状态转移方程
                if (dist[v] != INF && graph[u][v] + dist[v] < dist[u]) {
                    dist[u] = graph[u][v] + dist[v];
                    nextNode[u] = v;
                }
            }
        }
    }

    // 重建路径
    cout << "路径: " << nodeNames[0];
    int curr = 0;
    while(curr != 15) {
        curr = nextNode[curr];
        cout << " -> " << nodeNames[curr];
    }
    cout << "\n总花费: " << dist[0] << endl;
    cout << "分析: DP 保证全局最优解。" << endl << endl;
}

// ---------------------------------------------------------
// 算法 3: 分支限界法 (Branch and Bound)
// 策略：使用优先队列的最小代价搜索 (Least Cost Search)
// ---------------------------------------------------------
struct Node {
    int u;
    int cost;
    vector<int> path; // 记录路径以便输出

    // 优先队列需要重载运算符，cost小的优先级高
    bool operator>(const Node& other) const {
        return cost > other.cost;
    }
};

void solveBnB() {
    cout << "--- [分支限界法 Branch & Bound] ---" << endl;
    
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    
    // 起点入队
    pq.push({0, 0, {0}});

    int bestCost = INF;
    vector<int> bestPath;

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        int u = current.u;
        int c = current.cost;

        // 如果当前花费已经超过已知最优解（剪枝），或者超过物理极限，跳过
        if (c >= bestCost) continue;

        // 如果到达终点
        if (u == 15) {
            if (c < bestCost) {
                bestCost = c;
                bestPath = current.path;
            }
            continue; 
        }

        // 拓展子节点
        for (int v = 0; v < N; v++) {
            if (graph[u][v] != INF) {
                vector<int> newPath = current.path;
                newPath.push_back(v);
                pq.push({v, c + graph[u][v], newPath});
            }
        }
    }

    cout << "路径: ";
    for (int i = 0; i < bestPath.size(); i++) 
        cout << nodeNames[bestPath[i]] << (i == bestPath.size() - 1 ? "" : " -> ");
    cout << "\n总花费: " << bestCost << endl;
    cout << "分析: 分支限界法通过优先探索低成本路径并剪枝，也找到了全局最优。" << endl << endl;
}

int main() {
    initGraph();

    solveGreedy();
    solveDP();
    solveBnB();

    return 0;
}