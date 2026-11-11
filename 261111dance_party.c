
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 200005

typedef struct {
    int d;
    int l, r;
} Node;

Node heap[MAXN * 2];
int top = 0;

int pre[MAXN], nxt[MAXN];
int a[MAXN];
int alive[MAXN];
char s[MAXN];

// 比较两个节点的优先级
int smaller(Node x, Node y) {
    if (x.d != y.d)
        return x.d < y.d;

    return x.l < y.l;
}

// 入堆
void push(Node x) {
    int i = ++top;

    while (i > 1 && smaller(x, heap[i / 2])) {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i] = x;
}

// 出堆
Node pop() {
    Node ans = heap[1];
    Node x = heap[top--];

    int i = 1;

    while (i * 2 <= top) {
        int child = i * 2;

        if (child + 1 <= top &&
            smaller(heap[child + 1], heap[child])) {
            child++;
        }

        if (!smaller(heap[child], x))
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = x;

    return ans;
}

// 判断两个相邻的人是否可以配对
void add(int l, int r) {
    if (l == 0 || r == 0)
        return;

    if (s[l] == s[r])
        return;

    Node x;
    x.d = abs(a[l] - a[r]);
    x.l = l;
    x.r = r;

    push(x);
}

int main() {
    int n;
    scanf("%d", &n);

    scanf("%s", s + 1);

    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);

        pre[i] = i - 1;
        nxt[i] = i + 1;

        alive[i] = 1;
    }

    // 建立初始的所有相邻可配对组合
    for (int i = 1; i < n; i++) {
        add(i, i + 1);
    }

    int ans[MAXN][2];
    int cnt = 0;

    while (top > 0) {

        // 取出当前最优组合
        Node x = pop();

        int l = x.l;
        int r = x.r;

        // 懒删除：检查组合是否仍然有效
        if (!alive[l] || !alive[r])
            continue;

        if (nxt[l] != r)
            continue;

        if (s[l] == s[r])
            continue;

        // 记录配对结果
        ans[cnt][0] = l;
        ans[cnt][1] = r;
        cnt++;

        // 找到这两个人外侧的节点
        int L = pre[l];
        int R = nxt[r];

        // 删除 l 和 r
        alive[l] = 0;
        alive[r] = 0;

        // 将前后两个节点重新连接
        nxt[L] = R;
        pre[R] = L;

        // 检查新产生的相邻组合
        if (L >= 1 && R <= n) {
            add(L, R);
        }
    }

    // 输出答案
    printf("%d\n", cnt);

    for (int i = 0; i < cnt; i++) {
        printf("%d %d\n", ans[i][0], ans[i][1]);
    }

    return 0;
}
