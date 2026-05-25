#include <stdio.h>

void bubble_sort(int *arr, int length) {
    /* 冒泡排序 */
    int i, j, change, flag;
    for (i = 1; i < length; i++) {
        for (int k = 0; k < length; k++) {
            printf("%d ", arr[k]);
        }
        printf("\n");
        flag = 0;
        for (j = 0; j < length - i; j++) {
            if (arr[j] > arr[j + 1]) {  // 降序符号为小于，升序符号为大于
                /* 交换位置 */
                change = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = change;
                flag++;
            }
        }
        if (flag == 0) {
            break;
        }
    }
}


int main() {
    int arr[] = {6,1,9,2,3,7,19,15}, length, i;
    length = 8;
    bubble_sort(arr, length);

    return 0;
}



