#define _CRT_SECURE_NO_WARNINGS
#ifndef HEADER_H
#define HEADER_H
#endif
#include<stdio.h>
#include<stdlib.h>
#include"header.h"
int main()
{
    system("chcp 1251");
    int x, lcl, ucl, a, q, r, k, n;
    k = 0;
    puts("Здравствуйте, это программа для вычисления значения давления Q(x) компрессорной установки");
    puts("Введите значение верхней и нижней границы для Q(x)");
    lcl = read_int();
    ucl = read_int();
    puts("Введите желаемое количество измерений");
    n = read_int();
    int *Data = malloc(n * sizeof(int));
    do {
        puts("Введите значение x");
        x = read_int();
        q = calc_q(x);
        Data[k] = q;
        k++;
        r = check_state(q, lcl, ucl);
        puts("\nВыберите действие");
        puts("\n1 - Вывести значение Q(x) и проверить значение на соответствие заданному диапазону\n0 - Конец\n");
        a = read_int();
        switch (a)
        {
        case(1):
            printf("\nЗначение Q(x) = %d бар(-а)\n", q);
            puts("***************************************");
            printf("1 - Значение Q(x) входит в указанный диапазон\n2 - Значение Q(x) не входит в указаннуй диапазон\n0 - Значение x слишком мало\n");
            printf("\nОтвет: %d\n", r);
            puts("***************************************\n");
            break;
        case(0):
            puts("\nКонец");
            break;
        default:
            puts("\nНеверная команда");
        }
    } while (a != 0 && k < n);
    free(Data);
    return 0;
}