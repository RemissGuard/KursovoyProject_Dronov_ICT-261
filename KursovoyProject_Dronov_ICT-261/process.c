#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "process.h"

/* Чтение целого числа из стандартного ввода. Возвращает прочитанное значение; признак успеха/ошибки — в *ok. */
int read_int(int* ok)
{
    int x;
    int result;

    if (ok) *ok = 0;

    while ((result = scanf("%d", &x)) != 1)
    {
        if (result == EOF)
        {
            if (ok) *ok = 0;
            return 0;
        }
        while (getchar() != '\n');
    }

    if (ok) *ok = 1;
    return x; 
}

/* Чтение одного целого значения из потока. x — выходной параметр; возвращает статус чтения. */
ReadStatus read_value(FILE* f, int* x)
{
    int res = fscanf(f, "%d", x);

    if (res == 1)
    {
        return READ_OK;
    }

    if (res == EOF)
    {
        if (ferror(f))
        {
            return READ_ERROR;
        }
        return READ_EOF;
    }

    int ch;
    while ((ch = fgetc(f)) != '\n' && ch != EOF) {}
    if (ch == EOF && ferror(f))
    {
        return READ_ERROR;
    }
    return READ_INVALID;
}

/* Вычисление Q(x). */
int calc_q(int x)
{
    if (x < -10) return 0;
    else if (x < 5) return 4 * x + 5;
    else if (x >= 5 && x < 10) return 2 * x + 15;
    return x + 25;
}

/* Проверка попадания значения q в диапазон [lcl; ucl]. */
State check_state(int q, int lcl, int ucl)
{
    if (q >= lcl && q <= ucl) return STATE_OK;
    return STATE_NOT_OK;
}

/* Вывод состояния с текстовой расшифровкой. */
void print_state(int q, int lcl, int ucl, State state)
{
    if (state == STATE_OK)
    {
        printf("Q=%d — в диапазоне [%d; %d]\n", q, lcl, ucl);
    }
    else
    {
        printf("Q=%d — вне диапазона [%d; %d]\n", q, lcl, ucl);
    }
}

/* Вывод итогового сообщения об обработке. */
void print_summary(int processed, int requested)
{
    if (processed == 0)
    {
        puts("Не удалось прочитать ни одного значения x — работа завершена");
    }
    else if (requested != 0 && processed < requested)
    {
        printf("Обработано %d из %d измерений (в потоке недостаточно данных)\n",
            processed, requested);
    }
    else
    {
        puts("Обработка завершена");
    }
}

/* Потоковая обработка входных данных: x -> Q(x) -> проверка диапазона -> вывод -> следующая запись. */
void process_stream(FILE* f, int lcl, int ucl, int n, OutputMode mode)
{
    int x, q;
    int processed = 0;
    ReadStatus status;
    State state;

    if (f != stdin)
    {
        rewind(f);
    }

    while (n == 0 || processed < n)
    {
        status = read_value(f, &x);

        if (status == READ_OK)
        {
            q = calc_q(x);
            state = check_state(q, lcl, ucl);
            processed++;

            if (mode == MODE_SHORT)
            {
                printf("x=%d  Q=%d  STATE=%d\n", x, q, (int)state);
            }
            else
            {
                printf("x=%d  Q=%d  STATE=%d  ", x, q, (int)state);
                print_state(q, lcl, ucl, state);
            }
        }
        else if (status == READ_EOF)
        {
            puts("Достигнут конец потока — чтение завершено");
            break;
        }
        else if (status == READ_INVALID)
        {
            puts("Некорректная строка - пропущена");
        }
        else
        {
            puts("Ошибка чтения потока");
            break;
        }
    }

    print_summary(processed, n);
}