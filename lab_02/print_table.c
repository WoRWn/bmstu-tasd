#include "print_table.h"
#include "defines.h"
#include <stdio.h>

#define PERCENTAGES 100

static void print_table_header(char table_num);
static void print_table_record(record_t record);

void print_table(record_t *table, size_t records_cnt, char table_num)
{
    if (records_cnt == 0)
        puts("Пустая таблица.");
    else
    {
        puts("Таблица:");
        print_table_header(table_num);
        for (size_t i = 0; i < records_cnt; i++)
        {
            printf("| %5zu ", i + 1);
            print_table_record(table[i]);
        }
        printf("+-------+--------------------+--------------------+--------------------+----------+--------------------+--------------------+-------+------------+--------------+--------------------+\n");
    }
}

void print_key_table(key_record_t *key_table, size_t records_cnt, char table_num)
{
    if (records_cnt == 0)
        puts("Пустая таблица ключей.");
    else
    {
        puts("Таблица ключей:");
        print_table_header(table_num);
        for (size_t i = 0; i < records_cnt; i++)
        {
            printf("| %5zu ", i + 1);
            printf("| %15d ", key_table[i].pos);
            printf("| %18s |\n", key_table[i].author);
        }
        puts("+-------+-----------------+--------------------+");
    }
}

void print_table_by_key(record_t *table, key_record_t *key_table, size_t records_cnt, char table_num)
{
    if (records_cnt == 0)
        puts("Пустая таблица ключей.");
    else
    {
        puts("Таблица на основе таблицы ключей:");
        print_table_header(table_num);
        for (size_t i = 0; i < records_cnt; i++)
        {
            size_t ind = key_table[i].pos - 1;
            printf("| %5d ", key_table[i].pos);
            print_table_record(table[ind]);
        }
        printf("+-------+--------------------+--------------------+--------------------+----------+--------------------+--------------------+-------+------------+--------------+--------------------+\n");
    }
}

void print_measure_table(double sort_table_time, double q_sort_table_time, double sort_key_table_time, double q_sort_key_table_time)
{
    puts("");
    puts("Обычная сортировка - сортировка вставками.");
    puts("Ускоренная сортировка - сортировка вставками с бинарным поиском.");
    puts("");
    puts("Таблица абсолютных значений измерений в секундах:");
    print_table_header(MEASURE_TABLE);
    printf("|   Обычная сортировка  ");
    printf("| %14.12lf ", sort_table_time);
    printf("| %14.12lf |\n", sort_key_table_time);
    printf("| Ускоренная сортировка ");
    printf("| %14.12lf ", q_sort_table_time);
    printf("| %14.12lf |\n", q_sort_key_table_time);
    puts("+-----------------------+----------------+----------------+");
    puts("");
    puts("Таблица относительных значений измерений в процентах (100% - самое медленное измерение):");
    print_table_header(MEASURE_TABLE);
    printf("|   Обычная сортировка  ");
    printf("| %13d%% ", PERCENTAGES);
    printf("| %13.6lf%% |\n", sort_key_table_time / sort_table_time * PERCENTAGES);
    printf("| Ускоренная сортировка ");
    printf("| %13.6lf%% ", q_sort_table_time / sort_table_time * PERCENTAGES);
    printf("| %13.6lf%% |\n", q_sort_key_table_time / sort_table_time * PERCENTAGES);
    puts("+-----------------------+----------------+----------------+");
    puts("");
    printf("Размер записи исходной таблицы в байтах: %zu\n", sizeof(record_t));
    printf("Размер записи таблицы ключей в байтах: %zu\n", sizeof(key_record_t));
}

void print_table_header(char table_num)
{
    if (table_num == TABLE)
    {
        printf("+-------+--------------------+--------------------+--------------------+----------+--------------------+--------------------+-------+------------+--------------+--------------------+\n");
        printf("| Номер |   Фамилия автора   |   Название книги   |    Издательство    | Страницы |       Отрасль      |    Происхождение   |  Год  | Тип лит-ры | Мин. возраст | Тип детской лит-ры |\n");
        printf("+-------+--------------------+--------------------+--------------------+----------+--------------------+--------------------+-------+------------+--------------+--------------------+\n");
    }
    else if (table_num == KEY_TABLE)
    {
        puts("+-------+-----------------+--------------------+");
        puts("| Номер | Номер в таблице |   Фамилия автора   |");
        puts("+-------+-----------------+--------------------+");
    }
    else if (table_num == MEASURE_TABLE)
    {
        puts("+-----------------------+----------------+----------------+");
        puts("|  Сортировка \\ таблица |     Таблица    | Таблица ключей |");
        puts("+-----------------------+----------------+----------------+");
    }
}

void print_table_record(record_t record)
{
    printf("| %18s ", record.author);
    printf("| %18s ", record.name);
    printf("| %18s ", record.publisher);
    printf("| %8d ", record.pages);
    if (record.type == TECH_BOOK)
    {
        printf("| %18s ", record.book_attrs.tech_attrs.industry);
        if (record.book_attrs.tech_attrs.country == DOMESTIC)
            printf("|       Domestic     ");
        else
            printf("|      Translated    ");
        printf("| %5d ", record.book_attrs.tech_attrs.year);
        printf("|            ");
        printf("|              ");
        printf("|                    |");
    }
    else if (record.type == ART_BOOK)
    {
        printf("|                    ");
        printf("|                    ");
        printf("|       ");
        if (record.book_attrs.art_attrs.art_type == NOVEL)
            printf("|    Novel   ");
        else if (record.book_attrs.art_attrs.art_type == PLAY)
            printf("|    Play    ");
        else if (record.book_attrs.art_attrs.art_type == POETRY)
            printf("|   Poetry   ");
        printf("|              ");
        printf("|                    |");
    }
    else if (record.type == CHILD_BOOK)
    {
        printf("|                    ");
        printf("|                    ");
        printf("|       ");
        printf("|            ");
        printf("| %12d ", record.book_attrs.child_attrs.age_restriction);
        if (record.book_attrs.child_attrs.type == VERSE)
            printf("|        Verse       |");
        else if (record.book_attrs.child_attrs.type == FAIRY_TALES)
            printf("|     Fairy Tales    |");
    }
    printf("\n");
}
