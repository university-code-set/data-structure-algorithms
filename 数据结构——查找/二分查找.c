#include <stdio.h>


void bubble_sort(int *arr, int length) {
    /* 冒泡排序 */
    int change;
    for(int i = 1; i < length; i++) {
        for(int j = 0; j < length - i; j++) {
            if (arr[j] < arr[j + 1]) {  // 降序符号为小于，升序符号为大于
                /* 交换位置 */
                change = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = change;
            }
        }
    }
}

int binary_search(int *arr, int length, int data) {
    /* 二分查找 */
    bubble_sort(arr, length);
    int low, mid, high;
    low = 0;
    high = length - 1;
    while (low <= high) {
        mid = (low + high) / 2;
        if(arr[mid] == data) {
            return mid;
        }
        else if(arr[mid] < data) {
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return -1;
}

int main() {
    int arr[5] = {2, 5, 7, 1, 3};
    int length = 5;
    printf("%d\n", binary_search(arr, length, 50));
    for(int i = 0; i < length; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
