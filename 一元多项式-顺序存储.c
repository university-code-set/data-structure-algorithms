/* 一元多项式的一些概念：
 * 一元多项式的总项数为最高次幂 + 1
 * 稀疏度：非零系数的数量与多项式的次数之间的比例，稀疏度 = 非零系数项的数量 / 零系数项的数量
 * 例如一个一元多项式（该多项式最高次幂为3）：P(x) = 2x
 * 上述一元多项式只显示了一项，也就是说有3项的系数是为0的，所以该多项式的稀疏度为：1 / 3 ≈ 0.3
 * 当稀疏度接近0时，我们可以认为这个一元多项式是稀疏的；接近1则是稠密的。
 * 一元多项式的计算规则与普通多项式的计算规则一致。
 * 在本次代码中，规定稀疏度小于等于0.2那么就代表稀疏
 * */
#include <stdio.h>

#define LEN 20


/* 定义多项式结点类型 */
typedef struct {
    int coefficient;  // 该项的系数
    int degree;  // 该项的次数
    int is_flag;  // 是否被标记
}polynomial_node;

/* 一元多项式类型 */
typedef struct {
    int length;  // 该一元多项式的项数
    int max_degree;  // 最高次幂
    polynomial_node items[LEN * 2];  // 存储整个一元多项式
}Polynomial;

void init_polynomial(Polynomial *p) {
    /* 初始化一元多项式 */
    int degree;
    printf("请输入该一元多项式的最大次幂：");
    scanf("%d", &p->max_degree);
    p->length = p->max_degree + 1;  // 项数为最高次幂 + 1
    printf("你将要输入%d项，并且每一项最大次幂不能超过%d且指数不能重复\n", p->length, p->max_degree);
    printf("请依次输入该一元多项式的系数和该项的幂：\n");
    for(int i = 0; i < p->length; i++) {
        printf("请输入第%d项的系数：", i + 1);
        scanf("%d", &p->items[i].coefficient);  // 输入系数
        printf("请输入第%d项未知数的指数：", i + 1);
        while (1) {
            scanf("%d", &degree);  // 输入该项对应的幂
            if(degree <= p->max_degree) {
                p->items[i].degree = degree;
                break;
            }
            else {
                printf("该项的最大次幂超过了%d，请重新输入该项的幂：", p->max_degree);
            }
        }
        p->items[i].is_flag = 0;
    }
}

void print_polynomial(Polynomial *p) {
    /* 输出该一元多项式 */
    for(int i = 0; i < p->length; i++) {
        if(p->items[i].coefficient == 0) {  // 该项系数为0，则跳过本次循环
            continue;
        }
        if(p->items[i].degree == 0) {  // 指数为零则直接输出系数
            if(p->items[i].coefficient > 0 && i != 0) {
                printf("+%d", p->items[i].coefficient);
            }
            else {
                printf("%d", p->items[i].coefficient);
            }
        }
        else {  // 指数不为零则系数和指数都要输出
            if(p->items[i].coefficient > 0 && i != 0) {
                printf("+%dx^%d", p->items[i].coefficient, p->items[i].degree);
            }
            else {
                printf("%dx^%d", p->items[i].coefficient, p->items[i].degree);
            }
        }
    }
}

void ascending_sequence(Polynomial *p) {
    /* 升幂排序（冒泡排序） */
    int i, j, flag;
    polynomial_node change;
    for (i = 1; i < p->length; i++) {
        flag = 0;
        for (j = 0; j < p->length - i; j++) {
            if (p->items[j].degree > p->items[j + 1].degree) {  // 降序符号为小于，升序符号为大于
                /* 交换位置 */
                change = p->items[j];
                p->items[j] = p->items[j + 1];
                p->items[j + 1] = change;
                flag = 1;
            }
        }
        if (flag == 0) {
            break;
        }
    }
}

void descending_sequence(Polynomial *p) {
    /* 降幂排序（冒泡排序） */
    int i, j, flag;
    polynomial_node change;
    for (i = 1; i < p->length; i++) {
        flag = 0;
        for (j = 0; j < p->length - i; j++) {
            if (p->items[j].degree < p->items[j + 1].degree) {  // 降序符号为小于，升序符号为大于
                /* 交换位置 */
                change = p->items[j];
                p->items[j] = p->items[j + 1];
                p->items[j + 1] = change;
                flag = 1;
            }
        }
        if (flag == 0) {
            break;
        }
    }
}

