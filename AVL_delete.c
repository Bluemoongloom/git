
#include <stdio.h>
#include <stdlib.h>

// 1. AVL树节点
typedef struct TreeNode {
    int key;
    int height;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// 2. 获取节点高度
int height(TreeNode *root) {
    if (root == NULL)
        return 0;
    return root->height;
}

// 3. 计算平衡因子
int balanceFactor(TreeNode *root) {
    if (root == NULL)
        return 0;
    return height(root->left) - height(root->right);
}

// 4. 更新节点高度
void updateHeight(TreeNode *root) {
    if (root != NULL) {
        int lh = height(root->left);
        int rh = height(root->right);
        root->height = 1 + (lh > rh ? lh : rh);
    }
}

// 5. 左旋
TreeNode *leftRotate(TreeNode *x) {
    TreeNode *y = x->right;
    TreeNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// 6. 右旋
TreeNode *rightRotate(TreeNode *y) {
    TreeNode *x = y->left;
    TreeNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// 7. AVL树平衡调整
TreeNode *rebalance(TreeNode *root) {
    if (root == NULL)
        return NULL;

    updateHeight(root);

    int bf = balanceFactor(root);

    // LL型
    if (bf > 1 && balanceFactor(root->left) >= 0)
        return rightRotate(root);

    // LR型
    if (bf > 1 && balanceFactor(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR型
    if (bf < -1 && balanceFactor(root->right) <= 0)
        return leftRotate(root);

    // RL型
    if (bf < -1 && balanceFactor(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// 8. 找右子树最小节点
TreeNode *findMin(TreeNode *root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

// 9. 按照键值删除节点
TreeNode *deleteKey(TreeNode *root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->key) {
        root->left = deleteKey(root->left, key);
    }
    else if (key > root->key) {
        root->right = deleteKey(root->right, key);
    }
    else {
        // 找到了要删除的节点

        // 情况1：没有左孩子
        if (root->left == NULL) {
            TreeNode *temp = root->right;
            free(root);
            return temp;
        }

        // 情况2：没有右孩子
        if (root->right == NULL) {
            TreeNode *temp = root->left;
            free(root);
            return temp;
        }

        // 情况3：左右孩子都存在
        TreeNode *S = findMin(root->right);

        // 用后继节点的值替换当前节点
        root->key = S->key;

        // 删除原来的后继节点
        root->right = deleteKey(root->right, S->key);
    }

    // 删除后重新调整平衡
    return rebalance(root);
}

// 10. 课件中的删除函数接口
TreeNode *Delete(TreeNode *Root, TreeNode *N) {
    if (Root == NULL || N == NULL)
        return Root;

    return deleteKey(Root, N->key);
}
