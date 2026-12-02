#include <stdio.h>

// 根据数据规模：n <= 10^4, w <= 10^4
#define MAXN 10005
#define MAXW 10005

int parent[MAXN]; // 并查集数组：记录每个展品的“老大”（父节点）
int c[MAXN];      // c[i] 表示第 i 个展品（或以 i 为根的集合）的总价格[cite: 1]
int d[MAXN];      // d[i] 表示第 i 个展品（或以 i 为根的集合）的总展览价值[cite: 1]
int dp[MAXW];     // dp[j] 表示预算为 j 时能获得的最大展览价值

// 求两个整数较大值的辅助函数
int max(int a, int b) {
    return a > b ? a : b;
}

// 并查集：查找根节点（带路径压缩优化）
int find(int x) {
    if (parent[x] == x) {
        return x; // 如果父节点是自己，说明找到了该集合的根节点
    }
    // 递归查找根节点，并将沿途节点的父节点直接设为根节点，加快后续查询
    return parent[x] = find(parent[x]);
}

// 并查集：合并两个展品所在的集合
void unite(int u, int v) {
    int root_u = find(u); // 找到 u 所在集合的根节点
    int root_v = find(v); // 找到 v 所在集合的根节点
    
    // 如果两个展品目前不在同一个集合中，则进行合并
    if (root_u != root_v) {
        parent[root_v] = root_u;       // 让 root_u 成为 root_v 的父节点
        c[root_u] += c[root_v];        // 将 root_v 集合的总价格累加到 root_u 上
        d[root_u] += d[root_v];        // 将 root_v 集合的总价值累加到 root_u 上
    }
}

int main() {
    int n, m, w;
    // 读入展品数量 n、搭配关系数量 m、小蓝鲸的预算 w[cite: 1]
    if (scanf("%d %d %d", &n, &m, &w) != 3) {
        return 0;
    }

    // 1. 初始化并查集，并读入每件展品的价格和价值[cite: 1]
    for (int i = 1; i <= n; i++) {
        parent[i] = i; // 初始时，每件展品各自独立为一个集合，父节点是自己
        scanf("%d %d", &c[i], &d[i]);
    }

    // 2. 读入 m 组搭配关系，并用并查集将它们捆绑合并[cite: 1]
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        unite(u, v);
    }

    // 3. 0-1 背包动态规划
    // 遍历所有展品编号
    for (int i = 1; i <= n; i++) {
        // 只有当 i 是某个集合的根节点时，它才代表一个完整捆绑后的“超级展品”
        // 非根节点的数据已经被合并到根节点中了，直接跳过即可
        if (parent[i] == i) {
            // 0-1 背包一维空间优化：容量 j 必须从大到小（w 到 c[i]）逆序遍历
            // 这样可以保证每个捆绑集合最多只被购买一次
            for (int j = w; j >= c[i]; j--) {
                dp[j] = max(dp[j], dp[j - c[i]] + d[i]);
            }
        }
    }

    // 输出在预算 w 内可以获得的最大总展览价值[cite: 1]
    // 因为 dp 数组初始全为 0，如果什么都买不起，自然输出 0[cite: 1]
    printf("%d\n", dp[w]);

    return 0;
}