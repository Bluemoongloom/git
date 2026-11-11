#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3005

typedef struct TreeNode {
    int val;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode* q[MAX];
int front = 0, rear = 0;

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

    front = rear = 0;
    int ans[MAX], anscnt = 0;
    if (root != NULL) enq(root);

    while (!empty()) {
        int sz = rear - front;
        TreeNode* last;
        for (int i = 0; i < sz; i++) {
            TreeNode* u = deq();
            last = u;
            if (u->left) enq(u->left);
            if (u->right) enq(u->right);
        }
        ans[anscnt++] = last->val;
    }

    for (int i = 0; i < anscnt; i++) {
        if (i > 0) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
