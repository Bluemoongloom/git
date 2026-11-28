#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 数据规模 s + q <= 10^5，树的最大节点数不会超过 200005
#define MAXN 200005

// 3阶B树（2-3树）节点定义
typedef struct Node {
    int cnt;                // 当前节点的关键字数量（正常为1或2，分裂/合并瞬间可能为3或0）
    int keys[3];            // 存储关键字，多开1位方便插入分裂时暂存第3个关键字
    struct Node* child[4];  // 存储孩子指针，多开1位方便分裂时暂存第4个孩子
    struct Node* parent;    // 父节点指针，方便自底向上回溯调整
} Node;

Node* root = NULL;          // 全局根节点指针
Node* queue[MAXN];          // 用于按层序建树和层序输出的静态队列

// 创建一个新节点并初始化
Node* createNode() {
    Node* node = (Node*)malloc(sizeof(Node));
    node->cnt = 0;
    for (int i = 0; i < 3; i++) node->keys[i] = 0;
    for (int i = 0; i < 4; i++) node->child[i] = NULL;
    node->parent = NULL;
    return node;
}

// 辅助函数：判断节点是否为叶子节点（最底层节点）
bool isLeaf(Node* node) {
    return node->child[0] == NULL;
}

// 辅助函数：获取当前节点 node 是其父节点的第几个孩子（返回下标 0 ~ parent->cnt）
int getChildIndex(Node* parent, Node* node) {
    for (int i = 0; i <= parent->cnt; i++) {
        if (parent->child[i] == node) return i;
    }
    return -1;
}

// ==================== 1. 按层序构建初始 B 树 ====================
void buildTree(int m) {
    if (m == 0) {
        root = NULL;
        return;
    }

    int head = 0, tail = 0;

    // 读入第一个节点作为根节点
    root = createNode();
    scanf("%d", &root->cnt);
    for (int i = 0; i < root->cnt; i++) {
        scanf("%d", &root->keys[i]);
    }
    queue[tail++] = root;

    int read_count = 1; // 已经读取的节点总数
    while (head < tail && read_count < m) {
        Node* curr = queue[head++];
        // 当前节点有 curr->cnt 个关键字，则有 curr->cnt + 1 个孩子
        for (int i = 0; i <= curr->cnt && read_count < m; i++) {
            Node* ch = createNode();
            scanf("%d", &ch->cnt);
            for (int j = 0; j < ch->cnt; j++) {
                scanf("%d", &ch->keys[j]);
            }
            ch->parent = curr;
            curr->child[i] = ch;
            queue[tail++] = ch;
            read_count++;
        }
    }
}

// ==================== 2. 查找操作 ====================
// 在树中查找关键字 x，若找到返回所在节点指针，并通过 *pos 返回其在 keys 中的下标；否则返回 NULL
Node* searchKey(int x, int* pos) {
    Node* curr = root;
    while (curr != NULL) {
        int i = 0;
        while (i < curr->cnt && x > curr->keys[i]) {
            i++;
        }
        if (i < curr->cnt && x == curr->keys[i]) {
            *pos = i;
            return curr;
        }
        curr = curr->child[i];
    }
    return NULL;
}

