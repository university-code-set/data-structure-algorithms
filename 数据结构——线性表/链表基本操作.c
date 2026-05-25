#include <stdio.h>
#include <stdlib.h>

/*链表增删改查操作*/
typedef struct List {
    /*创建结构体*/
    int data;
    struct List *next;
} list;

int size = sizeof(list);  // 全局变量

list *init_list() {
    /* 初始化链表 */
    list *head;
    head = (list*) malloc(size);
    head->next = NULL;
    return head;
}

void append(list *head, int data) {
    /*尾插法*/
    list *p, *new_element;
    p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    new_element = (list *) malloc(size);
    new_element->data = data;
    p->next = new_element;
    new_element->next = NULL;
}

void output(list *head) {
    /*输出链表*/
    list *p;
    if (head == NULL) {
        printf("list not found");
        return;
    }
    else if (head->next == NULL) {
        printf("list is empty");
        return;
    }
    p = head->next;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

void insert(list *head, int data) {
    /*头插法*/
    list *new_element;
    new_element = (list *) malloc(size);
    new_element->data = data;
    new_element->next = head->next;
    head->next = new_element;
}

int point_insert(list *head, int index, int data) {
    /*指定位置插入元素*/
    list *p, *new_element;
    new_element = (list *) malloc(size);
    p = head;
    if(index < 1) {
        printf("请输入一个大于等于1的数\n");
        return -1;
    }
    for(int i = 1; i < index; i++) {
        p = p->next;
    }
    new_element->data = data;
    new_element->next = p->next;
    p->next = new_element;
    return 1;
}

void delete(list *head, int index) {
    /*删除链表指定下标元素*/
    list *p, *q;
    p = head;
    for (int i = 1; i < index; i++) {  // 指向被删除元素的前一个位置
        p = p->next;
    }
    q = p->next; // 指向要删除的数据的内存地址
    p->next = p->next->next;
    free(q); // 释放被删除的数据对应的内存空间
}

int find_index(list *head, int data) {
    /*查找指定元素对应的下标*/
    list *p;
    int index;
    index = 1;
    p = head->next;
    while (p) {
        if (p->data == data) {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;  // 未查找到该元素则返回-1
}

int find_element(list *head, int index) {
    /* 输入下标查找链表元素 */
    list *p = head->next;
    int i = 1;
    while (p) {
        if(i == index) {
            return p->data;
        }
        i++;
        p = p->next;
    }
    return -1;
}

int get_list_len(list *head) {
    /* 获取链表长度 */
    list *p = head->next;
    int length = 0;
    while(p) {
        p = p->next;
        length++;
    }
    return length;
}

void show_menu() {
    /* 显示操作菜单 */
    printf("------链表子系统------\n");
    printf("说明：以下为该程序支持的链表基本操作：\n");
    printf("1-初始化链表\n");
    printf("2-尾插法添加链表元素\n");
    printf("3-头插法添加链表元素\n");
    printf("4-指定位置添加链表元素\n");
    printf("5-输入位置查找链表元素\n");
    printf("6-查找链表元素对应的位置\n");
    printf("7-删除链表元素\n");
    printf("8-求链表长度\n");
    printf("9-输出链表");
}

int main() {
    list *head;
    int user_choice;
    while (1) {
        show_menu();
        printf("\n请选择你要进行的操作（输入-1退出程序）：");
        scanf("%d", &user_choice);
        if(user_choice == -1) {
            printf("用户退出了程序");
            break;
        }
        if(user_choice == 1) {
            head = init_list();
            printf("链表初始化成功！\n");
        }
        else if(user_choice == 2) {
            int data;
            printf("\n请输入你要添加的元素：");
            scanf("%d", &data);
            append(head, data);
            printf("尾插法添加元素成功！\n");
        }
        else if(user_choice == 3) {
            int data;
            printf("\n请输入你要添加的元素：");
            scanf("%d", &data);
            insert(head, data);
            printf("头插法添加元素成功！\n");
        }
        else if(user_choice == 4) {
            int data, index, result;
            printf("\n请输入你要添加的元素：");
            scanf("%d", &data);
            printf("\n请输入你要插入的位置：");
            scanf("%d", &index);
            result = point_insert(head, index, data);
            if(result == -1) {
                continue;
            }
            printf("指定位置插入法添加元素成功！\n");
        }
        else if(user_choice == 5) {
            int index, data;
            printf("\n请输入你要查找的位置：");
            scanf("%d", &index);
            data = find_element(head, index);
            if(data == -1) {
                printf("查找的位置不存在\n");
                continue;
            }
            printf("对应的元素为：%d\n", data);
        }
        else if(user_choice == 6) {
            int index, data;
            printf("\n请输入你要查找的元素：");
            scanf("%d", &data);
            index = find_index(head, data);
            if(index == -1) {
                printf("查找的元素不存在\n");
                continue;
            }
            printf("元素对应的位置为：%d\n", index);
        }
        else if(user_choice == 7) {
            int index;
            printf("\n请输入你要删除的元素对应的位置：");
            scanf("%d", &index);
            delete(head, index);
            printf("元素删除成功！\n");
        }
        else if(user_choice == 8) {
            printf("链表长度为：%d\n", get_list_len(head));
        }
        else if(user_choice == 9) {
            printf("链表元素为：\n");
            output(head);
        }
        else {
            printf("序号不存在\n");
            break;
        }
    }
    return 0;
}
