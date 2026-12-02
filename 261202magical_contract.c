#include <stdio.h>

// 定义并查集数组，用来记录每只小蓝鲸（'a' 到 'z'，共26个）的“老大”（根节点）
int parent[26];

// 初始化并查集：一开始每只小蓝鲸各自为战，自己的老大就是自己
void init() {
    for (int i = 0; i < 26; i++) {
        parent[i] = i;
    }
}

// 查找函数（带路径压缩）：寻找编号为 x 的小蓝鲸所属阵营的最终“老大”
int find(int x) {
    // 如果 x 的上级不是它自己，说明它上面还有老大
    if (parent[x] != x) {
        // 递归寻找最终老大，并顺便把自己的上级直接改成最终老大（路径压缩，提高后续查询效率）
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

// 合并函数：将编号为 x 和 y 的两只小蓝鲸合并到同一个阵营
void unite(int x, int y) {
    int rootX = find(x); // 找到 x 阵营的老大
    int rootY = find(y); // 找到 y 阵营的老大
    // 如果两者的老大不同，说明还不在同一阵营，让其中一个老大归顺另一个老大即可
    if (rootX != rootY) {
        parent[rootX] = rootY;
    }
}

int main() {
    int m;
    // 读取契约的数量 m
    if (scanf("%d", &m) != 1) {
        return 0;
    }

    // 题目说明 m <= 500，每条契约长度为 4（例如 "a==b"），加上字符串结束符 '\0'，开 505x10 的二维数组足够存下
    char contracts[505][10];
    
    // 初始化 26 个字母的并查集
    init();

    // 第一步：读取所有契约，并优先处理所有的绑定契约（"=="）
    for (int i = 0; i < m; i++) {
        scanf("%s", contracts[i]);
        
        // 字符串格式固定为：第0位是字母1，第1位是'='或'!'，第2位是'='，第3位是字母2
        if (contracts[i][1] == '=') {
            int whale1 = contracts[i][0] - 'a'; // 将小写字母转换为 0~25 的数字索引
            int whale2 = contracts[i][3] - 'a';
            unite(whale1, whale2); // 签订绑定契约，合并到同一阵营
        }
    }

    // 第二步：所有阵营合并完成后，再检查所有的禁止契约（"!="）是否产生冲突
    for (int i = 0; i < m; i++) {
        if (contracts[i][1] == '!') {
            int whale1 = contracts[i][0] - 'a';
            int whale2 = contracts[i][3] - 'a';
            
            // 如果两只小蓝鲸的老大是同一个，说明它们已经在同一阵营了，与禁止契约矛盾
            if (find(whale1) == find(whale2)) {
                printf("false\n");
                return 0; // 发现矛盾，直接结束程序
            }
        }
    }

    // 遍历完所有禁止契约都没有发现矛盾，说明全部契约可以同时成立
    printf("true\n");
    return 0;
}