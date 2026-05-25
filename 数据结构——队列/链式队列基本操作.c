#include <stdio.h>
#include <stdlib.h>

/* 链式队列结点类型 */
typedef struct LinkQueue {
    int data;
    struct LinkQueue *next;
}queue;

/* 链队头结点 */
typedef struct {
    queue *front;
    queue *rear;
}Head;

int size = sizeof(queue);

Head *init_queue() {
    /* 初始化链式队列 */
    Head *head;
    head = (Head*) malloc(sizeof(Head));  // 队列头结点
    head->front = NULL;
    head->rear = NULL;
    return head;
}

int is_null(Head *head) {
    /* 判断队列是否为空 */
    if(head->front == NULL && head->rear == NULL) {
        return 1;
    }
    return 0;
}

void put(Head *head, int data) {
    /* 入队操作 */
    queue *new_element;
    new_element = (queue*) malloc(size);
    new_element->data = data;
    new_element->next = NULL;
    if(is_null(head)) {  // 队列为空
        head->rear = new_element;
        head->front = new_element;
    }
    else {  // 队列不为空
        head->rear->next = new_element;
        head->rear = new_element;
    }
}

int delete(Head *head) {
    /* 出队操作 */
    if(is_null(head)) {
        printf("queue is null");
        return -1;
    }
    queue *p;
    p = head->front;
    int data = p->data;
    if(p->next == NULL) {  // 队列只有一个元素
        head->front = NULL;
        head->rear = NULL;
    }
    else {
        head->front = p->next;
    }
    free(p);  // 释放内存
    return data;
}

int get(Head *head) {
    /* 取队列头元素 */
    if(is_null(head)) {
        printf("queue is null");
        return -1;
    }
    return head->front->data;
}

void show(Head *head) {
    /* 显示队列元素 */
    if(is_null(head)) {
        printf("queue is null");
        return;
    }
    queue *p;
    p = head->front;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
}

int get_queue_len(Head *head) {
    /* 求队列长度 */
    if(is_null(head)) {
        printf("queue is null");
        return 0;
    }
    queue *p;
    p = head->front;
    int length = 1;
    while (p->next != NULL) {
        length++;
        p = p->next;
    }
    return length;
}

int main() {
    Head *head;
    head = init_queue();
    put(head, 1);
    put(head, 2);
    put(head, 3);
    put(head, 4);
    put(head, 5);
    put(head, 6);
    delete(head);
    show(head);
    printf("\n%d", get_queue_len(head));
    printf("\n%d", get(head));

    return 0;
}