// ==================== 3. 插入操作 ====================
void insertKey(int x) {
    // 情况 1：树为空，直接创建根节点
    if (root == NULL) {
        root = createNode();
        root->cnt = 1;
        root->keys[0] = x;
        return;
    }

    // 情况 2：查重，若已存在则忽略本次操作
    int dummy;
    if (searchKey(x, &dummy) != NULL) return;

    // 向下查找到对应的叶子节点
    Node* curr = root;
    while (!isLeaf(curr)) {
        int i = 0;
        while (i < curr->cnt && x > curr->keys[i]) {
            i++;
        }
        curr = curr->child[i];
    }

    // 将 x 按升序插入到叶子节点 curr 中
    int i = curr->cnt - 1;
    while (i >= 0 && curr->keys[i] > x) {
        curr->keys[i + 1] = curr->keys[i];
        i--;
    }
    curr->keys[i + 1] = x;
    curr->cnt++;

    // 若节点出现 3 个关键字，自底向上执行分裂
    while (curr->cnt == 3) {
        int midKey = curr->keys[1]; // 中间关键字准备提升

        // 创建右兄弟节点，承接原节点的第 3 个关键字和后 2 个孩子
        Node* rightNode = createNode();
        rightNode->cnt = 1;
        rightNode->keys[0] = curr->keys[2];
        rightNode->child[0] = curr->child[2];
        rightNode->child[1] = curr->child[3];
        if (rightNode->child[0] != NULL) rightNode->child[0]->parent = rightNode;
        if (rightNode->child[1] != NULL) rightNode->child[1]->parent = rightNode;

        // 原节点作为左节点，保留第 1 个关键字和前 2 个孩子
        curr->cnt = 1;
        curr->keys[1] = curr->keys[2] = 0;
        curr->child[2] = curr->child[3] = NULL;

        // 如果分裂的是根节点，需要创建一个新的根节点
        if (curr->parent == NULL) {
            Node* newRoot = createNode();
            newRoot->cnt = 1;
            newRoot->keys[0] = midKey;
            newRoot->child[0] = curr;
            newRoot->child[1] = rightNode;
            curr->parent = newRoot;
            rightNode->parent = newRoot;
            root = newRoot;
            break;
        } else {
            // 将 midKey 和 rightNode 插入到父节点中
            Node* p = curr->parent;
            rightNode->parent = p;
            int idx = getChildIndex(p, curr); // curr 在父节点中的位置

            // 父节点中 idx 之后的关键字和孩子整体右移一位
            for (int j = p->cnt - 1; j >= idx; j--) {
                p->keys[j + 1] = p->keys[j];
            }
            for (int j = p->cnt; j >= idx + 1; j--) {
                p->child[j + 1] = p->child[j];
            }

            p->keys[idx] = midKey;
            p->child[idx + 1] = rightNode;
            p->cnt++;

            // 继续向上检查父节点是否需要分裂
            curr = p;
        }
    }
}

