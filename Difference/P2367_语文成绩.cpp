#include <bits/stdc++.h>
using namespace std;

// 1. 定义常量和全局数组 (防止爆栈)
const int N = 5000010; // 题目数据范围较大，开大一点
int a[N];      // 原数组 (其实这题可以不需要 a，直接用 b 即可，但为了逻辑清晰保留)
int b[N];      // 差分数组

// 2. 核心：差分插入操作
// 逻辑：在 [l, r] 区间加上 c
void insert(int l, int r, int c) {
    b[l] += c;
    b[r + 1] -= c;
}

int main() {
    // 3. 开启 IO 优化 (蓝桥杯必备，防止 cin/cout 超时)
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, p;
    cin >> n >> p;

    // 4. 读入初始数据并构建差分数组
    // 初始时可以看作是在 [i, i] 的区间插入了数值 a[i]
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        insert(i, i, a[i]);
    }

    // 5. 处理 p 次修改操作
    while (p--) {
        int l, r, c;
        cin >> l >> r >> c;
        insert(l, r, c);
    }

    // 6. 前缀和还原：将差分数组 b 还原为最终结果
    // b[i] = b[i-1] + b[i] (即前缀和)
    int min_score = 2147483647; // 用于记录最小值 (虽然题目只让你输出，但通常比赛会求最值)
    
    for (int i = 1; i <= n; i++) {
        b[i] += b[i - 1]; // 此时 b[i] 变回了修改后的 a[i]
        
        // 题目要求输出修改后的最低分
        if (b[i] < min_score) {
            min_score = b[i];
        }
    }

    cout << min_score << endl;

    return 0;
}
