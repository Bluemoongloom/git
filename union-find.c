 #include <assert.h>
#include <stddef.h>

typedef struct TreeNode {
    struct TreeNode *parent;
    int height;
} TreeNode;

TreeNode *Find(TreeNode *N) {
    if (!N) return NULL;
    if (!N->parent) return N;
    return Find(N->parent);
}

TreeNode *Union(TreeNode *N, TreeNode *M) {
    assert(!N->parent && !M->parent && N!=M);
    if (M->height < N->height) { M->parent = N; return N; }
    if (M->height > N->height) { N->parent = M; return M; }
    else { M->parent = N; N->height++; return N; }
}

