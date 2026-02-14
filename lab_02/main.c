/*
Лабораторная работа №2 Вариант №1
Гаев Дмитрий ИУ7-34Б
Создать таблицу, содержащую не менее 40-ка записей (тип – запись с вариантами
(объединениями)). Упорядочить данные в ней по возрастанию ключей, двумя алгоритмами
сортировки, где ключ – любое невариантное поле (по выбору программиста), используя: а)
саму таблицу, б) массив ключей.
Возможность добавления и удаления записей в ручном режиме, просмотр таблицы, просмотр
таблицы в порядке расположения таблицы ключей обязательна.
Осуществить поиск информации по варианту.

Вариант №1:
Ввести список литературы, содержащий фамилию автора, название книги, издательство, количество страниц, вид литературы :
1. Техническая:
    a. Отрасль
    b. Отечественная/переводная
    c. Год издания
2. Художественная:
    a. Тип литературы (роман, пьеса, поэзия)
3. Детская
    a. Минимальный возраст
    b. Тип детской литературы (стихи, сказки)
Вывести список всех романов указанного автора
*/

#include "defines.h"
#include "measure.h"
#include "print_table.h"
#include "sort.h"
#include "table_op.h"
#include <stdio.h>

static void print_menu(void);
static int check_task(int task);
static void print_novels(char novels[][NAME_LEN + 1], size_t novels_cnt);
static void print_errors(int exit_code);

int main(int argc, char **argv)
{
    int exit_code = OK_EXIT_CODE;

    char *filename;
    if (argc != 2)
        exit_code = INVALID_ARGS_EXIT_CODE;
    else
        filename = argv[1];

    record_t table[BOOKS_CNT];
    key_record_t key_table[BOOKS_CNT];
    size_t records_cnt = 0;
    size_t saved_records_cnt = 0;
    if (exit_code == OK_EXIT_CODE)
    {
        exit_code = parse_table(table, &records_cnt, filename);
        create_key_table(key_table, records_cnt, table);
        saved_records_cnt = records_cnt;
    }

    if (exit_code == OK_EXIT_CODE)
    {
        int is_running = 1;
        do
        {
            int task;
            print_menu();
            if (scanf("%d", &task) != 1 || check_task(task) != 1)
                exit_code = INVALID_MENU_TASK_EXIT_CODE;
            else
            {
                if (task == 0)
                    is_running = 0;
                else if (task == 1)
                {
                    exit_code = add_record(table, &records_cnt);
                    if (exit_code == OK_EXIT_CODE)
                        create_key_table(key_table, records_cnt, table);
                }
                else if (task == 2)
                {
                    exit_code = delete_record(table, &records_cnt);
                    if (exit_code == OK_EXIT_CODE)
                        create_key_table(key_table, records_cnt, table);
                }
                else if (task == 3)
                    print_table(table, records_cnt, TABLE);
                else if (task == 4)
                    print_key_table(key_table, records_cnt, KEY_TABLE);
                else if (task == 5)
                    print_table_by_key(table, key_table, records_cnt, TABLE);
                else if (task == 6)
                {
                    char novels[BOOKS_CNT][NAME_LEN + 1];
                    size_t novels_cnt = 0;
                    find_novels_by_author(table, records_cnt, novels, &novels_cnt);
                    if (novels_cnt == 0)
                        puts("Нет романов у этого автора.");
                    else
                        print_novels(novels, novels_cnt);
                }
                else if (task == 7)
                {
                    puts("Таблица отсортирована обычной сортировкой.");
                    sort_table(table, records_cnt);
                }
                else if (task == 8)
                {
                    puts("Таблица отсортирована ускоренной сортировкой.");
                    quicker_sort_table(table, records_cnt);
                }
                else if (task == 9)
                {
                    puts("Таблица ключей отсортирована обычной сортировкой.");
                    sort_key_table(key_table, records_cnt);
                }
                else if (task == 10)
                {
                    puts("Таблица ключей отсортирована ускоренной сортировкой.");
                    quicker_sort_key_table(key_table, records_cnt);
                }
                else if (task == 11)
                {
                    double sort_table_time;
                    measure_sort_table(sort_table, table, records_cnt, &sort_table_time);

                    double q_sort_table_time;
                    measure_sort_table(quicker_sort_table, table, records_cnt, &q_sort_table_time);

                    double sort_key_table_time;
                    measure_key_table(sort_key_table, key_table, records_cnt, &sort_key_table_time);

                    double q_sort_key_table_time;
                    measure_key_table(quicker_sort_key_table, key_table, records_cnt, &q_sort_key_table_time);

                    print_measure_table(sort_table_time, q_sort_table_time, sort_key_table_time, q_sort_key_table_time);
                }
            }
        } while (exit_code == OK_EXIT_CODE && is_running);
    }

    if (exit_code == OK_EXIT_CODE && saved_records_cnt != records_cnt)
        exit_code = update_table(table, records_cnt, filename);
    else
        print_errors(exit_code);
    return exit_code;
}

void print_menu(void)
{
    puts("");
    puts("");
    puts("|========================================================|");
    puts("Меню:");
    puts("0 - Закончить работу.");
    puts("1 - Добавить запись в таблицу.");
    puts("2 - Удалить запись из таблицы по значению указанного поля.");
    puts("3 - Вывести таблицу.");
    puts("4 - Вывести тыблицу ключей.");
    puts("5 - Вывести таблицу на основе таблицы ключей.");
    puts("6 - Вывести список всех романов указанного автора.");
    puts("7 - Отсортировать таблицу обычной сортировкой.");
    puts("8 - Отсортировать таблицу ускоренной сортировкой.");
    puts("9 - Отсортировать таблицу ключей обычной сортировкой.");
    puts("10 - Отсортировать таблицу ключей ускоренной сортировкой.");
    puts("11 - Произвести замеры времени для разных сортировок таблицы и таблицы ключей.");
    puts("|========================================================|");
    puts("Выберите действие:");
}

int check_task(int task)
{
    return task >= 0 && task <= 11;
}

void print_novels(char novels[][NAME_LEN + 1], size_t novels_cnt)
{
    puts("Список романов данного автора:");
    for (size_t i = 0; i < novels_cnt; i++)
        printf("%s ", novels[i]);
    puts("");
}

void print_errors(int exit_code)
{
    if (exit_code == INVALID_ARGS_EXIT_CODE)
        puts("Некорректные аргументы командной строки.");
    else if (exit_code == FILE_NOT_FOUND_EXIT_CODE)
        puts("Пустой файл.");
    else if (exit_code == INVALID_DATA_EXIT_CODE)
        puts("Некорректные данные в файле");
    else if (exit_code == TABLE_OVERFLOW_EXIT_CODE)
        puts("Переполнение таблицы.");
    else if (exit_code == INVALID_MENU_TASK_EXIT_CODE)
        puts("Некорректный выбор действия в меню.");
    else if (exit_code == ADD_RECORD_OVERFLOW_EXIT_CODE)
        puts("Переполнение таблицы при добавлении в нее новой записи.");
    else if (exit_code == INVALID_ADDED_RECORD_EXIT_CODE)
        puts("Некорректная добавляемая запись.");
    else if (exit_code == INVALID_AUTHOR_TO_FIND_EXIT_CODE)
        puts("Некорректный автор для поиска в таблице.");
    else if (exit_code == INVALID_FIELD_TO_DELETE_EXIT_CODE)
        puts("Некорретное поле для удаления из таблицы.");
}
