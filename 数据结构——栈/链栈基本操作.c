#include <stdio.h>
#include <stdlib.h>

/* 构造链栈 */
typedef struct LinkStack {
    int data;
    struct LinkStack *next;  // 结点指针域
}Stack;
int size = sizeof(Stack);

Stack *init_stack() {
    /* 初始化链栈 */
    Stack *s;
    s = NULL;
    return s;
}

int is_null(Stack *s) {
    /* 判断栈是否为空 */
    if(s == NULL) {
        return 1;
    }
    return 0;
}

Stack *push(Stack *s, int data) {
    /* 进栈操作 */
    Stack *new_element;
    new_element = (Stack*) malloc(size);
    new_element->data = data;
    new_element->next = s;
    s = new_element;
    return s;
}

Stack *pop(Stack *s) {
    /* 弹出栈顶元素 */
    if(is_null(s)) {
        printf("stack is null");
        return NULL;
    }
    Stack *delete;
    delete = s;
    s = s->next;
    free(delete);
    return s;
}

int get(Stack *s) {
    /* 取栈顶元素 */
    if(is_null(s)) {
        printf("stack is null");
        return -1;
    }
    return s->data;
}

void show(Stack *s) {
    /* 显示栈所有元素 */
    Stack *p;
    p = s;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
}

int main() {
    Stack *stack;
    stack = init_stack();
    stack = push(stack, 100);
    stack = push(stack, 200);
    stack = push(stack, 300);
    stack = push(stack, 400);
    stack = pop(stack);
    show(stack);
    return 0;
}