#include <stdio.h>   // 标准输入输出库（提供 scanf, printf）
#include <stdlib.h>  // 标准库
#include <stdbool.h> // 布尔类型支持（提供 bool, true, false）

#define MAXN 200005  // 题目最多插入 10^5 个数，分裂产生的所有节点总数不会超过 2*n

// 3阶 B树（2-3树）节点结构体
typedef struct Node {
    int cnt;            // 当前节点包含的关键字数量（正常为 1 或 2，临时溢出分裂时为 3）
    int key[3];         // 关键字数组（正常最多存 2 个，多开 1 个空间方便放入第 3 个后再分裂）
    struct Node* ch[4]; // 孩子指针数组（正常最多 3 个孩子，多开 1 个空间方便分裂前临时挂载 4 个孩子）
} Node;

Node pool[MAXN];  // 静态内存池：提前一次性申请所有节点内存，比反复调用 malloc 更快且不易出错
int pool_idx = 0; // 记录内存池当前已分配到的下标

// 创建一个新节点：初始包含 1 个关键字 k，以及它的左右两个孩子 left 和 right
Node* new_node(int k, Node* left, Node* right) {
    Node* u = &pool[pool_idx++]; // 从内存池取出一个空闲节点
    u->cnt = 1;                  // 初始关键字个数为 1
    u->key[0] = k;               // 存入关键字 k
    u->ch[0] = left;             // 第 0 个孩子（比 k 小的子树）
    u->ch[1] = right;            // 第 1 个孩子（比 k 大的子树）
    u->ch[2] = u->ch[3] = NULL;  // 其余孩子指针置空
    return u;
}

// 查找函数：判断关键字 x 是否已经存在于以 u 为根的子树中
bool search(Node* u, int x) {
    if (!u) return false; // 走到空指针仍未找到，说明树中不存在 x

    int i = 0;
    // 在当前节点中从左向右寻找第一个“大于或等于 x”的关键字位置
    while (i < u->cnt && x > u->key[i]) i++;

    // 如果未越界且刚好等于 x，说明找到了
    if (i < u->cnt && x == u->key[i]) return true;

    // 否则顺着第 i 个孩子分支继续向下层递归查找
    return search(u->ch[i], x);
}

// 递归插入函数：将 x 插入以 u 为根的子树中
// 返回值：true 表示当前节点 u 发生了分裂；false 表示未发生分裂
// 若 u 发生分裂，通过 up_key 将中间关键字带给父节点，通过 right_child 将分裂出的新右节点带给父节点
bool insert_rec(Node* u, int x, int* up_key, Node** right_child) {
    int i = 0;
    // 找到 x 在当前节点中应插入的位置（或应继续向下递归的孩子分支）
    while (i < u->cnt && x > u->key[i]) i++;

    if (u->ch[0] == NULL) {
        // 【情况 1：到达最底层的叶子节点】（B树所有叶子在同一层，没有第 0 个孩子即无任何孩子）
        // 将下标 i 及之后的关键字整体右移一格，为新关键字腾出位置
        for (int j = u->cnt; j > i; j--) {
            u->key[j] = u->key[j - 1];
        }
        u->key[i] = x; // 按升序插入 x
        u->cnt++;      // 当前节点关键字数量加 1
    } else {
        // 【情况 2：当前是非叶子节点】
        int child_up;      // 用于接收孩子分裂后向上提升的关键字
        Node* child_right; // 用于接收孩子分裂后产生的新右节点

        // 继续向第 i 个孩子递归插入；若孩子未分裂，则当前节点也不受影响，直接向上返回 false
        if (!insert_rec(u->ch[i], x, &child_up, &child_right)) {
            return false;
        }

        // 若孩子发生了分裂，将提升上来的关键字和分裂出的新右节点插入当前节点 u
        // 将下标 i 及之后的关键字、下标 i+1 及之后的孩子指针整体右移一格
        for (int j = u->cnt; j > i; j--) {
            u->key[j] = u->key[j - 1];
            u->ch[j + 1] = u->ch[j];
        }
        u->key[i] = child_up;       // 放入孩子提升上来的中间关键字
        u->ch[i + 1] = child_right; // 新分裂出的右节点挂载到 child_up 的右侧
        u->cnt++;                   // 当前节点关键字数量加 1
    }

    // 【检查是否溢出】：若当前节点关键字达到 3 个，触发分裂规则
    if (u->cnt == 3) {
        *up_key = u->key[1]; // 中间关键字（下标 1）提升给父节点
        // 较大的关键字（下标 2）与后两个孩子（ch[2], ch[3]）组成新的右节点
        *right_child = new_node(u->key[2], u->ch[2], u->ch[3]);

        // 较小的关键字（下标 0）与前两个孩子（ch[0], ch[1]）留在原节点 u
        u->cnt = 1;                 // 关键字数量恢复为 1
        u->ch[2] = u->ch[3] = NULL; // 清空已划归右节点的孩子指针
        return true;                // 通知父节点：当前节点已分裂
    }

    return false; // 未达到 3 个关键字，无需分裂
}

// 插入总入口：向整棵树插入 x，并返回调整后的新根节点
Node* insert(Node* root, int x) {
    if (search(root, x)) return root;          // 规则：若编号已存在，直接忽略
    if (!root) return new_node(x, NULL, NULL); // 规则：若树为空，直接创建根节点

    int up_key;
    Node* right_child;
    // 若根节点也发生分裂，则用提升上来的 up_key 创建一个全新的根节点
    if (insert_rec(root, x, &up_key, &right_child)) {
        return new_node(up_key, root, right_child);
    }
    return root; // 根节点未分裂，树根保持不变
}

Node* q[MAXN]; // BFS 队列，用于按层序存放所有节点指针

// 层序遍历（BFS）并按题目格式输出
void bfs(Node* root) {
    // 特判：若树为空（n = 0），只输出一行 0
    if (!root) {
        printf("0\n");
        return;
    }

    int head = 0, tail = 0; // 队列的头指针与尾指针
    q[tail++] = root;       // 根节点入队

    while (head < tail) {
        Node* u = q[head++]; // 取出队头节点（仅后移 head 指针，节点保留在数组 q 中方便后续输出）
        if (u->ch[0] != NULL) { // 非叶子节点将所有孩子按从左到右顺序入队
            for (int i = 0; i <= u->cnt; i++) { // k 个关键字对应 k+1 个孩子（下标 0 到 cnt）
                q[tail++] = u->ch[i];
            }
        }
    }

    // 遍历结束后，队尾指针 tail 的值恰好等于树的总节点数 m
    printf("%d\n", tail);
    // 数组中 q[0 ... tail-1] 已经按“从上到下、同一层从左到右”排好序，直接遍历打印即可
    for (int i = 0; i < tail; i++) {
        printf("%d", q[i]->cnt); // 先输出当前节点的关键字数量
        for (int j = 0; j < q[i]->cnt; j++) {
            printf(" %d", q[i]->key[j]); // 再按升序输出每个关键字
        }
        printf("\n");
    }
}

int main() {
    int n, x;
    if (scanf("%d", &n) != 1) return 0; // 读入初始编号数量 n

    Node* root = NULL; // 初始化空树
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);        // 依次读入每个档案编号
        root = insert(root, x); // 插入 B 树并更新根节点
    }

    bfs(root); // 输出建成的 B 树
    return 0;
}