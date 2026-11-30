#define _CRT_SECURE_NO_WARNINGS
#define STATE_LOW  0
#define STATE_OK   1
#define STATE_HIGH 2
#include <stdio.h>
int calc_q(int x)
{
    if (x < -10) return 0;
    else if (x < 5) x = 4 * x + 5;
    else if (x >= 5 && x < 10) x = 2 * x + 15;
    else if (x >= 10) x = x + 25;
    return x;
}
int check_state(int q,int lcl,int ucl)
{
    if (q == 0) return STATE_LOW;
    else if (q >= lcl && q <= ucl) return STATE_OK;
    else return STATE_HIGH;
}
int read_int(void)
{
    int x;
    scanf("%d", &x);
    return x;
}
double calc_average(int* Data, int n) {
    int s = 0;
    double aver = 0.0;
    for (int i = 0; i < n; i++) s += Data[i];   
    aver = s / (double)n;
    return aver;
}
double calc_median(int* Data, int n) {
    double med = 0;
    if (n % 2 == 0) med = (Data[n / 2] + Data[n / 2 + 1]) / 2;
    else med = Data[n / 2 + 1];
    return med;
}
double calc_first_max(int* Data, int n) {
    if (n <= 0) return 0;
    double max = Data[0];
    for (int i = 1; i < n; i++)
    {
        if (Data[i] > max) max = Data[i];
    }
    return max;
}
int count_local_min(int* Data, int n) {
    int c = 0;
    for (int i = 1; i < n; i++)
    {
        if (Data[i - 1] >= Data[i] && Data[i + 1] >= Data[i]) c++;
    }
    return c;
}