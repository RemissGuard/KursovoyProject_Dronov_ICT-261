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

        int ok = 0;
        int choice = read_int(&ok);
        if (!ok)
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

            int s = read_int(&ok);
            if (!ok)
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
            puts("Введите нижнюю границу lcl:");
            lcl = read_int(&ok);
            if (!ok) { puts("Ввод прерван"); break; }

            puts("Введите верхнюю границу ucl:");
            ucl = read_int(&ok);
            if (!ok) { puts("Ввод прерван"); break; }

            if (lcl > ucl)
            {
                puts("Ошибка: lcl > ucl");
            }
            else
            {
                puts("Границы сохранены.");
            }
            break;

        case 3:
            if (src == SRC_STDIN)
            {
                do
                {
                    puts("Введите количество измерений n (n > 0):");
                    n = read_int(&ok);
                    if (!ok)
                    {
                        puts("Ввод прерван");
                        n = 0;
                        break;
                    }
                    if (n <= 0)
                    {
                        puts("Ошибка: для stdin n должно быть положительным (n > 0).");
                    }
                } while (n <= 0);
                if (n > 0) puts("Количество измерений сохранено.");
            }
            else
            {
                puts("Введите количество измерений n (0 — до конца файла):");
                n = read_int(&ok);
                if (!ok)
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
                int m = read_int(&ok);
                if (!ok)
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
                do
                {
                    n = read_int(&ok);
                    if (!ok)
                    {
                        puts("Ввод прерван");
                        n = 0;
                        break;
                    }
                    if (n <= 0)
                    {
                        puts("Ошибка: для stdin n должно быть положительным (n > 0).");
                    }
                } while (n <= 0);
                if (n <= 0) break;
            }

            process_stream(file, lcl, ucl, n, mode);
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