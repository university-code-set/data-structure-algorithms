#include <stdio.h>

#define M 18
#define D 5


int hash(int k) {
    return k % 17;
}

int main() {
    int a[M] = {0};
    int x;
    scanf("%d", &x);
    int pos = hash(x);
    while (a[pos] != 0) {
        pos = (pos + D) % M;
    }
    a[pos] = x;
    printf("%d pos: %d\n", x, pos);

    return 0;
}