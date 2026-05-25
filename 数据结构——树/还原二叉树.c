#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 30

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* buildTree(int* postorder, int* inorder, int postStart, int postEnd, int inStart, int inEnd) {
    if (postStart > postEnd || inStart > inEnd)
        return NULL;

    int rootVal = postorder[postEnd];
    TreeNode* root = (TreeNode*)malloc(sizeof(TreeNode));
    root->val = rootVal;

    int k;
    for (k = inStart; k <= inEnd; k++) {
        if (inorder[k] == rootVal)
            break;
    }

    int leftSize = k - inStart;
    int rightSize = inEnd - k;

    root->left = buildTree(postorder, inorder, postStart, postStart + leftSize - 1, inStart, k - 1);
    root->right = buildTree(postorder, inorder, postEnd - rightSize, postEnd - 1, k + 1, inEnd);

    return root;
}

void preorderTraversal(TreeNode* root, int data) {
    if (root == NULL) {
        return;
    }
    if(root->val == data) {
        printf("%d", root->val);
    }
    else {
        printf(" %d", root->val);
    }
    preorderTraversal(root->left, 9999);
    preorderTraversal(root->right, 9999);
}

int main() {
    int N;
    scanf("%d", &N);

    int postorder[MAX_SIZE], inorder[MAX_SIZE];
    for (int i = 0; i < N; i++) {
        scanf("%d", &postorder[i]);
    }
    for (int i = 0; i < N; i++) {
        scanf("%d", &inorder[i]);
    }

    TreeNode* root = buildTree(postorder, inorder, 0, N - 1, 0, N - 1);

    printf("Preorder:");
    preorderTraversal(root, root->val);

    return 0;
}
