#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 4000

typedef struct TreeNode {
    int val;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode* q[MAX];
int front = 0, rear = 0;
int ans = 0;

void enq(TreeNode* t) {
    q[rear++] = t;
}
TreeNode* deq() {
    return q[front++];
}
int empty() {
    return front == rear;
}

TreeNode* newNode(int v) {
    TreeNode* p = (TreeNode*)malloc(sizeof(TreeNode));
    p->val = v;
    p->left = p->right = NULL;
    return p;
}

int dfs(TreeNode* root) {
    if (root == NULL) return 0;
    int leftLen = dfs(root->left);
    int rightLen = dfs(root->right);

    int l = 0, r = 0;
    if (root->left != NULL && root->left->val == root->val) {
        l = leftLen + 1;
    }
    if (root->right != NULL && root->right->val == root->val) {
        r = rightLen + 1;
    }
    if (l + r > ans) {
        ans = l + r;
    }
    return l > r ? l : r;
}

int main() {
    char buf[20];
    char data[MAX][20];
    int cnt = 0;
    while (scanf("%s", buf) == 1) {
        strcpy(data[cnt++], buf);
    }

    TreeNode* root = NULL;
    int idx = 0;
    if (strcmp(data[idx], "n") != 0) {
        root = newNode(atoi(data[idx]));
        enq(root);
    }
    idx++;

    while (!empty() && idx < cnt) {
        TreeNode* cur = deq();
        if (strcmp(data[idx], "n") != 0) {
            cur->left = newNode(atoi(data[idx]));
            enq(cur->left);
        }
        idx++;
        if (idx >= cnt) break;
        if (strcmp(data[idx], "n") != 0) {
            cur->right = newNode(atoi(data[idx]));
            enq(cur->right);
        }
        idx++;
    }

    ans = 0;
    dfs(root);
    printf("%d\n", ans);
    return 0;
}