// ==================== 4. 删除操作 ====================
void deleteKey(int x) {
    int pos;
    Node* target = searchKey(x, &pos);
    // 若 x 不存在，忽略本次操作
    if (target == NULL) return;

    // 情况二：x 位于最底层以上的非叶节点
    if (!isLeaf(target)) {
        // 找到 x 右侧孩子所指子树中的最小关键字（一直往最左走）
        Node* succ = target->child[pos + 1];
        while (!isLeaf(succ)) {
            succ = succ->child[0];
        }
        // 用后继关键字替换 x，并将待删除节点转移到最底层的 succ
        target->keys[pos] = succ->keys[0];
        target = succ;
        pos = 0;
    }

    // 情况一：在最底层节点 target 中直接移除下标为 pos 的关键字
    for (int i = pos; i < target->cnt - 1; i++) {
        target->keys[i] = target->keys[i + 1];
    }
    target->keys[target->cnt - 1] = 0;
    target->cnt--;

    // 自底向上修复下溢（当非根节点关键字数量变为 0 时）
    Node* curr = target;
    while (curr != root && curr->cnt == 0) {
        Node* p = curr->parent;
        int idx = getChildIndex(p, curr);

        Node* leftBro = (idx > 0) ? p->child[idx - 1] : NULL;
        Node* rightBro = (idx < p->cnt) ? p->child[idx + 1] : NULL;

        // 2. 旋转借位（两侧都能借时，优先向左借）
        if (leftBro != NULL && leftBro->cnt == 2) {
            // 父节点分隔关键字 p->keys[idx - 1] 下移到 curr
            curr->keys[0] = p->keys[idx - 1];
            curr->cnt = 1;
            // 左兄弟最大关键字 leftBro->keys[1] 上移到父节点
            p->keys[idx - 1] = leftBro->keys[1];

            // 若是非叶节点，将左兄弟最右侧的孩子移到 curr 最左端
            if (!isLeaf(curr)) {
                curr->child[1] = curr->child[0];
                curr->child[0] = leftBro->child[2];
                if (curr->child[0] != NULL) curr->child[0]->parent = curr;
                leftBro->child[2] = NULL;
            }
            leftBro->keys[1] = 0;
            leftBro->cnt = 1;
            break; // 借位成功，树恢复平衡，结束循环
        } 
        else if (rightBro != NULL && rightBro->cnt == 2) {
            // 父节点分隔关键字 p->keys[idx] 下移到 curr
            curr->keys[0] = p->keys[idx];
            curr->cnt = 1;
            // 右兄弟最小关键字 rightBro->keys[0] 上移到父节点
            p->keys[idx] = rightBro->keys[0];

            // 右兄弟剩余关键字和孩子左移
            rightBro->keys[0] = rightBro->keys[1];
            rightBro->keys[1] = 0;
            rightBro->cnt = 1;

            // 若是非叶节点，将右兄弟最左侧的孩子移到 curr 最右端
            if (!isLeaf(curr)) {
                curr->child[1] = rightBro->child[0];
                if (curr->child[1] != NULL) curr->child[1]->parent = curr;
                rightBro->child[0] = rightBro->child[1];
                rightBro->child[1] = rightBro->child[2];
                rightBro->child[2] = NULL;
            }
            break; // 借位成功，结束循环
        }
        // 3. 合并（相邻兄弟都只有 1 个关键字）
        else {
            if (leftBro != NULL) {
                // 优先与左兄弟合并：保留 leftBro，将父节点分隔关键字合入 leftBro
                leftBro->keys[1] = p->keys[idx - 1];
                leftBro->cnt = 2;

                // 若是非叶节点，将 curr 仅剩的 1 个孩子拼到 leftBro 最右侧
                if (!isLeaf(curr)) {
                    leftBro->child[2] = curr->child[0];
                    if (leftBro->child[2] != NULL) leftBro->child[2]->parent = leftBro;
                }

                // 父节点移除分隔关键字 p->keys[idx - 1] 及指向 curr 的指针
                for (int i = idx - 1; i < p->cnt - 1; i++) {
                    p->keys[i] = p->keys[i + 1];
                }
                p->keys[p->cnt - 1] = 0;

                for (int i = idx; i < p->cnt; i++) {
                    p->child[i] = p->child[i + 1];
                }
                p->child[p->cnt] = NULL;
                p->cnt--;

                free(curr); // 释放空节点内存
                curr = p;   // 继续向上检查父节点是否变空
            } 
            else if (rightBro != NULL) {
                // 左兄弟不存在，与右兄弟合并：保留 curr，按「父分隔字、右兄弟字」合入
                curr->keys[0] = p->keys[idx];
                curr->keys[1] = rightBro->keys[0];
                curr->cnt = 2;

                // 若是非叶节点，将 rightBro 的 2 个孩子按顺序拼到 curr 右侧
                if (!isLeaf(curr)) {
                    curr->child[1] = rightBro->child[0];
                    curr->child[2] = rightBro->child[1];
                    if (curr->child[1] != NULL) curr->child[1]->parent = curr;
                    if (curr->child[2] != NULL) curr->child[2]->parent = curr;
                }

                // 父节点移除分隔关键字 p->keys[idx] 及指向 rightBro 的指针
                for (int i = idx; i < p->cnt - 1; i++) {
                    p->keys[i] = p->keys[i + 1];
                }
                p->keys[p->cnt - 1] = 0;

                for (int i = idx + 1; i < p->cnt; i++) {
                    p->child[i] = p->child[i + 1];
                }
                p->child[p->cnt] = NULL;
                p->cnt--;

                free(rightBro); // 释放被合并的右兄弟内存
                curr = p;       // 继续向上检查父节点是否变空
            }
        }
    }

    // 根节点调整：若根节点变空
    if (root != NULL && root->cnt == 0) {
        Node* oldRoot = root;
        if (root->child[0] != NULL) {
            // 仅剩一个孩子，该孩子成为新根（树高减1）
            root = root->child[0];
            root->parent = NULL;
        } else {
            // 没有孩子，整棵树变为空树
            root = NULL;
        }
        free(oldRoot);
    }
}

// ==================== 5. 层序遍历输出 ====================
void printTree() {
    if (root == NULL) {
        printf("0\n");
        return;
    }

    int head = 0, tail = 0;
    queue[tail++] = root;

    // 先通过 BFS 收集所有节点到 queue 数组中，tail 即为最终节点总数
    while (head < tail) {
        Node* curr = queue[head++];
        if (!isLeaf(curr)) {
            for (int i = 0; i <= curr->cnt; i++) {
                queue[tail++] = curr->child[i];
            }
        }
    }

    // 第一行输出最终的节点数
    printf("%d\n", tail);
    // 按层序格式输出每个节点
    for (int i = 0; i < tail; i++) {
        printf("%d", queue[i]->cnt);
        for (int j = 0; j < queue[i]->cnt; j++) {
            printf(" %d", queue[i]->keys[j]);
        }
        printf("\n");
    }
}

int main() {
    int m;
    // 读取初始节点数并建树
    if (scanf("%d", &m) != 1) return 0;
    buildTree(m);

    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        char op;
        int x;
        // 注意 %c 前面的空格，用于跳过换行符和空白字符
        scanf(" %c %d", &op, &x);
        if (op == 'I') {
            insertKey(x);
        } else if (op == 'D') {
            deleteKey(x);
        }
    }

    // 输出最终结果
    printTree();
    return 0;
}