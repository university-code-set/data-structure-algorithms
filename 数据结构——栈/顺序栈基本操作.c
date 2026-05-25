#include <stdio.h>
#define LEN 10

/* 构造顺序栈 */
typedef struct SeqStack {
    int data[LEN];  // 用数组来代替栈容器
    int top;  // 定义栈顶元素
}Stack;

void init_stack(Stack *s) {
    /* 初始化栈 */
    s->top = -1;
}

int is_null(Stack *s) {
    /* 判断栈是否为空 */
    if(s->top == -1) {
        return 1;
    }
    return 0;
}

int is_full(Stack *s) {
    /* 判断栈是否为已满 */
    if(s->top == LEN - 1){
        return 1;
    }
    return 0;
}

int push(Stack *s, int data) {
    /* 进栈操作 */
    if(is_full(s)) {
        printf("栈已经满了，不能进栈了。\n");
        return -1;
    }
    s->top++;
    s->data[s->top] = data;
    return 1;
}

int pop(Stack *s) {
    /* 出栈操作 */
    int x;
    if(is_null(s)) {
        printf("栈是空的，不能出栈。\n");
        return -1;
    }
    x = s->data[s->top];  // 用一个指针接收弹出的元素
    s->top--;
    return x;  // 返回弹出的元素
}

int get(Stack *s) {
    /* 取栈顶元素 */
    if(is_null(s)) {
        printf("栈是空的，不能取栈元素。\n");
        return -1;
    }
    return s->data[s->top];
}

void show(Stack *s) {
    /* 显示栈的所有元素 */
    int index = s->top;
    while (index >= 0) {
        printf("%d ", s->data[index]);
        index--;
    }
    printf("\n");
}

void show_menu() {
    /* 显示操作菜单 */
    printf("------栈子系统------\n");
    printf("说明：以下为该程序支持的栈基本操作：\n");
    printf("1-初始化栈\n");
    printf("2-进栈操作\n");
    printf("3-出栈操作\n");
    printf("4-取栈顶元素\n");
    printf("5-显示栈所有元素");
}

int main() {
    Stack stack;
    int user_choice;
    while (1) {
        show_menu();
        printf("\n请输入你选择的操作（输入-1退出程序）：");
        scanf("%d", &user_choice);
        if(user_choice == -1) {
            printf("\n用户退出了程序。");
            break;
        }
        if(user_choice == 1) {
            init_stack(&stack);
            printf("栈初始化成功！\n");
        }
        else if(user_choice == 2) {
            int data, result;
            printf("\n请输入要进栈的元素：");
            scanf("%d", &data);
            result = push(&stack, data);
            if(result == -1) {
                continue;
            }
            printf("元素进栈成功！\n");
        }
        else if(user_choice == 3) {
            int result;
            result = pop(&stack);
            if(result == -1) {
                continue;
            }
            printf("元素%d出栈成功！\n", result);
        }
        else if(user_choice == 4) {
            if(get(&stack) == -1) {
                continue;
            }
            printf("栈顶元素为：%d\n", get(&stack));
        }
        else if(user_choice == 5) {
            printf("栈所有元素为：\n");
            show(&stack);
        }
        else {
            printf("输入的序号不存在。");
            break;
        }
    }
    return 0;
}
