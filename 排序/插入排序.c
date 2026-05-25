#include <stdio.h>

void output(int *arr, int length) {
    for (int k = 0; k < length; k++) {
        printf("%d ", arr[k]);
    }
    printf("\n");
}

void insert_sort(int *arr, int length) {
    /* 插入排序 */
    int i, j, temp;
//    printf("原数组：");
    output(arr, length);
    for (i = 1; i < length; i++) {
        temp = arr[i]; // 当前要插入的元素
        j = i - 1;
        while (j >= 0 && arr[j] > temp) {  // 小于为降序，大于为升序
            arr[j + 1] = arr[j]; // 后移元素
            j--;
        }
        arr[j + 1] = temp; // 插入元素到正确位置
        output(arr, length);
    }
}


int main() {
    int arr[] = {32, 33, 6, 48, 19, 21, 27}, length;
    length = 7;
    insert_sort(arr, length);
    output(arr, length);
    return 0;
}