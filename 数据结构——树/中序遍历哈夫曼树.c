#include <stdio.h>
#include <stdlib.h>
#define LEN 50

/* 构造哈夫曼树数据结构 */
typedef struct HuffmanTree {
    int weight;  // 权值
    int left, right;  // 左右孩子
    int parent;  // 双亲
    int index;  // 该结点的下标
}HTree;

/* 构造栈用于储存哈夫曼元素 */
typedef struct Stack {
    int huffman_node[15];
    int top;
}stack;

int init_huffman_tree(HTree *tree) {
    /* 初始化哈夫曼树 */
    int num, root;  // 权值的个数
    scanf("%d", &num);
    root = num * 2 - 1;  // 根结点对应的下标
    for(int i = 0; i < root; i++) {
        (tree + i)->weight = 0;
        (tree + i)->left = -1;
        (tree + i)->right = -1;
        (tree + i)->parent = -1;
        (tree + i)->index = i;
    }
    return num;
}

void add_weight(HTree *tree, int num) {
    /* 为哈夫曼树添加权值 */
    for(int i = 0; i < num; i++) {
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
        tree[i].left = tree[data[0]].index;  // 左孩子添加双亲
        tree[i].right = tree[data[1]].index;  // 右孩子添加双亲
        tree[i].weight = tree[data[0]].weight + tree[data[1]].weight;  // 双亲结点本身的权值
        tree[i].index = i;  // 添加该双亲的下标
    }
}

void previous(HTree *tree, int root, stack *s) {
    /* 中序遍历将哈夫曼元素压入栈中 */
    if(root == -1) {
        return;
    }
    previous(tree, tree[root].left, s);
    s->top++;
    s->huffman_node[s->top] = tree[root].weight;
    previous(tree, tree[root].right, s);
}

void show(stack *s) {
    /* 显示栈的所有元素 */
    int index = s->top;
    for (int i = 0; i <= index; i++) {
        if(i == 0) {
            printf("%d", s->huffman_node[i]);
        }
        else {
            printf(" %d", s->huffman_node[i]);
        }
    }
}

int main() {
    stack s;
    s.top = -1;
    HTree tree[LEN];  // 储存哈夫曼树
    int num = init_huffman_tree(tree);
    add_weight(tree, num);
    create_huffman_tree(tree, num);
    previous(tree, num * 2 - 2, &s);
    show(&s);
    return 0;
}