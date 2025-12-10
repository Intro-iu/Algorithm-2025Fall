#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <iomanip>

using namespace std;

// 物品结构体
struct Item {
    int id;
    int weight;
    int value;
    double ratio; // 价值密度 value/weight
};

// 全局变量用于回溯法
int maxValBacktrack = 0;
int N_ITEMS;
int CAPACITY;
vector<Item> itemsGlobal;

// ==========================================
// 1. 贪心算法 (Greedy) - 近似解/非最优
// 策略：优先选择单位重量价值(价值密度)最高的物品
// ==========================================
bool compareRatio(const Item& a, const Item& b) {
    return a.ratio > b.ratio;
}

void solveGreedy(vector<Item> items, int capacity) {
    cout << "--- [贪心算法 Greedy] ---" << endl;
    sort(items.begin(), items.end(), compareRatio);

    int currentWeight = 0;
    int totalValue = 0;
    vector<int> selectedIds;

    for (const auto& item : items) {
        if (currentWeight + item.weight <= capacity) {
            currentWeight += item.weight;
            totalValue += item.value;
            selectedIds.push_back(item.id);
        }
    }

    cout << "选取的物品ID: ";
    for(int id : selectedIds) cout << id << " ";
    cout << "\n总价值: " << totalValue << endl;
    cout << "注: 贪心法对于0-1背包只能提供近似解，不一定是最优。" << endl << endl;
}

// ==========================================
// 2. 动态规划
// 策略：dp[i][w] 表示前 i 个物品在容量为 w 时的最大价值
// 状态转移：
//   如果不选第 i 个物品: dp[i][w] = dp[i-1][w]
//   如果选第 i 个物品:   dp[i][w] = dp[i-1][w - weight] + value
// ==========================================
void solveDP(const vector<Item>& items, int capacity) {
    cout << "--- [动态规划 DP (二维数组版)] ---" << endl;
    
    int n = items.size();
    
    // 创建二维数组 dp[n+1][capacity+1]，并初始化为 0
    // 行 i 代表考虑前 i 个物品 (0..n)
    // 列 w 代表当前背包容量 (0..capacity)
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // 填充 DP 表
    for (int i = 1; i <= n; ++i) {
        int weight = items[i - 1].weight; // 注意：items 数组下标从 0 开始
        int value = items[i - 1].value;

        for (int w = 0; w <= capacity; ++w) {
            // 如果当前物品太重，装不进当前容量 w
            if (weight > w) {
                dp[i][w] = dp[i - 1][w];
            } 
            // 否则，在“不装”和“装”之间取最大值
            else {
                dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - weight] + value);
            }
        }
    }

    cout << "最大价值: " << dp[n][capacity] << endl;

    // --- 额外功能：回溯 DP 表以找出具体的物品组合 ---
    cout << "选取的物品ID: ";
    int w = capacity;
    for (int i = n; i > 0; --i) {
        // 如果 dp[i][w] 和 dp[i-1][w] 不相等，说明第 i 个物品被选了
        // (因为价值增加了)
        if (dp[i][w] != dp[i - 1][w]) {
            cout << items[i - 1].id << " ";
            w -= items[i - 1].weight; // 减去该物品重量，继续回溯
        }
    }
    cout << endl << endl;
    
    // 可选：打印 DP 表的一部分用于调试/实验报告展示
    /*
    cout << "DP 表 (部分):" << endl;
    for(int i=0; i<=n; i++) {
        for(int j=0; j<=capacity; j++) cout << dp[i][j] << "\t";
        cout << endl;
    }
    */
}

// ==========================================
// 3. 回溯法 (Backtracking)
// 策略：深度优先搜索 (DFS) + 简单的剪枝
// ==========================================
void backtrack(int i, int currentW, int currentV) {
    // 达到叶子节点
    if (i == N_ITEMS) {
        if (currentV > maxValBacktrack) {
            maxValBacktrack = currentV;
        }
        return;
    }

    // 分支 1: 选择第 i 个物品 (如果装得下)
    if (currentW + itemsGlobal[i].weight <= CAPACITY) {
        backtrack(i + 1, currentW + itemsGlobal[i].weight, currentV + itemsGlobal[i].value);
    }

    // 分支 2: 不选第 i 个物品
    // 剪枝优化（可选）：如果剩下的物品全拿也无法超过当前最优解，则不搜（此处为了代码简洁略过复杂剪枝）
    backtrack(i + 1, currentW, currentV);
}

