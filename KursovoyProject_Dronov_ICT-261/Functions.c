#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "header.h"
int calc_q(int x)
{
    if (x < -10) return 0;
    else if (x < 5) return 4 * x + 5;
    else if (x >= 5 && x < 10) return 2 * x + 15;
    return x + 25;
}
int check_state(int q,int lcl,int ucl)
{
    if (q >= lcl && q <= ucl) return STATE_OK;
    else return STATE_NOT_OK;
}
int read_int(void)
{
    int x;
    int result;
    while ((result = scanf("%d", &x)) != 1) 
    {
        if (result == EOF) 
        {
            return 0;
        }
        while (getchar() != '\n');
    }
    return x;
}
int read_value_from_file(FILE* f, int* x)
{
    int res = fscanf(f, "%d", x);

    if (res == 1)
    {
        return STATE_OK;
    }

    if (res == EOF)
    {
        if (ferror(f))
        {
            return READ_ERROR;
        }
        return STATE_NOT_OK;
    }
    int ch;
    while ((ch = fgetc(f)) != '\n' && ch != EOF) {}
    if (ch == EOF && ferror(f))
    {
        return READ_ERROR;
    }
    return READ_INVALID;
}
double calc_average(int* Data, int n) {
    return 0.0;
}
double calc_median(int* Data, int n) {
    return 0.0;
}
double calc_first_max(int* Data, int n) {
    return 0.0;
}
int count_local_min(int* Data, int n) {
    return 0.0;
}