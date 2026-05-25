#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERM_LENGTH 20
#define MAX_TERMS 20

// 定义一元多项式的节点结构
typedef struct Node {
    int coefficient;    // 系数
    int exponent;       // 指数
    struct Node* next;  // 下一个节点指针
} Node;

// 创建一元多项式的节点
Node* createNode(int coefficient, int exponent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->coefficient = coefficient;
    newNode->exponent = exponent;
    newNode->next = NULL;
    return newNode;
}

// 添加一元多项式的节点到链表中
void addNode(Node** poly, int coefficient, int exponent) {
    Node* newNode = createNode(coefficient, exponent);

    if (*poly == NULL) {
        *poly = newNode;
    } else {
        Node* current = *poly;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

// 实现一元多项式的加法
Node* addPoly(Node* poly1, Node* poly2) {
    Node* result = NULL;

    while (poly1 != NULL && poly2 != NULL) {
        if (poly1->exponent > poly2->exponent) {
            addNode(&result, poly1->coefficient, poly1->exponent);
            poly1 = poly1->next;
        } else if (poly1->exponent < poly2->exponent) {
            addNode(&result, poly2->coefficient, poly2->exponent);
            poly2 = poly2->next;
        } else {
            int sum = poly1->coefficient + poly2->coefficient;
            addNode(&result, sum, poly1->exponent);
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
    }

    // 处理剩余的节点
    while (poly1 != NULL) {
        addNode(&result, poly1->coefficient, poly1->exponent);
        poly1 = poly1->next;
    }

    while (poly2 != NULL) {
        addNode(&result, poly2->coefficient, poly2->exponent);
        poly2 = poly2->next;
    }

    return result;
}

// 实现一元多项式的减法
Node* subtractPoly(Node* poly1, Node* poly2) {
    Node* result = NULL;

    while (poly1 != NULL && poly2 != NULL) {
        if (poly1->exponent > poly2->exponent) {
            addNode(&result, poly1->coefficient, poly1->exponent);
            poly1 = poly1->next;
        } else if (poly1->exponent < poly2->exponent) {
            addNode(&result, -poly2->coefficient, poly2->exponent);
            poly2 = poly2->next;
        } else {
            int diff = poly1->coefficient - poly2->coefficient;
            addNode(&result, diff, poly1->exponent);
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
    }

    // 处理剩余的节点
    while (poly1 != NULL) {
        addNode(&result, poly1->coefficient, poly1->exponent);
        poly1 = poly1->next;
    }

    while (poly2 != NULL) {
        addNode(&result, -poly2->coefficient, poly2->exponent);
        poly2 = poly2->next;
    }

    return result;
}

// 实现一元多项式的乘法
Node* multiplyPoly(Node* poly1, Node* poly2) {
    Node* result = NULL;

    Node* current1 = poly1;
    while (current1 != NULL) {
        Node* current2 = poly2;
        while (current2 != NULL) {
            int coefficient = current1->coefficient * current2->coefficient;
            int exponent = current1->exponent + current2->exponent;

            Node* existingNode = result;
            while (existingNode != NULL) {
                if (existingNode->exponent == exponent) {
                    existingNode->coefficient += coefficient;
                    break;
                }
                existingNode = existingNode->next;
            }

            if (existingNode == NULL) {
                addNode(&result, coefficient, exponent);
            }

            current2 = current2->next;
        }

        current1 = current1->next;
    }

    return result;
}

// 按升幂输出一元多项式
void printAscendingOrder(Node* poly) {
    if (poly == NULL) {
        printf("0\n");
        return;
    }

    while (poly != NULL) {
        if (poly->coefficient != 0) {
            if (poly->coefficient > 0) {
                if(poly->exponent == 0) {
                    printf("+%d", poly->coefficient);
                }
                else {
                    printf("+%dx^%d", poly->coefficient, poly->exponent);
                }
            }
            else {
                if(poly->exponent == 0) {
                    printf("%d", poly->coefficient);
                }
                else {
                    printf("%dx^%d", poly->coefficient, poly->exponent);
                }
            }
        }
        poly = poly->next;
    }
}

// 按降幂输出一元多项式
void printDescendingOrder(Node* poly) {
    if (poly == NULL) {
        printf("0\n");
        return;
    }

    Node* current = poly;
    int isFirstTerm = 1;

    // 创建一个临时数组，用于存储各项的字符串表示
    char terms[MAX_TERMS][MAX_TERM_LENGTH];
    int termCount = 0;

    // 遍历链表，将每一项的字符串表示存储在临时数组中
    while (current != NULL) {
        if (current->coefficient != 0) {
            char term[MAX_TERM_LENGTH];

            // 根据系数和指数构建每一项的字符串表示
            if (current->exponent == 0) {
                snprintf(term, MAX_TERM_LENGTH, "%d", current->coefficient);
            } else if (current->exponent == 1) {
                snprintf(term, MAX_TERM_LENGTH, "%dx", current->coefficient);
            } else {
                snprintf(term, MAX_TERM_LENGTH, "%dx^%d", current->coefficient, current->exponent);
            }

            // 存储到临时数组中
            strcpy(terms[termCount], term);
            termCount++;
        }
        current = current->next;
    }

    // 输出所有项，按升幂顺序
    for (int i = termCount - 1; i >= 0; i--) {
        if (isFirstTerm) {
            printf("%s", terms[i]);
            isFirstTerm = 0;
        } else {
            if (terms[i][0] != '-') {
                printf("+");
            }
            printf("%s", terms[i]);
        }
    }
}

// 判断一元多项式是否稀疏
void isSparsePoly(Node* poly) {
    int nonzeroCount = 0;
    int totalCount = 0;

    while (poly != NULL) {
        if (poly->coefficient != 0) {
            nonzeroCount++;
        }
        totalCount++;
        poly = poly->next;
    }

    double sparsity = (double)nonzeroCount / totalCount;
    if (sparsity < 0.2) {
        printf("该多项式稀疏");
    }
    else {
        printf("该多项式不稀疏");
    }
}

// 释放一元多项式的内存
void freePoly(Node* poly) {
    Node* current = poly;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    Node *poly1 = NULL;
    addNode(&poly1, 2, 0);
    addNode(&poly1, 0, 1);
    addNode(&poly1, 0, 2);
    addNode(&poly1, 3, 3);
    addNode(&poly1, 4, 4);

    // 创建第二个一元多项式 2x^2 - x
    Node *poly2 = NULL;
    addNode(&poly2, 3, 0);
    addNode(&poly2, 4, 1);
    addNode(&poly2, 0, 2);
    addNode(&poly2, 0, 3);

    printf("第一个多项式是否稀疏：");
    isSparsePoly(poly1);
    printf("\n第二个多项式是否稀疏：");
    isSparsePoly(poly2);

    // 计算两个一元多项式的加法
    Node* sum = addPoly(poly1, poly2);
    printf("\n两多项式相加后的结果为：");
    printf("\n升幂输出：");
    printAscendingOrder(sum);
    printf("\n降幂输出：");
    printDescendingOrder(sum);
    printf("\n");

    // 计算两个一元多项式的减法
    Node* difference = subtractPoly(poly1, poly2);
    printf("两多项式相减后的结果为：");
    printf("\n升幂输出：");
    printAscendingOrder(difference);
    printf("\n降幂输出：");
    printDescendingOrder(difference);
    printf("\n");

    // 计算两个一元多项式的乘法
    Node* product = multiplyPoly(poly1, poly2);
    printf("两多项式相乘后的结果为：");
    printf("\n升幂输出：");
    printAscendingOrder(product);
    printf("\n降幂输出：");
    printDescendingOrder(product);

    // 释放内存
    freePoly(poly1);
    freePoly(poly2);
    freePoly(sum);
    freePoly(difference);
    freePoly(product);
    return 0;
}