void is_sparse(Polynomial *p) {
    /* 判断该多项式是否稀疏 */
    int num_not_zero = 0;  // 非零系数项总数
    int num_zero = 0;  // 零系数项总数
    double sparse;  // 稀疏度
    // 获取该多项式的零系数项总数和非零系数项总数
    for(int i = 0; i < p->length; i++) {
        if(p->items[i].coefficient == 0) {
            num_zero++;
        }
        if(p->items[i].coefficient != 0) {
            num_not_zero++;
        }
    }
    sparse = (double)num_not_zero / (double)num_zero;  // 计算稀疏度
    if(sparse <= 0.2) {
        printf("该一元多项式稀疏\n");
    }
    else {
        printf("该一元多项式不稀疏\n");
    }
}

void append_new_polynomial(Polynomial *p, int coefficient, int degree) {
    /* 为新的一元多项式追加值 */
    p->items[p->length].coefficient = coefficient;
    p->items[p->length].degree = degree;
    p->length++;
}

void standard_output_polynomial(Polynomial *p) {
    /* 分别按照升幂和降幂输出多项式 */
    printf("升幂顺序：");
    print_polynomial(p);
    printf("\n降幂顺序：");
    descending_sequence(p);
    print_polynomial(p);
    printf("\n");
}

void plus_polynomial(Polynomial *p1, Polynomial *p2) {
    /* 一元多项式的加法 */
    int min_length = p1->length < p2->length ? p1->length : p2->length;  // 选择两个多项式中项数最少的一个
    int i;
    Polynomial new_polynomial;  // 创建一个新的多项式，用于存储相加后的多项式
    new_polynomial.length = 0;
    // 将两式按照升幂排序，有利于做计算
    ascending_sequence(p1);
    ascending_sequence(p2);
    printf("两多项式相加后的结果为：\n");
    for(i = 0; i < min_length; i++) {
        new_polynomial.items[new_polynomial.length].degree = p1->items[i].degree;
        new_polynomial.items[new_polynomial.length].coefficient = p1->items[i].coefficient + p2->items[i].coefficient;
        new_polynomial.length++;
    }
    if(p1->length == p2->length) {  // 如果两式长度相等，那么相加后可直接输出
        standard_output_polynomial(&new_polynomial);
        return;
    }
    // 如果两式长度不相等，那么需要将较长的式子剩下的部分追加到新的式子里面
    if(min_length == p1->length) {  // 较短的式子
        while (i < p2->length) {  // 较长的式子
            append_new_polynomial(&new_polynomial, p2->items[i].coefficient, p2->items[i].degree);
            i++;
        }
    }
    else {
        while (i < p1->length) {  // 较长的式子
            append_new_polynomial(&new_polynomial, p1->items[i].coefficient, p1->items[i].degree);
            i++;
        }
    }
    standard_output_polynomial(&new_polynomial);
}

void reduce_polynomial(Polynomial *p1, Polynomial *p2) {
    /* 一元多项式的减法 */
    int i;
    Polynomial new_polynomial;  // 创建一个新的多项式，用于存储相减后的多项式
    new_polynomial.length = 0;
    // 将两式按照升幂排序，有利于做计算
    ascending_sequence(p1);
    ascending_sequence(p2);
    printf("两多项式相减后的结果为：\n");
    if(p1->length == p2->length) {  // 两多项式项数一致，那么直接相减
        for(i = 0; i < p1->length; i++) {
            new_polynomial.items[new_polynomial.length].degree = p1->items[i].degree;
            new_polynomial.items[new_polynomial.length].coefficient = p1->items[i].coefficient - p2->items[i].coefficient;
            new_polynomial.length++;
        }
        standard_output_polynomial(&new_polynomial);
    }
    else if(p1->length > p2->length) {  // 一式的长度大于二式的长度，那么直接将一式多出的部分追加到新的式子
        for(i = 0; i < p2->length; i++) {
            new_polynomial.items[new_polynomial.length].degree = p1->items[i].degree;
            new_polynomial.items[new_polynomial.length].coefficient = p1->items[i].coefficient - p2->items[i].coefficient;
            new_polynomial.length++;
        }
        while (i < p1->length) {
            append_new_polynomial(&new_polynomial, p1->items[i].coefficient, p1->items[i].degree);
            i++;
        }
        standard_output_polynomial(&new_polynomial);
    }
    else {  // 一式的长度小于二式的长度，那么需要将一式中多出的部分的系数取相反数，再追加到新的式子里面
        for(i = 0; i < p1->length; i++) {
            new_polynomial.items[new_polynomial.length].degree = p1->items[i].degree;
            new_polynomial.items[new_polynomial.length].coefficient = p1->items[i].coefficient - p2->items[i].coefficient;
            new_polynomial.length++;
        }
        while (i < p2->length) {
            append_new_polynomial(&new_polynomial, -p2->items[i].coefficient, p2->items[i].degree);
            i++;
        }
        standard_output_polynomial(&new_polynomial);
    }
}

