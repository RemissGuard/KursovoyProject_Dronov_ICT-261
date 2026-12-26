#ifndef PROCESS_H
#define PROCESS_H
#include <stdio.h>

/* Ёмкость массива накопления Q */
#define MAX_SAMPLES 1024

/* Состояние соответствия значения заданному диапазону.
   STATE_LOW  — Q ниже нижней границы lcl
   STATE_HIGH — Q выше верхней границы ucl */
typedef enum {
    STATE_OK,
    STATE_LOW,
    STATE_HIGH
} State;

/* Коды результата чтения значения из потока:
   READ_OK      — значение успешно прочитано
   READ_EOF     — достигнут конец потока
   READ_INVALID — строка не является целым числом (пропущена)
   READ_ERROR   — ошибка ввода-вывода (ferror) */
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

/* Чтение целого числа из стандартного ввода.
   Возвращает ReadStatus; при READ_OK значение записывается в *value.
   При READ_EOF/READ_ERROR *value не изменяется. */
ReadStatus read_int(int* value);

/* Чтение одного целого значения из потока.
   x — выходной параметр; возвращает статус чтения (см. ReadStatus). */
ReadStatus read_value(FILE* f, int* x);

/* Проверка попадания значения q в диапазон [lcl; ucl].
   Возвращает STATE_OK, STATE_LOW или STATE_HIGH. */
State check_state(int q, int lcl, int ucl);

/* Вычисление Q(x) по кусочной формуле. */
int calc_q(int x);

/* Вывод результата одного измерения: x, Q и расшифровка состояния.
   state передаётся уже вычисленным (check_state) — функция не дублирует проверку. */
void print_state(int x, int q, int lcl, int ucl, State state);

/* Потоковая обработка входных данных: x -> Q(x) -> проверка диапазона -> вывод -> запись Q в массив.
   n == 0 означает чтение до конца потока (для файла).
   data     — массив накопления Q (память принадлежит вызывающей функции);
   capacity — ёмкость массива; при заполнении чтение останавливается с сообщением;
   count    — выходной параметр: фактическое число записанных элементов (0 <= *count <= capacity).
   Массив заполняется подряд с индекса 0, элементы с индексом >= *count не определены. */
void process_stream(FILE* f, int lcl, int ucl, int n, OutputMode mode,
    int* data, int capacity, int* count);

/* Запрос n для stdin (n > 0). Возвращает 1 при успехе, 0 при прерывании ввода. */
int prompt_n_for_stdin(int* n);

/* Вывод статистики по накопленному массиву Q (вычисления — в stats.c, здесь только печать). */
void print_statistics(const int* data, int count, int* work);
#endif