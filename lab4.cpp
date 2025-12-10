#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <stack>

using namespace std;

const int INF = INT_MAX; // 代表无穷大

// 定义边结构体
struct Edge {
    int to;
    int weight;
};

// 定义节点对 (距离, 节点ID)，用于优先队列
// 注意：pair 的默认比较是先比较 first，再比较 second
using PII = pair<int, int>; 

// 打印路径的辅助函数 (利用 parent 数组回溯)
void printPath(int startNode, int endNode, const vector<int>& parent) {
    if (endNode == startNode) {
        cout << "V" << startNode;
        return;
    }
    if (parent[endNode] == -1) {
        cout << "无路径";
        return;
    }
    printPath(startNode, parent[endNode], parent);
    cout << " -> V" << endNode;
}

void solveDijkstra(int startNode, int n, const vector<vector<Edge>>& adj) {
    // dist[i] 存储从起点到 i 的最短距离
    vector<int> dist(n, INF);
    // parent[i] 存储到达 i 的最短路径上的前驱节点，用于还原路径
    vector<int> parent(n, -1);
    // 记录节点是否已被确认为最短路径 (visited)
    vector<bool> visited(n, false);

    // 优先队列 (小顶堆)，存储 {当前距离, 节点ID}
    // 让距离最小的节点始终在队首
    priority_queue<PII, vector<PII>, greater<PII>> pq;

    // 初始化起点
    dist[startNode] = 0;
    pq.push({0, startNode});

    while (!pq.empty()) {
        // 取出当前距离最近的节点
        int u = pq.top().second;
        pq.pop();

        // 如果该节点已经处理过（即已找到最短路），跳过
        if (visited[u]) continue;
        visited[u] = true;

        // 遍历 u 的所有邻居
        for (const auto& edge : adj[u]) {
            int v = edge.to;
            int weight = edge.weight;

            // 松弛操作 (Relaxation)
            // 如果经由 u 到达 v 的距离 比 当前记录的 v 的距离更短
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u; // 记录父节点
                pq.push({dist[v], v});
            }
        }
    }

    // --- 输出结果 ---
    cout << "=== Dijkstra 最短路径计算 (起点 V" << startNode << ") ===" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "到 V" << i << ":\t";
        
        if (dist[i] == INF) {
            cout << "不可达" << endl;
        } else {
            cout << "最短距离 = " << dist[i] << "\t路径: ";
            printPath(startNode, i, parent);
            cout << endl;
        }
    }
}

int main() {
    int numNodes = 6; // V0 到 V5 共 6 个节点
    
    // 使用邻接表存储图
    vector<vector<Edge>> adj(numNodes);

    // 根据图片硬编码添加边 (u, v, weight)
    // adj[u].push_back({v, w});
    
    adj[0].push_back({5, 100});
    adj[0].push_back({4, 30});
    adj[0].push_back({2, 10});
    
    adj[1].push_back({2, 5});
    
    adj[2].push_back({3, 50});
    
    adj[3].push_back({5, 10});
    
    adj[4].push_back({3, 20});
    adj[4].push_back({5, 60});

    // 运行算法，起点为 V0 (索引 0)
    solveDijkstra(0, numNodes, adj);

    return 0;
}