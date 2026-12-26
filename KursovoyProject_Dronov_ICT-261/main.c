#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "process.h"

int main(void)
{
    system("chcp 65001");

    puts("\nЗдравствуйте, это программа для вычисления значения давления Q(x) компрессорной установки на основе входного значения x");
    int lcl = 25, ucl = 38;
    int n = 0;
    OutputMode mode = MODE_SHORT;
    DataSource src = SRC_STDIN;
    FILE* file = stdin;
    char filename[256] = "";

    /* Массив накопления Q и рабочий буфер для медианы принадлежат main:
       время жизни охватывает и мониторинг, и статистику; глобальных данных нет. */
    int q_data[MAX_SAMPLES];
    int work[MAX_SAMPLES];
    int count = 0;

    int running = 1;

    while (running)
    {
        puts("\nВыберите действие:");
        puts("1 - Выбрать источник данных (файл / stdin)");
        puts("2 - Ввести lcl и ucl (изначальные значения 25 и 38)");
        puts("3 - Ввести n (0 — до конца потока)");
        puts("4 - Выбрать режим вывода (0 — краткий, 1 — подробный)");
        puts("5 - Запустить обработку");
        puts("0 - Выход");

        int choice = 0;
        ReadStatus st = read_int(&choice);
        if (st == READ_EOF)
        {
            puts("Ввод прерван");
            break;
        }

        switch (choice)
        {
        case 1:
            puts("Выберите источник:");
            puts("  0 - stdin (стандартный поток ввода)");
            puts("  1 - файл (ввести имя файла)");

            int s = 0;
            st = read_int(&s);
            if (st == READ_EOF)
            {
                puts("Ввод прерван");
                break;
            }

            if (s == SRC_STDIN)
            {
                if (file != stdin && file != NULL)
                {
                    fclose(file);
                }
                file = stdin;
                src = SRC_STDIN;
                filename[0] = '\0';
                puts("Источник: stdin");
            }
            else if (s == SRC_FILE)
            {
                puts("Введите имя файла:");
                if (scanf("%255s", filename) != 1)
                {
                    puts("Ошибка ввода имени файла");
                    break;
                }

                FILE* f = fopen(filename, "r");
                if (f == NULL)
                {
                    puts("Не удалось открыть файл");
                    break;
                }

                if (file != stdin && file != NULL)
                {
                    fclose(file);
                }
                file = f;
                src = SRC_FILE;
                printf("Источник: файл \"%s\"\n", filename);
            }
            else
            {
                puts("Неверный выбор источника");
            }
            break;
        case 2:
        {
            int new_lcl, new_ucl;
            puts("Введите нижнюю границу lcl:");
            if (read_int(&new_lcl) == READ_EOF) { puts("Ввод прерван"); break; }
            puts("Введите верхнюю границу ucl:");
            if (read_int(&new_ucl) == READ_EOF) { puts("Ввод прерван"); break; }

            if (new_lcl > new_ucl)
                puts("Ошибка: lcl > ucl, границы не изменены");
            else
            {
                lcl = new_lcl;
                ucl = new_ucl;
                puts("Границы сохранены.");
            }
        }
        break;
        case 3:
            if (src == SRC_STDIN)
            {
                if (prompt_n_for_stdin(&n))
                {
                    puts("Количество измерений сохранено.");
                }
                else
                {
                    break;
                }
            }
            else
            {
                puts("Введите количество измерений n (0 — до конца файла):");
                st = read_int(&n);
                if (st == READ_EOF)
                {
                    puts("Ввод прерван");
                    break;
                }
                if (n < 0)
                {
                    puts("Ошибка: n < 0");
                    n = 0;
                }
                else
                {
                    puts("Количество измерений сохранено.");
                }
            }
            break;

        case 4:
            puts("Введите режим вывода (0 — краткий, 1 — подробный):");
            {
                int m = 0;
                st = read_int(&m);
                if (st == READ_EOF)
                {
                    puts("Ввод прерван");
                    break;
                }
                if (m != 0 && m != 1)
                {
                    puts("Ошибка: неверный режим");
                    mode = MODE_SHORT;
                }
                else
                {
                    mode = (OutputMode)m;
                    puts("Режим вывода сохранён.");
                }
            }
            break;

        case 5:
            if (file == NULL)
            {
                puts("Источник данных не открыт");
                break;
            }

            if (src == SRC_STDIN && n <= 0)
            {
                puts("Для stdin необходимо задать n > 0. Введите n:");
                if (!prompt_n_for_stdin(&n))
                {
                    break;
                }
            }

            process_stream(file, lcl, ucl, n, mode, q_data, MAX_SAMPLES, &count);
            print_statistics(q_data, count, work);
            break;

        case 0:
            running = 0;
            break;

        default:
            puts("Неверная команда");
            break;
        }
    }

    if (file != NULL && file != stdin)
    {
        fclose(file);
    }
    return 0;
}