#include <stdio.h>

int a[50005];
int n, D;

// 判断载重量为 cap 时，能否在 D 天内运完
int check(int cap) {
    int days = 1;
    int sum = 0;

    for (int i = 0; i < n; i++) {

        if (sum + a[i] <= cap) {
            sum += a[i];
        }
        else {
            days++;
            sum = a[i];
        }

        if (days > D) {
            return 0;
        }
    }

    return 1;
}

int main() {
    scanf("%d %d", &n, &D);

    int left = 0;
    int right = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] > left) {
            left = a[i];
        }

        right += a[i];
    }

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (check(mid)) {
            right = mid;
        }
        else {
            left = mid + 1;
        }
    }

    printf("%d\n", left);

    return 0;
}