#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

// --------------------------------------------------
// 辅助函数：划分 (Partition)
// 作用：将数组 a[low...high] 以 a[high] 为基准点进行划分
// 返回：基准点最终所在的位置
// --------------------------------------------------
int partition(vector<int>& a, int low, int high) {
    // 1. 选择基准点 (Pivot): 这里选择最后一个元素
    int pivot = a[high]; 
    
    // 2. 初始化指针 i，i 指向小于基准点的区域的右边界
    int i = low - 1; 

    // 3. 遍历 (j)
    for (int j = low; j < high; ++j) {
        // 如果当前元素小于或等于基准点
        if (a[j] <= pivot) {
            // 扩大“小于基准点”的区域
            i++; 
            // 交换 a[i] 和 a[j]，将小于基准点的元素移到左侧
            swap(a[i], a[j]);
        }
    }
    
    // 4. 将基准点放置到正确的位置 (i+1)
    // 此时 i+1 左侧的所有元素都小于等于基准点
    swap(a[i + 1], a[high]);
    
    // 返回基准点的最终位置
    return i + 1;
}

// --------------------------------------------------
// 核心函数：快速排序 (Quicksort)
// --------------------------------------------------
void quicksort(vector<int>& a, int low, int high) {
    if (low < high) {
        // 1. 分解 (Partition)
        int pi = partition(a, low, high);

        // 2. 递归治理 (Conquer)
        // 递归排序基准点左侧的子序列
        quicksort(a, low, pi - 1);  
        
        // 递归排序基准点右侧的子序列
        quicksort(a, pi + 1, high); 
    }
    // 递归停止条件：low >= high，子数组只剩一个元素或为空
}

// 辅助函数：打印数组
void printArray(const vector<int>& a) {
    for (int val : a) {
        cout << val << " ";
    }
    cout << endl;
}

int main() {
    // 实验数据
    vector<int> data = {10, 7, 8, 9, 1, 5, 12, 3, 15, 6};
    
    cout << "=== 快速排序 (分治策略) 实验 ===" << endl;
    cout << "原始数组: ";
    printArray(data);

    // 调用快速排序
    int n = data.size();
    quicksort(data, 0, n - 1);

    cout << "排序结果: ";
    printArray(data);
    
    cout << "\n--- 算法分析 ---" << endl;
    cout << "1. 分治策略: 算法将问题分解为两个子问题（左右子数组的排序）。" << endl;
    cout << "2. 原地排序: 整个排序过程都在原数组上进行，空间复杂度为 O(logN) (栈空间)。" << endl;
    cout << "3. 时间复杂度: 最佳和平均情况为 O(N log N)，最坏情况为 O(N^2) (例如数组已经有序)。" << endl;

    return 0;
}