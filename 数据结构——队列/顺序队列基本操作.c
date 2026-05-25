#include <stdio.h>
#define LEN 5


/* 构造顺序队列 */
typedef struct{
    int data[LEN];
    int head;  // 队头
    int tail;  // 队尾
}queue;

void init_queue(queue *q) {
    /* 初始化队列 */
    q->head = 0;
    q->tail = 0;
}

int is_null(queue *q) {
    /* 判断队列是否为空 */
    if(q->head == q->tail) {
        return 1;
    }
    return 0;
}

int is_full(queue *q) {
    /* 判断队列是否已满 */
    if((q->tail + 1) % LEN == q->head) {  // tail往前移动一位遇到head
        return 1;
    }
    return 0;
}

void put(queue *q, int data) {
    /* 加入队列 */
    if(is_full(q)) {
        printf("queue is full, put fail");
        return;
    }
    q->tail = (q->tail + 1) % LEN;
    q->data[q->tail] = data;
}

int delete(queue *q) {
    /* 元素出队列 */
    if(is_null(q)) {
        printf("queue is null");
        return -1;
    }
    q->head = (q->head + 1) % LEN;
    return q->data[q->head];
}

int get(queue *q) {
    /* 取队列头元素 */
    if(is_null(q)) {
        printf("queue is null");
        return -1;
    }
    return q->data[(q->head + 1) % LEN];
}

void show(queue *q) {
    /* 显示队列元素 */
    if(is_null(q)) {
        printf("queue is null");
        return;
    }
    int index = q->head + 1;
    while (1) {
        printf("%d ", q->data[index]);
        if(index == q->tail) {
            break;
        }
        index = (index + 1) % LEN;
    }
}

int main() {
    queue q;
    init_queue(&q);
    put(&q, 1);
    put(&q, 2);
    put(&q, 3);
    put(&q, 4);
    delete(&q);
    put(&q, 100);
    show(&q);
    return 0;
}