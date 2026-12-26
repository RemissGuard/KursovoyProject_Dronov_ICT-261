#include "stats.h"
#include <stdio.h>
int stats_mean(const int* data, int n, double* result)
{
    long long sum = 0;
    int i;

    if (data == NULL || result == NULL || n <= 0) return 0;

    for (i = 0; i < n; i++)
    {
        sum += data[i];
    }
    *result = (double)sum / n;
    return 1;
}

int stats_median(const int* data, int n, int* work, double* result)
{
    int i, j, key;

    if (data == NULL || work == NULL || result == NULL || n <= 0) return 0;

    /* копия + сортировка вставками: исходный порядок Q сохраняется */
    for (i = 0; i < n; i++)
    {
        key = data[i];
        j = i - 1;
        while (j >= 0 && work[j] > key)
        {
            work[j + 1] = work[j];
            j--;
        }
        work[j + 1] = key;
    }

    if (n % 2 == 1)
    {
        *result = work[n / 2];
    }
    else
    {
        *result = ((double)work[n / 2 - 1] + (double)work[n / 2]) / 2.0;
    }
    return 1;
}

int stats_first_max(const int* data, int n, int* value, int* index)
{
    int i, max_i = 0;

    if (data == NULL || value == NULL || index == NULL || n <= 0) return 0;

    for (i = 1; i < n; i++)
    {
        if (data[i] > data[max_i]) /* строго больше -> остаётся первое вхождение */
        {
            max_i = i;
        }
    }
    *value = data[max_i];
    *index = max_i;
    return 1;
}

int stats_local_minima_count(const int* data, int n)
{
    int i, count = 0;

    if (data == NULL || n < 3) return 0;

    for (i = 1; i < n - 1; i++)
    {
        if (data[i] < data[i - 1] && data[i] < data[i + 1])
        {
            count++;
        }
    }
    return count;
}
