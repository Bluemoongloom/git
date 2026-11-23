#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL

// 二分查找：找到第一个大于等于 x 的位置
int lowerBound(int a[], int n, int x) {
    int left = 0;
    int right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (a[mid] < x) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return left;
}

// 求两个整数的绝对值之差
long long distance(int x, int y) {
    return llabs((long long)x - y);
}

int main() {
    int n;
    scanf("%d", &n);

    int a[100005];
    int b[100005];

    // 输入当前亮度
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // 输入期望亮度
    for (int i = 0; i < n; i++) {
        scanf("%d", &b[i]);
    }

    long long sum = 0;

    // 计算原来的总偏差
    for (int i = 0; i < n; i++) {
        sum += distance(a[i], b[i]);
    }

    long long maxGain = 0;

    // 枚举每一盏信号灯
    for (int i = 0; i < n; i++) {

        // 找到第一个大于等于 b[i] 的位置
        int pos = lowerBound(a, n, b[i]);

        long long best = 1000000000000000000LL;

        // 检查右边的数
        if (pos < n) {
            long long d = distance(a[pos], b[i]);
            if (d < best) {
                best = d;
            }
        }

        // 检查左边的数
        if (pos > 0) {
            long long d = distance(a[pos - 1], b[i]);
            if (d < best) {
                best = d;
            }
        }

        // 计算修改当前信号灯能够减少多少偏差
        long long gain = distance(a[i], b[i]) - best;

        // 更新最大收益
        if (gain > maxGain) {
            maxGain = gain;
        }
    }

    // 最小偏差和
    long long ans = sum - maxGain;

    printf("%lld\n", ans % MOD);

    return 0;
}