#include <stdio.h>


void quick_sort(int *arr, int first, int end) {
    /* 快速排序 */
    int i, j, change;
    i = first;
    j = end;
    change = arr[i];  // 以第一个数为枢轴
    while (i < j) {
        while (i < j && arr[j] <= change) {  // 小于为降序，大于为升序
            j--;
        }
        arr[i] = arr[j];
        while (i < j && arr[i] >= change) {  // 大于为降序，小于为升序
            i++;
        }
        arr[j] = arr[i];
    }
    arr[i] = change;
    if(first < i - 1) {
        quick_sort(arr, first, i - 1);
    }
    if(end > i + 1) {
        quick_sort(arr, i + 1, end);
    }
}

int main() {
    int arr[30], length, i, num;
    scanf("%d %d", &length, &num);
    for(i = 0; i < length; i++) {
        scanf("%d", &arr[i]);
    }
    quick_sort(arr, 0, length - 1);
    for (i = 0; i < num; i++) {
        if(i == 0) {
            printf("%d", arr[i]);
        }
        else {
            printf(" %d", arr[i]);
        }
    }
    return 0;
}
