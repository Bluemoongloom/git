#include <stdio.h>
#include <stdbool.h>

// n 最大为 10^5，每次分裂最多增加 1 个节点，总节点数不超过 2*n，开 250005 足够
#define MAX_NODES 250005

// B+ 树节点结构体定义
typedef struct {
    int cnt;            // 当前节点包含的关键字数量（正常为 1~3，临时分裂时可达 4）
    int keys[4];        // 存储关键字（升序排列）。叶子节点存档案编号，非叶子节点存对应子树的最大编号
    int ch[4];          // 存储子节点的下标（仅非叶子节点有效）
    bool is_leaf;       // 标记是否为叶子节点
} Node;

Node tree[MAX_NODES];   // 静态节点池
int tot_nodes = 0;      // 当前已分配的节点总数
int root = 0;           // 根节点下标（0 表示空树）
int queue[MAX_NODES];   // 用于层序遍历（BFS）的队列

// 创建一个新节点并返回其在 tree 数组中的下标
int new_node(bool is_leaf) {
    int id = ++tot_nodes;
    tree[id].cnt = 0;
    tree[id].is_leaf = is_leaf;
    return id;
}

// 获取以 u 为根的子树中的最大档案编号
// 因为每个节点的最后一个关键字始终是该子树的最大值，直接返回 keys[cnt - 1] 即可
int get_max(int u) {
    return tree[u].keys[tree[u].cnt - 1];
}

/**
 * 递归向以 u 为根的子树中插入档案编号 val
 * @param u   当前访问的节点下标
 * @param val 待插入的档案编号
 * @return    若当前节点 u 发生分裂，返回分裂出的新右节点下标；否则返回 0
 */
int insert(int u, int val) {
    // ================= 情况 1：当前节点是叶子节点 =================
    if (tree[u].is_leaf) {
        // 规则 2：检查编号是否已存在，若存在则忽略本次插入
        for (int i = 0; i < tree[u].cnt; i++) {
            if (tree[u].keys[i] == val) {
                return 0; 
            }
        }

        // 将 val 按升序插入到 keys 数组中
        int pos = tree[u].cnt;
        while (pos > 0 && tree[u].keys[pos - 1] > val) {
            tree[u].keys[pos] = tree[u].keys[pos - 1];
            pos--;
        }
        tree[u].keys[pos] = val;
        tree[u].cnt++;

        // 规则 2：若叶子节点出现 4 个编号，则分裂成两个叶子
        if (tree[u].cnt == 4) {
            int right = new_node(true);
            // 后两个编号放入右叶子
            tree[right].keys[0] = tree[u].keys[2];
            tree[right].keys[1] = tree[u].keys[3];
            tree[right].cnt = 2;
            // 前两个编号留在左叶子（即原节点 u）
            tree[u].cnt = 2;
            return right; // 返回新分裂出的右节点给父节点处理
        }
        return 0; // 未发生分裂
    }

    // ================= 情况 2：当前节点是非叶子节点 =================
    // 规则 1：寻找第一个大于或等于 val 的索引关键字，若都小于 val 则选最右侧孩子
    int idx = 0;
    while (idx < tree[u].cnt - 1 && tree[u].keys[idx] < val) {
        idx++;
    }

    // 递归向选中的第 idx 个孩子插入 val
    int split_child = insert(tree[u].ch[idx], val);

    // 规则 3：无论孩子是否分裂，其子树的最大编号可能因插入新值而变大，需更新对应的索引关键字
    tree[u].keys[idx] = get_max(tree[u].ch[idx]);

    // 如果子节点发生了分裂，需要将分裂出的右孩子 split_child 插入到当前节点 u 中
    if (split_child != 0) {
        // 将 idx 之后的关键字和孩子指针整体后移一位，腾出 idx + 1 的位置
        for (int i = tree[u].cnt; i > idx + 1; i--) {
            tree[u].keys[i] = tree[u].keys[i - 1];
            tree[u].ch[i] = tree[u].ch[i - 1];
        }
        // 在 idx + 1 处放入新右孩子及其子树最大编号
        tree[u].ch[idx + 1] = split_child;
        tree[u].keys[idx + 1] = get_max(split_child);
        tree[u].cnt++;

        // 规则 3：若非叶子节点因此有了 4 个孩子，继续向上分裂
        if (tree[u].cnt == 4) {
            int right = new_node(false);
            // 后两个孩子及对应索引归右节点
            tree[right].keys[0] = tree[u].keys[2];
            tree[right].ch[0] = tree[u].ch[2];
            tree[right].keys[1] = tree[u].keys[3];
            tree[right].ch[1] = tree[u].ch[3];
            tree[right].cnt = 2;
            // 前两个孩子及对应索引留给左节点（原节点 u）
            tree[u].cnt = 2;
            return right; // 返回新分裂出的右节点给更上层的父节点
        }
    }

    return 0; // 未发生分裂
}

int main() {
    int n;
    // 读取档案编号数量 n
    if (scanf("%d", &n) != 1) return 0;

    // 特判空树情况：若 n == 0，输出 0 并结束
    if (n == 0) {
        printf("0\n");
        return 0;
    }

    // 逐个读取档案编号并插入 B+ 树
    for (int i = 0; i < n; i++) {
        int val;
        scanf("%d", &val);

        // 规则 1：若树为空，先创建一个叶子作为根
        if (root == 0) {
            root = new_node(true);
            tree[root].keys[0] = val;
            tree[root].cnt = 1;
        } else {
            // 向根节点插入，若根节点发生分裂，触发规则 4
            int split_root = insert(root, val);
            if (split_root != 0) {
                // 规则 4：创建一个新的非叶子根节点，连接分裂后的左右两棵子树
                int new_root = new_node(false);
                tree[new_root].ch[0] = root;
                tree[new_root].keys[0] = get_max(root);
                tree[new_root].ch[1] = split_root;
                tree[new_root].keys[1] = get_max(split_root);
                tree[new_root].cnt = 2;
                root = new_root; // 更新全局根指针
            }
        }
    }

    // 使用队列进行层序遍历（BFS）
    int head = 0, tail = 0;
    queue[tail++] = root;

    while (head < tail) {
        int u = queue[head++];
        // 如果不是叶子节点，将其所有子节点按从左到右顺序入队
        if (!tree[u].is_leaf) {
            for (int i = 0; i < tree[u].cnt; i++) {
                queue[tail++] = tree[u].ch[i];
            }
        }
    }

    // 第一行输出建成后的总节点数 m（即队列长度 tail）
    printf("%d\n", tail);

    // 接下来 m 行按层序输出每个节点的关键字数量及升序关键字
    for (int i = 0; i < tail; i++) {
        int u = queue[i];
        printf("%d", tree[u].cnt);
        for (int j = 0; j < tree[u].cnt; j++) {
            printf(" %d", tree[u].keys[j]);
        }
        printf("\n");
    }

    return 0;
}