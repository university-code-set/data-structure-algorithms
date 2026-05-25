#include <stdio.h>


void select_sort(int *arr, int length) {
    /* 简单选择排序 */
    int i, j, min, c;
    for (i = 0; i < length - 1; i++) {
        for (int k = 0; k < length; k++) {
            printf("%d ", arr[k]);
        }
        printf("\n");
        min = i;
        for (j = i + 1; j < length; j++) {
            if(arr[min] > arr[j]) {  // 小于为降序，大于为升序
                min = j;
            }
        }
        if(min != i) {  // 若min等于i，说明在这一趟中没有找到更小的数了，因此无需交换
            c = arr[min];
            arr[min] = arr[i];
            arr[i] = c;
        }
    }
}


int main() {
    int arr[] = {6, 1, 9, 2, 3, 7, 19, 15}, length, i;
    length = 8;
    select_sort(arr, length);

    return 0;
}




