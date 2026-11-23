#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *left;
    struct Node *right;
} Node;

/* 创建新节点 */
Node* createNode(int val) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* 
   根据层序遍历建立二叉树
   -1 表示空节点
*/
Node* buildTree(int a[], int n) {
    if (n == 0 || a[0] == -1)
        return NULL;

    Node *root = createNode(a[0]);

    /* 队列，保存已经建立的非空节点 */
    Node **queue = (Node**)malloc(n * sizeof(Node*));
    int front = 0;
    int rear = 0;

    queue[rear++] = root;

    int i = 1;

    while (front < rear && i < n) {
        Node *cur = queue[front++];

        /* 左孩子 */
        if (i < n && a[i] != -1) {
            cur->left = createNode(a[i]);
            queue[rear++] = cur->left;
        }
        i++;

        /* 右孩子 */
        if (i < n && a[i] != -1) {
            cur->right = createNode(a[i]);
            queue[rear++] = cur->right;
        }
        i++;
    }

    free(queue);
    return root;
}

/*
   判断是不是二叉搜索树

   所有节点必须满足：
   left < root < right

   用 long long 的上下界避免边界问题
*/
int isBST(Node *root, long long min, long long max) {
    if (root == NULL)
        return 1;

    if (root->val <= min || root->val >= max)
        return 0;

    return isBST(root->left, min, root->val) &&
           isBST(root->right, root->val, max);
}

/*
   求树高，同时检查 AVL

   返回：
   - 正数：当前子树高度
   - -1：当前子树不是 AVL 树
*/
int getHeight(Node *root) {
    if (root == NULL)
        return 0;

    int leftHeight = getHeight(root->left);
    if (leftHeight == -1)
        return -1;

    int rightHeight = getHeight(root->right);
    if (rightHeight == -1)
        return -1;

    /* AVL 条件：左右子树高度差不能超过 1 */
    if (abs(leftHeight - rightHeight) > 1)
        return -1;

    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/* 释放树 */
void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n;
    scanf("%d", &n);

    int *a = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    /* 建树 */
    Node *root = buildTree(a, n);

    /* 判断 BST */
    int bst = isBST(root, -10000000000LL, 10000000000LL);

    /* 判断 AVL */
    int avl = (getHeight(root) != -1);

    if (bst && avl)
        printf("yes\n");
    else
        printf("no\n");

    freeTree(root);
    free(a);

    return 0;
}