#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include "header.h"
int main()
{
    system("chcp 65001");
    int x, lcl, ucl, a, q, r, k, n, res;
    k = 0;
    FILE* file = fopen("input.txt", "r");
    if (file == NULL)
    {
        printf("Не удалось открыть файл");
        return 1;
    }
    puts("\nЗдравствуйте, это программа для вычисления значения давления Q(x) компрессорной установки на основе входного значения x, взятого из файла input.txt");
    puts("Введите значение верхней и нижней границы для Q(x)");
    lcl = read_int();
    ucl = read_int();
    if (lcl > ucl)
    {
        puts("Ошибка: lcl > ucl"); fclose(file); return 1; 
    }
    puts("Введите желаемое количество измерений");
    n = read_int();
    if (n <= 0)
    {
        puts("Количество измерений должно быть положительным");
        fclose(file);
        return 1;
    }
   
    while (k < n)
    {
        res = read_value_from_file(file, &x);
        if (res == 0)
        {
            q = calc_q(x);
            k++;
            r = check_state(q, lcl, ucl);
            do
            {
                puts("\nВыберите действие");
                puts("\n1 - Вывести значение Q(x) и проверить значение на соответствие заданному диапазону\n0 - Завершить действия с данным x и перейти к следующему\n");
                a = read_int();
                switch (a)
                {
                case(1):
                    printf("\nЗначение Q(x) = %d бар(-а)\n", q);
                    puts("***************************************");
                    printf("0 - Значение Q(x) входит в указанный диапазон\n1 - Значение Q(x) не входит в указаннуй диапазон\n");
                    printf("\nОтвет: %d\n", r);
                    puts("***************************************\n");
                    break;
                case(0):
                    break;
                default:
                    puts("\nНеверная команда");
                }
            } while (a != 0);
        }
        else if (res == 1)
        {
            puts("Достигнут конец файла — чтение завершено");
            break;
        }
        else if (res == -1)
        {
            puts("Некорректная строка - пропущена");
        }
        else
        {
            puts("Ошибка чтения файла");
            fclose(file);
            return 1;
        }
    }
    if (k == 0)
    {
        puts("Не удалось прочитать ни одного значения x — работа завершена");
        fclose(file);
        return 1;
    }
    if (k < n)
    {
        printf("Обработано %d из %d измерений (в файле недостаточно данных)", k, n);
        fclose(file);
        return 0;
    }
    else 
    {
        puts("Достигнут конец файла — чтение завершено");
        fclose(file);
        return 0;
    }
}