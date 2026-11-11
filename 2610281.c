#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 4000

typedef struct TreeNode {
    int val;
    struct TreeNode *left, *right;
} TreeNode;

typedef struct QNode {
    TreeNode* p;
    long long id;
} QNode;

QNode q[MAX];
int front = 0, rear = 0;

void enq(TreeNode* t, long long id) {
    q[rear].p = t;
    q[rear].id = id;
    rear++;
}

QNode deq() {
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
        enq(root, 1);
    }
    idx++;

    while (!empty() && idx < cnt) {
        QNode curQ = deq();
        TreeNode* cur = curQ.p;
        if (strcmp(data[idx], "n") != 0) {
            cur->left = newNode(atoi(data[idx]));
            enq(cur->left, curQ.id * 2);
        }
        idx++;
        if (idx >= cnt) break;
        if (strcmp(data[idx], "n") != 0) {
            cur->right = newNode(atoi(data[idx]));
            enq(cur->right, curQ.id * 2 + 1);
        }
        idx++;
    }

    front = rear = 0;
    long long maxWid = 0;
    if (root != NULL) {
        enq(root, 1);
    }
    while (!empty()) {
        int sz = rear - front;
        long long leftId = q[front].id;
        long long rightId;
        for (int i = 0; i < sz; i++) {
            QNode u = deq();
            rightId = u.id;
            if (u.p->left) {
                enq(u.p->left, u.id * 2);
            }
            if (u.p->right) {
                enq(u.p->right, u.id * 2 + 1);
            }
        }
        long long wid = rightId - leftId + 1;
        if (wid > maxWid) {
            maxWid = wid;
        }
    }
    printf("%lld\n", maxWid);
    return 0;
}
