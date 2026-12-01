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
    int x, lcl, ucl, a, q, r, k, n, read, res, stop;
    char buf[250];
    stop = 0;
    read = 0;
    k = 0;
    puts("Введите значение верхней и нижней границы для Q(x)");
    lcl = read_int();
    ucl = read_int();
    puts("Введите желаемое количество измерений");
    n = read_int();
    if (n <= 0) {
        puts("Количество измерений должно быть положительным");
        return 1;
    }
    int* Data = malloc(n * sizeof(int));
    if (Data == NULL) {
        puts("Ошибка выделения памяти");
        return 1;
    }
    FILE* file = fopen("input.txt", "r");
    if (file == NULL)
    {
        printf("Не удалось открыть файл");
        return 1;
    }
    while (k < n)
    {
        res = fscanf(file, "%d", &x);

        if (res == 1) {
            read++;
            q = calc_q(x);
            Data[k] = q;
            k++;
            r = check_state(q, lcl, ucl);
            puts("\nЗдравствуйте, это программа для вычисления значения давления Q(x) компрессорной установки");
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
            } while (a != 0);
            continue;
        }

        if (res == 0)
        {
            fscanf(file, "%249s", buf);
            printf("Некорректная запись в файле: \"%s\" — пропущено\n", buf);
            continue;
        }
        if (feof(file))
        {
            if (read == 0)
            {
                puts("Файл input.txt пуст или не содержит корректных чисел");
                fclose(file);
                free(Data);
                return 1;
            }
            puts("Достигнут конец файла — чтение завершено");
            break;
        }
        if (ferror(file)) {
            puts("Ошибка чтения файла");
            fclose(file);
            free(Data);
            return 1;
        }
    }
    if (k == 0 && !stop)
    {
        puts("Не удалось прочитать ни одного значения x — работа завершена");
        fclose(file);
        free(Data);
        return 1;
    }
    fclose(file);
    free(Data);
    return 0;
}