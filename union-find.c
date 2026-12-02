 #include <assert.h>
#include <stddef.h>

typedef struct TreeNode {
    struct TreeNode *parent;
    int height;
} TreeNode;

TreeNode *Find(TreeNode *N) {
    if (!N) return NULL;
    if (!N->parent) return N;
    N->parent = Find(N->parent);
    return N->parent;
}//路径压缩

TreeNode *Union(TreeNode *N, TreeNode *M) {
    N = Find(N);
    M = Find(M);
    if (N == M) return N;
    if (M->height < N->height) { M->parent = N; return N; }
    if (M->height > N->height) { N->parent = M; return M; }
    else { M->parent = N; N->height++; return N; }
}//按高压缩
//二者选一个都可o(logn)
//同时使用复杂度o(a(n))，a(n)为阿克曼函数的反函数，增长极慢,比logn慢
