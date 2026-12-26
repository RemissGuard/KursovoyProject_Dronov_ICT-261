#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../KursovoyProject_Dronov_ICT-261/stats.h"
#include "../KursovoyProject_Dronov_ICT-261/process.h"

static int total = 0;
static int failed = 0;

/* Проверка условия: печатает строку при ошибке и ведёт счётчики */
static void check(int condition, const char* name)
{
    total++;
    if (!condition)
    {
        failed++;
        printf("FAIL: %s\n", name);
    }
}

static int near(double a, double b)
{
    return fabs(a - b) < 1e-9;
}

int main(void)
{
    system("chcp 65001");
    int w[16], v, i;
    int a1[] = { 7 };
    int a2[] = { 3, 1, 2, 5, 4, 4 };
    int a3[] = { 5, 5, 5, 5 };
    int a4[] = { -3, -7, -1, -9, -2 };
    int a5[] = { 4, 1, 4, 0, 4, 2, 2, 3 };
    double r;

    /* n == 0 */
    check(!stats_mean(a1, 0, &r), "n=0: mean возвращает 0");
    check(!stats_median(a1, 0, w, &r), "n=0: median возвращает 0");
    check(!stats_first_max(a1, 0, &v, &i), "n=0: first_max возвращает 0");
    check(stats_local_minima_count(a1, 0) == 0, "n=0: минимумов 0");

    /* n == 1 */
    check(stats_mean(a1, 1, &r) && near(r, 7), "n=1: среднее 7");
    check(stats_median(a1, 1, w, &r) && near(r, 7), "n=1: медиана 7");
    check(stats_first_max(a1, 1, &v, &i) && v == 7 && i == 0, "n=1: максимум 7, индекс 0");
    check(stats_local_minima_count(a1, 1) == 0, "n=1: минимумов 0");

    /* несколько элементов, чётное n */
    check(stats_mean(a2, 6, &r) && near(r, 19.0 / 6), "среднее 19/6");
    check(stats_median(a2, 6, w, &r) && near(r, 3.5), "медиана 3.5");
    check(a2[0] == 3 && a2[1] == 1 && a2[5] == 4, "исходный массив не изменён");
    check(stats_first_max(a2, 6, &v, &i) && v == 5 && i == 3, "максимум 5, индекс 3");
    check(stats_local_minima_count(a2, 6) == 1, "минимумов 1");

    /* одинаковые значения */
    check(stats_mean(a3, 4, &r) && near(r, 5), "одинаковые: среднее 5");
    check(stats_median(a3, 4, w, &r) && near(r, 5), "одинаковые: медиана 5");
    check(stats_first_max(a3, 4, &v, &i) && v == 5 && i == 0, "одинаковые: первый максимум индекс 0");
    check(stats_local_minima_count(a3, 4) == 0, "одинаковые: минимумов 0");

    /* отрицательные значения */
    check(stats_mean(a4, 5, &r) && near(r, -4.4), "отрицательные: среднее -4.4");
    check(stats_median(a4, 5, w, &r) && near(r, -3), "отрицательные: медиана -3");
    check(stats_first_max(a4, 5, &v, &i) && v == -1 && i == 2, "отрицательные: максимум -1, индекс 2");
    check(stats_local_minima_count(a4, 5) == 2, "отрицательные: минимумов 2");

    /* повторяющиеся максимумы и плато: отсортировано 0,1,2,2,3,4,4,4 */
    check(stats_first_max(a5, 8, &v, &i) && v == 4 && i == 0, "повторы: первый максимум индекс 0");
    check(stats_median(a5, 8, w, &r) && near(r, 2.5), "повторы: медиана 2.5");
    check(stats_local_minima_count(a5, 8) == 2, "плато 2,2 не считается: минимумов 2");

    /* переполнение ёмкости и пустой файл */
    {
        FILE* f;
        int d[4], cnt = -1;

        f = fopen("tmp_over.txt", "w");
        if (f == NULL)
        {
            puts("Не удалось создать временный файл");
            return 1;
        }
        for (i = 0; i < 10; i++) fprintf(f, "%d\n", i);
        fclose(f);

        f = fopen("tmp_over.txt", "r");
        process_stream(f, 0, 100, 0, MODE_SHORT, d, 4, &cnt);
        fclose(f);
        check(cnt == 4, "переполнение: count == ёмкости (4)");
        check(d[0] == 5 && d[3] == 17, "переполнение: записаны первые 4 значения Q");

        f = fopen("tmp_empty.txt", "w");
        if (f != NULL) fclose(f);
        f = fopen("tmp_empty.txt", "r");
        cnt = -1;
        process_stream(f, 0, 100, 0, MODE_SHORT, d, 4, &cnt);
        fclose(f);
        check(cnt == 0, "пустой файл: count == 0");

        remove("tmp_over.txt");
        remove("tmp_empty.txt");
    }

    printf("Проверок: %d, провалено: %d\n", total, failed);
    if (failed == 0) puts("ALL TESTS PASSED");
    return failed == 0 ? 0 : 1;
}
