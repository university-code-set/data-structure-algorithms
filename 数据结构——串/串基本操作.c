/*
 * 实现串的方式同样有两种：一种是顺序，另一种就是链式
 * 但是由于串的特殊性，用链式来实现串的储存方式不太实用
 * 所以一般用顺序表来实现串.
 * 串的操作算法（从左往右难度依次递增）：
 *      求串的长度、串的赋值、输出串、比较串、指定下标求子串（切片）、串的拼接、匹配子串、删除子串、插入串、替换子串
 *
 * */

#include <stdio.h>
#define LEN 10


/* 构造串 */
typedef struct {
    char string[LEN];
    int length;
}String;

int get_str_len(String *str) {
    /* 求串长度 */
    int length = 0;
    while (str->string[length] != '\0') {
        length++;
    }
    return length;
}

void init_string(String *str) {
    /* 串的初始化 */
//    printf("Please input string:\n");
    gets(str->string);  // 从键盘输入一串字符串并赋值给string
    str->length = get_str_len(str);
}

void output_string(String *s) {
    /* 输出串 */
    int i = 0;
    while (s->string[i] != '\0') {
        printf("%c", s->string[i]);
        i++;
    }
}

int string_compare(String *s, String *t) {
    /* 比较两串是否相等 */
    if(s->length != t->length) {
        return 0;
    }
    for (int i = 0; i < s->length; i++) {
        if(s->string[i] != t->string[i]) {
            return 0;
        }
    }
    return 1;
}

void get_substring(String *str, int start, int end) {
    /* 求子串  start：子字符串起始位置（非下标） end：子字符串结束位置（非下标） */
    if(start <= 0 || end > str->length) {
        printf("Arguments error!");
        return;
    }
//    printf("Substring is:");
    for(int i = start - 1; i < end; i++) {  // end = start + len - 1
        printf("%c", str->string[i]);
    }
}

void string_append(String *s, String *t) {
    /* 字符串拼接 */
    if(s->length == LEN) {  // 当前字符串已满
        printf("This string is full, append failed");
        return;
    }
    if(s->length + t->length > LEN) {  // 拼接后的字符串长度超过当前字符串长度
        printf("The new string is too long");
        return;
    }
    for(int i = 0; i < t->length; i++) {
        s->string[s->length] = t->string[i];
        s->length++;
    }
    s->string[s->length] = '\0';
}

int match_substring(String *s, String *t) {
    /* 匹配子串，返回子串第一次出现的下标 */
    int i = 0, j = 0, index;
    index = 0;  // 标记子串第一次出现的下标
    while (i < s->length && j < t->length) {
        if(s->string[i] == t->string[j]) {
            j++;
            i++;
        }
        else {
            /* 若前一次匹配成功，那么i返回第一次匹配成功的位置；若一次没匹配成功，那么i++ */
            i = i - j + 1;
            j = 0;
            index++;
        }
    }
    if(j == t->length) {
        return index;
    }
    return -1;
}

void delete_substring(String *s, int start, int end) {
    /* 删除子串 start：子字符串起始位置（非下标） end：子字符串结束位置（非下标） */
    if(start <= 0 || end > s->length) {
        printf("Arguments error!");
        return;
    }
    int index = start - 1;
    for(int i = end; i < s->length; i++) {  // end = len + start - 1
        s->string[index] = s->string[i];  // 将end后的元素加到从index开始往后的位置
        index++;
    }
    s->length = s->length - (end - start + 1);
    s->string[s->length] = '\0';
}

void insert_substring(String *s, String *t, int index) {
    /* 在第index个元素之前插入新子串 */
    if(s->length == LEN) {  // 当前字符串已满
        printf("This string is full, insert failed");
    }
    else if(s->length + t->length >= LEN) {  // 插入后的字符串长度越界
        printf("The new string is too long");
    }
    else if(index > s->length || index <= 0) {  // 插入的位置不在有效范围内
        printf("'Index' argument error!");
    }
    else {
        for(int i = s->length - 1; i >= index - 1; i--) {
            s->string[i + t->length] = s->string[i];
        }
        for(int j = 0; j < t->length; j++) {
            s->string[index - 1 + j] = t->string[j];
        }
        s->string[s->length + t->length] = '\0';
        s->length += t->length;
    }
}

void string_replace(String *s, String *t, String *r) {
    /* 替换子串 */
    if(match_substring(s, t) == -1) {
        printf("Match failed");
        return;
    }
    int index, start, end;
    while (1) {
        index = match_substring(s, t);
        if(index == -1) {
            break;
        }
        if((index + t->length) == s->length) {  // 被替换的子串在最后
            start = index + 1;
            end = (index + 1) + t->length - 1;
            delete_substring(s, start, end);
            string_append(s, r);  // 追加
        }
        else {  // 被替换的子串不在最后
            start = index + 1;
            end = (index + 1) + t->length - 1;
            delete_substring(s, start, end);
            insert_substring(s, r, start);  // 插入
        }
    }
}

int main() {
    String str1, str2, str3;
    init_string(&str1);
    init_string(&str2);
    init_string(&str3);
    string_replace(&str1, &str2, &str3);
    output_string(&str1);
    printf("\n%d", str1.length);
    return 0;
}