
#include <stdio.h>
#include <stdlib.h>

int low[100005], high[100005];
int lsize = 0, hsize = 0;

// 大根堆：插入
void pushLow(int x) {
    int i = ++lsize;
    while (i > 1 && low[i / 2] < x) {
        low[i] = low[i / 2];
        i /= 2;
    }
    low[i] = x;
}

// 大根堆：删除堆顶
int popLow() {
    int ans = low[1];
    int x = low[lsize--];
    int i = 1, child;

    while (i * 2 <= lsize) {
        child = i * 2;
        if (child + 1 <= lsize &&
            low[child + 1] > low[child])
            child++;

        if (low[child] <= x) break;

        low[i] = low[child];
        i = child;
    }

    if (lsize > 0) low[i] = x;
    return ans;
}

// 小根堆：插入
void pushHigh(int x) {
    int i = ++hsize;
    while (i > 1 && high[i / 2] > x) {
        high[i] = high[i / 2];
        i /= 2;
    }
    high[i] = x;
}

// 小根堆：删除堆顶
int popHigh() {
    int ans = high[1];
    int x = high[hsize--];
    int i = 1, child;

    while (i * 2 <= hsize) {
        child = i * 2;
        if (child + 1 <= hsize &&
            high[child + 1] < high[child])
            child++;

        if (high[child] >= x) break;

        high[i] = high[child];
        i = child;
    }

    if (hsize > 0) high[i] = x;
    return ans;
}

int main() {
    int n, x;
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        scanf("%d", &x);

        // 插入元素
        if (lsize == 0 || x <= low[1])
            pushLow(x);
        else
            pushHigh(x);

        // 调整两个堆的大小
        if (lsize > hsize + 1) {
            pushHigh(popLow());
        }

        if (lsize < hsize) {
            pushLow(popHigh());
        }

        // 奇数天输出中位数
        if (i % 2 == 1) {
            printf("%d\n", low[1]);
        }
    }

    return 0;
}
