#ifndef PROCESS_H
#define PROCESS_H
#include <stdio.h>

/* Состояние соответствия значения заданному диапазону */
typedef enum {
    STATE_OK,
    STATE_NOT_OK
} State;

/* Коды результата чтения значения из потока */
typedef enum {
    READ_OK,
    READ_EOF,
    READ_INVALID,
    READ_ERROR
} ReadStatus;

/* Режимы вывода результатов */
typedef enum {
    MODE_SHORT = 0,
    MODE_FULL = 1
} OutputMode;

/* Источник входных данных */
typedef enum {
    SRC_STDIN = 0,
    SRC_FILE = 1
} DataSource;

/* Чтение целого числа из стандартного ввода. Возвращает прочитанное значение; признак успеха/ошибки — в *ok. */
int read_int(int* ok);

/* Чтение одного целого значения из потока. x — выходной параметр; возвращает статус чтения. */
ReadStatus read_value(FILE* f, int* x);

/* Проверка попадания значения q в диапазон [lcl; ucl]. */
State check_state(int q, int lcl, int ucl);

/* Вычисление Q(x). */
int calc_q(int x);

/* Вывод состояния с текстовой расшифровкой. */
void print_state(int q, int lcl, int ucl, State state);

/* Вывод итогового сообщения об обработке. */
void print_summary(int processed, int requested);

/* Потоковая обработка входных данных: x -> Q(x) -> проверка диапазона -> вывод -> следующая запись. */
void process_stream(FILE* f, int lcl, int ucl, int n, OutputMode mode);

#endif