void solveBacktracking(const vector<Item>& items, int capacity) {
    cout << "--- [回溯法 Backtracking] ---" << endl;
    // 初始化全局变量
    itemsGlobal = items;
    N_ITEMS = items.size();
    CAPACITY = capacity;
    maxValBacktrack = 0;

    backtrack(0, 0, 0);

    cout << "最大价值: " << maxValBacktrack << endl << endl;
}

// ==========================================
// 4. 分支限界法 (Branch and Bound)
// 策略：广度优先搜索 + 优先队列 + 上界剪枝
// 计算上界(Bound)时，假定剩余物品可以拆分（分数背包），计算理论最大值
// ==========================================

// 定义搜索树的节点
struct Node {
    int level;    // 当前在考虑第几个物品
    int profit;   // 当前已获得的价值
    int weight;   // 当前已占用的重量
    double bound; // 理论上界（潜力值）
};

// 计算上界函数
double calculateBound(Node u, int n, int capacity, const vector<Item>& items) {
    if (u.weight >= capacity) return 0;

    double profit_bound = u.profit;
    int j = u.level + 1;
    int totweight = u.weight;

    // 贪心地装入剩余物品，直到装不下为止
    while (j < n && totweight + items[j].weight <= capacity) {
        totweight += items[j].weight;
        profit_bound += items[j].value;
        j++;
    }

    // 如果还有剩余空间，装入下一个物品的一部分（分数背包逻辑）
    if (j < n) {
        profit_bound += (capacity - totweight) * items[j].ratio;
    }

    return profit_bound;
}

// 优先队列比较规则：上界大的先出队
struct CompareNode {
    bool operator()(const Node& a, const Node& b) {
        return a.bound < b.bound;
    }
};

void solveBnB(vector<Item> items, int capacity) {
    cout << "--- [分支限界法 Branch & Bound] ---" << endl;
    
    // 分支限界法需要物品按单位价值排序，以便计算紧凑的上界
    sort(items.begin(), items.end(), compareRatio);

    int n = items.size();
    priority_queue<Node, vector<Node>, CompareNode> pq;

    Node u, v;
    u.level = -1;
    u.profit = 0;
    u.weight = 0;
    u.bound = calculateBound(u, n, capacity, items);
    
    pq.push(u);

    int maxProfit = 0;

    while (!pq.empty()) {
        u = pq.top();
        pq.pop();

        // 如果当前节点的理论上界都比不过已知的最优解，剪枝
        if (u.bound <= maxProfit) continue;

        // --- 分支 1: 选择下一个物品 ---
        v.level = u.level + 1;
        v.weight = u.weight + items[v.level].weight;
        v.profit = u.profit + items[v.level].value;

        // 如果重量没超标，且价值可能更新最大值
        if (v.weight <= capacity && v.profit > maxProfit) {
            maxProfit = v.profit;
        }

        v.bound = calculateBound(v, n, capacity, items);
        // 如果潜力大于当前最优，入队
        if (v.bound > maxProfit) {
            pq.push(v);
        }

        // --- 分支 2: 不选择下一个物品 ---
        v.weight = u.weight;
        v.profit = u.profit;
        v.bound = calculateBound(v, n, capacity, items);
        
        if (v.bound > maxProfit) {
            pq.push(v);
        }
    }

    cout << "最大价值: " << maxProfit << endl << endl;
}

int main() {
    // 实验数据设定
    // 容量 10
    int capacity = 10;
    
    // 初始化物品: {id, weight, value}
    // 这里的物品故意设计得让贪心法失效
    // 物品1: 2kg, $6 (密度3.0)
    // 物品2: 2kg, $3 (密度1.5)
    // 物品3: 6kg, $5 (密度0.83)
    // 物品4: 5kg, $4 (密度0.8)
    // 物品5: 4kg, $6 (密度1.5)
    vector<Item> items = {
        {1, 2, 6, 0},
        {2, 2, 3, 0},
        {3, 6, 5, 0},
        {4, 5, 4, 0},
        {5, 4, 6, 0}
    };

    // 计算密度
    for (auto& item : items) {
        item.ratio = (double)item.value / item.weight;
    }

    cout << "====== 实验数据 ======" << endl;
    cout << "背包容量: " << capacity << endl;
    cout << "物品列表 (ID, 重量, 价值, 密度): " << endl;
    for(const auto& item : items) {
        cout << "Item " << item.id << ": " << item.weight << "kg, $" << item.value 
             << " (" << fixed << setprecision(2) << item.ratio << ")" << endl;
    }
    cout << "======================" << endl << endl;

    solveGreedy(items, capacity);
    solveDP(items, capacity);
    solveBacktracking(items, capacity);
    solveBnB(items, capacity);

    return 0;
}