void combine_same_polynomial(Polynomial *p) {
    /* 合并同类项 */
    int current_degree;
    for(int i = 0; i < p->length; i++) {
        current_degree = p->items[i].degree;  // 获取当前项的幂
        for(int j = i + 1; j < p->length; j++) {  // 从第i + 1项开始遍历重复的项
            if(current_degree == p->items[j].degree && p->items[j].is_flag != 1) {
                p->items[j].is_flag = 1;  // 标记该重复项，表示该项已经参加过计算，后续将不参加计算
                p->items[i].coefficient += p->items[j].coefficient;  // 找到重复项，那么系数相加
                p->items[j].coefficient = 0;  // 清除该系数，使输出函数跳过该项
            }
        }
    }
}

void multiply_polynomial(Polynomial *p1, Polynomial *p2) {
    /* 一元多项式乘法 */
    Polynomial new_polynomial;  // 创建一个新的多项式，用于存储相乘后的多项式
    new_polynomial.length = 0;
    // 用双层循环实现乘法分配律
    for(int i = 0; i < p1->length; i++) {
        for(int j = 0; j < p2->length; j++) {
            new_polynomial.items[new_polynomial.length].coefficient = p1->items[i].coefficient * p2->items[j].coefficient;
            new_polynomial.items[new_polynomial.length].degree = p1->items[i].degree + p2->items[j].degree;
            new_polynomial.length++;
        }
    }
    printf("两多项式相乘后的结果为：\n");
    combine_same_polynomial(&new_polynomial);  // 合并同类项
    standard_output_polynomial(&new_polynomial);
}

int main() {
    int user_choice;
    Polynomial a, b;
    printf("在使用该程序前，请先录入两个一元多项式：\n");
    printf("请输入第一个一元多项式\n");
    init_polynomial(&a);
    printf("请输入第二个一元多项式\n");
    init_polynomial(&b);
    printf("两个一元多项式初始化成功！\n");
    printf("-------------一元多项式计算器-------------\n");
    printf("下面，你可以选择对应的功能对这两个多项式进行操作\n");
    while (1) {
        printf("\n此计算器支持的功能有：\n");
        printf("1-判断一元多项式是否稀疏\n");
        printf("2-实现一元多项式的加法\n");
        printf("3-实现一元多项式的减法\n");
        printf("4-实现一元多项式的乘法\n");
        printf("5-退出程序\n");
        printf("请选择功能（功能前对应的序号即可）：");
        scanf("%d", &user_choice);
        if(user_choice == 1) {
            printf("你需要判断哪个多项式的稀疏度呢？ 1-第一个  2-第二个：");
            scanf("%d", &user_choice);
            user_choice == 1 ? is_sparse(&a) : is_sparse(&b);
        }
        else if(user_choice == 2) {
            plus_polynomial(&a, &b);
        }
        else if(user_choice == 3) {
            reduce_polynomial(&a, &b);
        }
        else if(user_choice == 4) {
            multiply_polynomial(&a, &b);
        }
        else if(user_choice == 5) {
            printf("是否退出程序？（1-是  2-否）：");
            scanf("%d", &user_choice);
            if(user_choice == 1) {
                printf("已安全退出程序！");
                break;
            }
        }
    }
    return 0;
}
