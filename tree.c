// 先序遍历（递归）
void Traverse(TreeNode *Root){
    if (!Root) return;
    visit(Root->data);        // 访问根节点
    Traverse(Root->left);     // 遍历左子树
    Traverse(Root->right);    // 遍历右子树
}
// 中序遍历（递归）
void Traverse(TreeNode *Root){
    if (!Root) return;
    Traverse(Root->left);     // 遍历左子树
    visit(Root->data);        // 访问根节点
    Traverse(Root->right);    // 遍历右子树
}
// 后序遍历（递归）
void Traverse(TreeNode *Root){
    if (!Root) return;
    Traverse(Root->left);     // 遍历左子树
    Traverse(Root->right);    // 遍历右子树
    visit(Root->data);        // 访问根节点
}
void PreOrderTraverse(TreeNode *Root) {
    if (!Root) return;
    Stack S; Push(&S, Root);
    while (!Empty(&S)) {
        TreeNode *TopNode = Top(&S);
        Pop(&S); visit(TopNode);
        if (TopNode->right) Push(&S, TopNode->right);
        if (TopNode->left) Push(&S, TopNode->left);
    }
}
void PostOrderTraverse(TreeNode *Root) {
    if (!Root) return;
    Stack S1; Push(&S1, Root); Stack S2;
    while (!Empty(&S1)) {
        TreeNode *TopNode = Top(&S1); Pop(&S1);
        Visit(TopNode); Push(&S2, TopNode);
        if (TopNode->right) Push(&S1, TopNode->right);
        if (TopNode->left) Push(&S1, TopNode->left);
    }
    while (!Empty(&S2)) { visit(Top(&S2)); Pop(&S2); }
}
void InOrderTraverse(TreeNode *Root) {
    if (!Root) return;
    Stack S; Push(&S, Root);
    while (!Empty(&S)) {
        TreeNode *TopNode = Top(&S);
        if (TopNode->left) {
            Push(&S, TopNode->left);
            TopNode->left = NULL;   // 这一句是这个写法最特殊的地方！
        } else {
            Pop(&S); visit(TopNode);
            if (TopNode->right) Push(&S, TopNode->right);
        }
    }
}
void LevelOrderTraverse(TreeNode *Root) {
    if (!Root) return;
    Queue S; PushEnQ(&S, Root);
    while (!Empty(&S)) {
        TreeNode *TopNode = TopFront(&S);
        PopDeQ(&S); visit(TopNode);
        if (TopNode->right) PushEnQ(&S, TopNode->right);
        if (TopNode->left) PushEnQ(&S, TopNode->left);
    }
}
