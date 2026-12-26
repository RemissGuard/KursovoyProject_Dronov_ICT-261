#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "stats.h"
#include "process.h"
/* Чтение целого числа из стандартного ввода.
   Возвращает ReadStatus; при READ_OK значение записывается в *value. */
ReadStatus read_int(int* value)
{
    int x;
    int result;

    while ((result = scanf("%d", &x)) != 1)
    {
        if (result == EOF)
        {
            return READ_EOF;
        }
        /* Очистка строки до '\n' с проверкой на EOF — иначе зависание при EOF */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        if (ch == EOF)
        {
            return READ_EOF;
        }
    }

    if (value) *value = x;
    return READ_OK;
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
    else if (x < 10) return 2 * x + 15;
    return x + 25;
}

/* Проверка попадания значения q в диапазон [lcl; ucl]. */
State check_state(int q, int lcl, int ucl)
{
    if (q < lcl) return STATE_LOW;
    if (q > ucl) return STATE_HIGH;
    return STATE_OK;
}

/* Вывод результата одного измерения: x, Q и расшифровка состояния. */
void print_state(int x, int q, int lcl, int ucl, State state)
{
    printf("x=%d  Q=%d  STATE=%d  ", x, q, (int)state);

    if (state == STATE_OK)
    {
        printf("в диапазоне [%d; %d]\n", lcl, ucl);
    }
    else if (state == STATE_LOW)
    {
        printf("ниже нижней границы [%d; %d]\n", lcl, ucl);
    }
    else
    {
        printf("выше верхней границы [%d; %d]\n", lcl, ucl);
    }
}

/* Потоковая обработка входных данных: x -> Q(x) -> проверка диапазона -> вывод -> следующая запись. */
void process_stream(FILE* f, int lcl, int ucl, int n, OutputMode mode,
    int* data, int capacity, int* count)
{
    int x, q;
    int processed = 0;
    ReadStatus status;
    State state;
    int overflow = 0;

    if (count != NULL) *count = 0;
    if (f == NULL || data == NULL || capacity <= 0 || count == NULL)
    {
        puts("Ошибка: некорректные параметры обработки");
        return;
    }

    if (f != stdin)
    {
        rewind(f);
    }

    while (n == 0 || processed < n)
    {
        /* проверка свободной ёмкости до чтения: запись за границы массива невозможна */
        if (processed >= capacity)
        {
            printf("Массив накопления заполнен (%d элементов) — чтение остановлено\n", capacity);
            overflow = 1;
            break;
        }

        status = read_value(f, &x);

        if (status == READ_OK)
        {
            q = calc_q(x);
            state = check_state(q, lcl, ucl);
            data[processed] = q;
            processed++;

            if (mode == MODE_SHORT)
            {
                printf("x=%d  Q=%d  STATE=%d\n", x, q, (int)state);
            }
            else
            {
                print_state(x, q, lcl, ucl, state);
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

    *count = processed;

    /* Итоговое сообщение встроено в process_stream — отдельная функция-однодневка удалена */
    if (processed == 0)
    {
        puts("Не удалось прочитать ни одного значения x — работа завершена");
    }
    else if (n != 0 && processed < n && !overflow)
    {
        printf("Обработано %d из %d измерений (в потоке недостаточно данных)\n",
            processed, n);
    }
    else
    {
        puts("Обработка завершена");
    }
}

/* Запрос n для stdin (n > 0). Возвращает 1 при успехе, 0 при прерывании ввода. */
int prompt_n_for_stdin(int* n)
{
    ReadStatus st;
    do
    {
        puts("Введите количество измерений n (n > 0):");
        st = read_int(n);
        if (st == READ_EOF)
        {
            puts("Ввод прерван");
            *n = 0;
            return 0;
        }
        if (*n <= 0)
        {
            puts("Ошибка: для stdin n должно быть положительным (n > 0).");
        }
    } while (*n <= 0);
    return 1;
}

/* Вывод статистики по накопленному массиву Q (вычисления — в stats.c, здесь только печать). */
void print_statistics(const int* data, int count, int* work)
{
    double mean, median;
    int max_value, max_index;

    puts("\n--- Статистика по Q ---");
    printf("Количество значений n = %d\n", count);

    if (!stats_mean(data, count, &mean) ||
        !stats_median(data, count, work, &median) ||
        !stats_first_max(data, count, &max_value, &max_index))
    {
        puts("Нет данных для статистики (n = 0)");
        return;
    }

    printf("Среднее: %.2f\n", mean);
    printf("Медиана: %.2f\n", median);
    printf("Первый максимум: %d (индекс %d)\n", max_value, max_index);
    printf("Количество локальных минимумов: %d\n", stats_local_minima_count(data, count));
}