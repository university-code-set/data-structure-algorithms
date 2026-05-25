#include <stdio.h>
#include <stdlib.h>
#define LEN 20

/* 构造二叉树数据结构 */
typedef struct BinaryTree {
    struct BinaryTree *left;  // 左孩子结点
    struct BinaryTree *right;  // 右孩子结点
    int data;  // 数据域
}BTree;

const int size = sizeof(BTree);
int count = 0;  // 统计二叉树叶子结点数或结点总数

BTree *init_binary_tree() {
    /* 初始化二叉树 */
    BTree *tree;
    int data;
    scanf("%d", &data);
    if(data == 0) {
        tree = NULL;
    }
    else {
        tree = (BTree*)malloc(size);
        tree->data = data;
        printf("请输入%d结点的左孩子结点：", tree->data);
        tree->left = init_binary_tree();
        printf("请输入%d结点的右孩子结点：", tree->data);
        tree->right = init_binary_tree();
    }
    return tree;
}

void previous_output_tree(BTree *tree) {
    /* 先序输出二叉树 */
    if(tree == NULL) {
        return;
    }
    printf("%d ", tree->data);
    previous_output_tree(tree->left);
    previous_output_tree(tree->right);
}

void middle_output_tree(BTree *tree) {
    /* 中序输出二叉树 */
    if(tree == NULL) {
        return;
    }
    middle_output_tree(tree->left);
    printf("%d ", tree->data);
    middle_output_tree(tree->right);
}

void post_output_tree(BTree *tree) {
    /* 后序输出二叉树 */
    if(tree == NULL) {
        return;
    }
    post_output_tree(tree->left);
    post_output_tree(tree->right);
    printf("%d ", tree->data);
}

void level_output_tree(BTree *tree) {
    /* 层序输出二叉树 */
    int head, tail;
    BTree *p, *queue[LEN];  // 该数组存放指针
    head = 1;
    queue[head] = tree;
    tail = 2;
    while(head != tail) {
        p = queue[head];
        printf("%d ", p->data);
        if(p->left) {
            queue[tail] = p->left;
            tail = (tail + 1) % LEN;
        }
        if(p->right) {
            queue[tail] = p->right;
            tail = (tail + 1) % LEN;
        }
        head = (head + 1) % LEN;
    }
}

void list_output_tree(BTree *tree) {
    /* 广义表输出二叉树 */
    if(tree) {
        printf("%d", tree->data);
        if(tree->left) {
            printf("(");
            list_output_tree(tree->left);
            if(tree->right) {
                printf(",");
                list_output_tree(tree->right);
            }
            printf(")");
        }
        else if(tree->right) {
            printf("(");
            list_output_tree(tree->left);
            if(tree->right) {
                printf(",");
                list_output_tree(tree->right);
            }
            printf(")");
        }
    }
}

void leaf_count(BTree *tree) {
    /* 统计叶子结点数目 */
    if(tree) {
        if(tree->right == NULL && tree->left == NULL) {
            count++;
        }
        leaf_count(tree->left);  // 统计左子树叶子结点数
        leaf_count(tree->right);  // 统计右子树叶子结点数
    }
}

void element_count(BTree *tree) {
    /* 统计结点总数 */
    if(tree) {
        count++;
        element_count(tree->left);
        element_count(tree->right);
    }
}

int get_tree_depth(BTree *tree) {
    /* 统计二叉树深度 */
    int left_depth, right_depth;
    if(!tree) {
        return 0;
    }
    left_depth = get_tree_depth(tree->left);
    right_depth = get_tree_depth(tree->right);
    return left_depth > right_depth ? left_depth + 1 : right_depth + 1;
}

int main() {
    /* 操作 */
//    BTree *tree = init_binary_tree();
//    list_output_tree(tree);
    return 0;
}