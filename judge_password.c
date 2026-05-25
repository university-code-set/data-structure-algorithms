#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
1、密码位数大于等于6位且小于等于16位
2、密码必须包含数字和大小写字母且存在字符
*/

int judge_length(char *password) {
    /*判断密码位数*/
    int length;
    length = strlen(password);
    if (length >= 6 && length <= 16) {
        return 1;  // 位数合法
    }
    return 0;  // 位数不合法
}

int judge_digit(char *password) {
    /*判断是否有数字*/
    int i;
    for (i = 0; *(password + i) != '\0'; i++) {
        if (isdigit(*(password + i))) {
            return 1;  // 密码存在数字
        }
    }
    return 0; // 密码不存在数字
}

int judge_letter(char *password) {
    /*判断是否有大写和小写字母*/
    int i, flag_Up, flag_Down;
    flag_Up = 0;
    flag_Down = 0;
    for (i = 0; *(password + i) != '\0'; i++) {
        if (*(password + i) >= 'a' && *(password + i) <= 'z') {
            flag_Down = 1;
        }
        if (*(password + i) >= 'A' && *(password + i) <= 'Z') {
            flag_Up = 1;
        }
    }
    if (flag_Down == 1 && flag_Up == 1) {
        return 1; // 密码包含大小写
    } else if (flag_Down == 1 && flag_Up == 0) {
        return 2;  // 密码只有小写
    } else if (flag_Down == 0 && flag_Up == 1) {
        return 3;  // 密码只有大写
    } else {
        return 0;  // 密码大写和小写都没有
    }
}

int judge_char(char *password) {
    /*判断是否有字符*/
    int i, result;
    result = 0;
    for (i = 0; *(password + i) != '\0'; i++) {
        if (*(password + i) >= 'a' && *(password + i) <= 'z') {
            result++;
        }
        if (*(password + i) >= 'A' && *(password + i) <= 'Z') {
            result++;
        }
        if (*(password + i) >= '0' && *(password + i) <= '9') {
            result++;
        }
    }
    if (result == strlen(password)) {
        return 0; // 密码不存在字符
    }
    return 1; // 密码存在字符
}

int main() {
    char password[50];  // 字符串，存放密码
    int length, digit, letter, Char;
    printf("请输入密码:");
    scanf("%s", password);
    length = judge_length(password);
    digit = judge_digit(password);
    letter = judge_letter(password);
    Char = judge_char(password);
    if (length && digit && letter == 1 && Char) {
        printf("密码合法");
    }
    else {
        printf("密码不合法\n不合法原因:");
        if (!(length)) {
            if (strlen(password) < 6) {
                printf("密码位数小于6位 ");
            } else {
                printf("密码位数大于16位 ");
            }
        }
        if (!(digit)) {
            printf("密码没有数字 ");
        }
        if (!(Char)) {
            printf("密码没有字符 ");
        }
        switch (letter) {
            case 0:
                printf("密码没有字母");
                break;
            case 2:
                printf("密码没有大写字母");
                break;
            case 3:
                printf("密码没有小写字母");
                break;
        }
    }
    return 0;
}
