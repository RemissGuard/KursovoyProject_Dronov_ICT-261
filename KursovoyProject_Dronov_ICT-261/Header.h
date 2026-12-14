#ifndef HEADER_H
#define HEADER_H
#define STATE_OK 0
#define STATE_NOT_OK 1
#define READ_INVALID -1
#define READ_ERROR -2
int calc_q(int x);
int check_state(int q, int lcl, int ucl);
int read_int(void);
int read_value_from_file(FILE* f, int* x);
double calc_average(int* Data, int n);
double calc_median(int* Data, int n);
double calc_first_max(int* Data, int n);
int count_local_min(int* Data, int n);
#endif