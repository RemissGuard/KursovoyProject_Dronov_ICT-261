#ifndef HEADER_H
#define HEADER_H
int calc_q(int x);
int check_state(int q, int lcl, int ucl);
int read_int(void);
double calc_average(int* Data, int n);
double calc_median(int* Data, int n);
double calc_first_max(int* Data, int n);
int count_local_min(int* Data, int n);
#endif