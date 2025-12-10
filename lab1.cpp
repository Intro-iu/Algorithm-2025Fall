#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <climits>

using namespace std;

// ==========================================
// 任务 (1): 贪心算法实现
// 策略：总是优先选择当前能选的最大面额
// ==========================================
void solveGreedy(vector<int> coins, int amount) {
    cout << "--- [贪心算法 Greedy] ---" << endl;
    
    // 贪心算法通常要求硬币按从大到小排序
    sort(coins.rbegin(), coins.rend());

    map<int, int> result; // 记录面额 -> 数量
    int originalAmount = amount;
    int totalCoins = 0;

    for (int coin : coins) {
        if (amount == 0) break;
        int count = amount / coin; // 当前面额能取多少个
        if (count > 0) {
            result[coin] = count;
            totalCoins += count;
            amount -= count * coin;
        }
    }

    if (amount != 0) {
        cout << "无法凑出目标金额 (剩余: " << amount << ")" << endl;
    } else {
        cout << "目标金额: " << originalAmount << endl;
        cout << "最少硬币数: " << totalCoins << endl;
        cout << "硬币组合: ";
        for (auto const& [coin, count] : result) {
            cout << "[面额" << coin << " x " << count << "] ";
        }
        cout << endl;
    }
    cout << endl;
}

// ==========================================
// 任务 (2): 动态规划实现
// 策略：dp[i] 表示凑成金额 i 所需的最小硬币数
// 状态转移：dp[i] = min(dp[i], dp[i - coin] + 1)
// ==========================================
void solveDP(const vector<int>& coins, int amount) {
    cout << "--- [动态规划 Dynamic Programming] ---" << endl;
    
    // 初始化 dp 数组
    // amount + 1 代表一个不可达的大数值（因为硬币面额最小为1，数量不可能超过 amount）
    vector<int> dp(amount + 1, amount + 1);
    
    // 基础状态：凑成金额 0 需要 0 枚硬币
    dp[0] = 0;

    // 外层循环遍历金额，内层循环遍历硬币（完全背包问题思路）
    for (int i = 1; i <= amount; ++i) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    cout << "目标金额: " << amount << endl;
    if (dp[amount] > amount) {
        cout << "无法凑出目标金额" << endl;
    } else {
        cout << "最少硬币数 (DP结果): " << dp[amount] << endl;
        
        // 可选：为了实验完整性，我们可以回溯 dp 数组来打印具体的组合
        /*
        cout << "推导组合: ";
        int temp = amount;
        while(temp > 0) {
            for(int coin : coins) {
                if(temp - coin >= 0 && dp[temp] == dp[temp - coin] + 1) {
                    cout << coin << " ";
                    temp -= coin;
                    break;
                }
            }
        }
        cout << endl;
        */
    }
    cout << endl;
}

int main() {
    // ==========================================
    // 测试用例 1: 常规货币体系 (贪心和DP结果一致)
    // ==========================================
    cout << "====== 测试用例 1: 常规货币 ======" << endl;
    vector<int> coins1 = {1, 5, 10, 25};
    int amount1 = 36; 
    // 预期: 25 + 10 + 1 (3枚)
    
    solveGreedy(coins1, amount1);
    solveDP(coins1, amount1);

    cout << "----------------------------------" << endl;

    // ==========================================
    // 测试用例 2: 特殊货币体系 (贪心失效，DP正确)
    // 这是实验对比的核心部分
    // ==========================================
    cout << "====== 测试用例 2: 贪心反例 ======" << endl;
    vector<int> coins2 = {1, 3, 4};
    int amount2 = 6;
    
    // 贪心逻辑: 选最大 4，剩余 2，选两个 1 -> 组合 {4, 1, 1}，共 3 枚
    // DP 逻辑:  选 3，剩余 3，再选 3       -> 组合 {3, 3}，   共 2 枚
    
    solveGreedy(coins2, amount2);
    solveDP(coins2, amount2);

    return 0;
}