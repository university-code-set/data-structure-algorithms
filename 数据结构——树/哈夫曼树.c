#include <stdio.h>
#include <stdlib.h>
#define LEN 50

/* 构造哈夫曼树数据结构 */
typedef struct HuffmanTree {
    int weight;  // 权值
    int left, right;  // 左右孩子
    int parent;  // 双亲
}HTree;

/* 构造栈用于储存哈夫曼编码 */
typedef struct Stack {
    int huffman_node[15];
    int top;
}stack;

void output_stack(stack *s) {
    /* 输出栈所有元素 */
    int i = s->top;
    while (i != -1) {
        printf("%d", s->huffman_node[i]);
        i--;
    }
}

int init_huffman_tree(HTree *tree) {
    /* 初始化哈夫曼树 */
    int num, root;  // 权值的个数
    printf("请输入权值个数：");
    scanf("%d", &num);
    root = num * 2 - 1;  // 根结点对应的下标
    for(int i = 0; i < root; i++) {
        (tree + i)->weight = 0;
        (tree + i)->left = -1;
        (tree + i)->right = -1;
        (tree + i)->parent = -1;
    }
    return num;
}

void add_weight(HTree *tree, int num) {
    /* 为哈夫曼树添加权值 */
    for(int i = 0; i < num; i++) {
        printf("请输入第%d个权值：", i + 1);
        scanf("%d", &(tree + i)->weight);
    }
}

int *get_minimum_weight(HTree *tree, int num) {
    /* 获取最小的两个权值 */
    int w = 10000, i;
    int *data;  // 储存两个最小的权值在数组中对应的下标
    data = (int*)malloc(2 * sizeof(int));
    for(i = 0; i < num; i++) {  // 获取第一个最小的权值
        if(tree[i].parent == -1) {  // 必须是没有双亲的权值
            if((tree + i)->weight < w) {
                w = (tree + i)->weight;
                data[0] = i;
            }
        }
    }
    w = 10000;
    for(i = 0; i < num; i++) {  // 获取第二个最小的权值
        if(tree[i].parent == -1) {  // 必须是没有双亲的权值
            if((tree + i)->weight < w && i != data[0]) {
                w = (tree + i)->weight;
                data[1] = i;
            }
        }
    }
    return data;
}

void create_huffman_tree(HTree *tree, int num) {
    /* 构造哈夫曼树 */
    int *data, root;
    root = 2 * num - 1;  // 根结点对应的下标
    for(int i = num; i < root; i++) {
        data = get_minimum_weight(tree, i);
        tree[data[0]].parent = tree[data[1]].parent = i;  // 为两个最小权值添加双亲
        tree[i].left = tree[data[0]].weight;  // 为该双亲结点的左孩子添加权值
        tree[i].right = tree[data[1]].weight;  // 为该双亲结点的右孩子添加权值
        tree[i].weight = tree[data[0]].weight + tree[data[1]].weight;  // 双亲结点本身的权值
    }
}

void output_huffman_tree(HTree *tree, int num) {
    /* 输出哈夫曼树 */
    int root = num * 2 - 1;
    for(int i = num; i < root; i++) {
        printf("(%d,%d),(%d,%d)\n", tree[i].weight, tree[i].left, tree[i].weight, tree[i].right);
    }
}

void huffman_node(HTree *tree, int child_index, stack *s) {
    /* 获取某一个权值的哈夫曼编码 */
    int parent_index = tree[child_index].parent;
    if(tree[parent_index].right == tree[child_index].weight) {  // 双亲的右子树权值为当前孩子树权值
        s->top++;
        s->huffman_node[s->top] = 1;  // 将1压入栈中
    }
    else {
        s->top++;
        s->huffman_node[s->top] = 0;  // 将0压入栈中
    }
    if(tree[parent_index].parent != -1) {  // 当前子树的双亲还有双亲，则继续递归
        huffman_node(tree, parent_index, s);
    }
}

void get_huffman_node(HTree *tree, int num) {
    /* 输出所有权值对应的哈夫曼编码 */
    stack s;
    for(int child_index = 0; child_index < num; child_index++) {
        s.top = -1;
        printf("%d的编码为：", tree[child_index].weight);
        huffman_node(tree, child_index, &s);
        output_stack(&s);
        printf("\n");
    }
}

void inorder_traversal(HTree *tree, int root) {
    /* 中序遍历输出哈夫曼树 */
    if (root == -1) {
        return;
    }
    inorder_traversal(tree, tree[root].left);
    printf("%d ", tree[root].weight);
    inorder_traversal(tree, tree[root].right);
}

int main() {
    HTree tree[LEN];  // 储存哈夫曼树
    int num = init_huffman_tree(tree);
    add_weight(tree, num);
    create_huffman_tree(tree, num);
    inorder_traversal(tree, num * 2 - 2);
//    output_huffman_tree(tree, num);
//    get_huffman_node(tree, num);
    return 0;
}