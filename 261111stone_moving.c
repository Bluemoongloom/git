#include <stdio.h>

typedef long long LL;

LL a[100005];

// 向下调整大根堆
void down(int i, int n)
{
    while (1)
    {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;

        if (l < n && a[l] > a[largest])
            largest = l;

        if (r < n && a[r] > a[largest])
            largest = r;

        if (largest == i)
            break;

        LL temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;

        i = largest;
    }
}

// 建立大根堆
void build(int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        down(i, n);
    }
}

int main()
{
    int n;
    LL k;
    scanf("%d %lld", &n, &k);

    LL sum = 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%lld", &a[i]);
        sum += a[i];
    }

    // 建堆
    build(n);

    // 执行 k 次操作
    while (k > 0 && a[0] > 1)
    {
        LL old = a[0];

        // 修改堆顶
        a[0] = (old + 1) / 2;

        // 更新总和
        sum -= old - a[0];

        // 重新调整大根堆
        down(0, n);

        k--;
    }

    printf("%lld\n", sum);

    return 0;
}
