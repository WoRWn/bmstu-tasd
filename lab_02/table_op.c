#include "table_op.h"
#include "defines.h"
#include <stdio.h>
#include <string.h>

#define CUR_YEAR 2025
#define ADULT_AGE 18

static int parse_record(FILE *file, record_t *record);
int parse_str(char *str);
static int check_pages(int pages);
static int check_year(int year);
static int check_art_type(char type);
static int check_age(int age);
static int check_child_book_type(char type);
static int check_country(int country);

int parse_table(record_t *table, size_t *records_cnt, char *filename)
{
    int exit_code = OK_EXIT_CODE;
    FILE *file = fopen(filename, "rt");
    if (!file)
        exit_code = FILE_NOT_FOUND_EXIT_CODE;

    if (exit_code == OK_EXIT_CODE)
    {
        while (*records_cnt < BOOKS_CNT && (exit_code = parse_record(file, table + (*records_cnt))) == OK_EXIT_CODE)
            (*records_cnt)++;
        char c;
        while ((c = fgetc(file)) == '\n')
            ;
        if (feof(file))
            exit_code = OK_EXIT_CODE;
        else
            exit_code = TABLE_OVERFLOW_EXIT_CODE;
    }
    if (file)
        fclose(file);
    return exit_code;
}

int parse_record(FILE *file, record_t *record)
{
    int exit_code = OK_EXIT_CODE;
    if (fscanf(file, "%s", record->author) != 1)
        exit_code = INVALID_DATA_EXIT_CODE;
    else if (fscanf(file, "%s", record->name) != 1)
        exit_code = INVALID_DATA_EXIT_CODE;
    else if (fscanf(file, "%s", record->publisher) != 1)
        exit_code = INVALID_DATA_EXIT_CODE;
    else if (fscanf(file, "%d", &record->pages) != 1 || check_pages(record->pages) != 1)
        exit_code = INVALID_DATA_EXIT_CODE;
    else if (fscanf(file, "%d", &record->type) != 1)
        exit_code = INVALID_DATA_EXIT_CODE;
    else
    {
        if (record->type == TECH_BOOK)
        {
            if (fscanf(file, "%s", record->book_attrs.tech_attrs.industry) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
            else if (fscanf(file, "%d", &record->book_attrs.tech_attrs.country) != 1 || check_country(record->book_attrs.tech_attrs.country) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
            else if (fscanf(file, "%d", &record->book_attrs.tech_attrs.year) != 1 || check_year(record->book_attrs.tech_attrs.year) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
        }
        else if (record->type == ART_BOOK)
        {
            if (fscanf(file, "%d", &record->book_attrs.art_attrs.art_type) != 1 || check_art_type(record->book_attrs.art_attrs.art_type) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
        }
        else if (record->type == CHILD_BOOK)
        {
            if (fscanf(file, "%d", &record->book_attrs.child_attrs.age_restriction) != 1 || check_age(record->book_attrs.child_attrs.age_restriction) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
            else if (fscanf(file, "%d", &record->book_attrs.child_attrs.type) != 1 || check_child_book_type(record->book_attrs.child_attrs.type) != 1)
                exit_code = INVALID_DATA_EXIT_CODE;
        }
        else
            exit_code = INVALID_DATA_EXIT_CODE;
    }
    return exit_code;
}

int update_table(record_t *table, size_t records_cnt, char *filename)
{
    int exit_code = OK_EXIT_CODE;
    FILE *file = fopen(filename, "wt");
    if (!file)
        exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else
    {
        for (size_t i = 0; i < records_cnt; i++)
        {
            char output[LINE_LEN + 1];
            sprintf(output, "%s %s %s %d %d ", table[i].author, table[i].name, table[i].publisher, table[i].pages, table[i].type);
            char var_part[LINE_LEN + 1];
            if (table[i].type == 0)
                sprintf(var_part, "%s %d %d\n", table[i].book_attrs.tech_attrs.industry, table[i].book_attrs.tech_attrs.country, table[i].book_attrs.tech_attrs.year);
            else if (table[i].type == 1)
                sprintf(var_part, "%d\n", table[i].book_attrs.art_attrs.art_type);
            else if (table[i].type == 2)
                sprintf(var_part, "%d %d\n", table[i].book_attrs.child_attrs.age_restriction, table[i].book_attrs.child_attrs.type);
            strcat(output, var_part);
            fprintf(file, output, "%s");
        }
    }
    if (file)
        fclose(file);
    return exit_code;
}

int add_record(record_t *table, size_t *records_cnt)
{
    int exit_code = OK_EXIT_CODE;
    if (*records_cnt == BOOKS_CNT)
        exit_code = ADD_RECORD_OVERFLOW_EXIT_CODE;
    else
    {
        record_t record;
        puts("Строки вводятся с ограничением длины 20 символов и в 1 слово!");

        puts("Введите фамилию автора:");
        exit_code = parse_str(record.author);

        if (exit_code == OK_EXIT_CODE)
        {
            puts("Введите название книги:");
            exit_code = parse_str(record.name);
        }

        if (exit_code == OK_EXIT_CODE)
        {
            puts("Введите название издательства:");
            exit_code = parse_str(record.publisher);
        }

        if (exit_code == OK_EXIT_CODE)
        {
            puts("Введите количество страниц (не более 8 цифр):");
            if (scanf("%d", &record.pages) != 1 || check_pages(record.pages) != 1)
                exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
        }

        if (exit_code == OK_EXIT_CODE)
        {
            puts("Введите тип литераутры:");
            puts("0 - техническая литература");
            puts("1 - художественная литература");
            puts("2 - детская литература");
            if (scanf("%d", &record.type) != 1)
                exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
            else
            {
                if (record.type == 0)
                {
                    puts("Введите отрасль:");
                    exit_code = parse_str(record.book_attrs.tech_attrs.industry);

                    if (exit_code == OK_EXIT_CODE)
                    {
                        puts("Введите происхождение:");
                        puts("0 - отечественная");
                        puts("1 - переводная");
                        if (scanf("%d", &record.book_attrs.tech_attrs.country) != 1 || check_country(record.book_attrs.tech_attrs.country) != 1)
                            exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
                    }

                    if (exit_code == OK_EXIT_CODE)
                    {
                        puts("Введите год издания:");
                        if (scanf("%d", &record.book_attrs.tech_attrs.year) != 1 || check_year(record.book_attrs.tech_attrs.year) != 1)
                            exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
                    }
                }
                else if (record.type == 1)
                {
                    puts("Введите тип художествественной литературы:");
                    puts("0 - роман");
                    puts("1 - пьеса");
                    puts("2 - поэзия");
                    if (scanf("%d", &record.book_attrs.art_attrs.art_type) != 1 || check_art_type(record.book_attrs.art_attrs.art_type) != 1)
                        exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
                }
                else if (record.type == 2)
                {
                    puts("Введите минимальный возраст:");
                    if (scanf("%d", &record.book_attrs.child_attrs.age_restriction) != 1 || check_age(record.book_attrs.child_attrs.age_restriction) != 1)
                        exit_code = INVALID_ADDED_RECORD_EXIT_CODE;

                    if (exit_code == OK_EXIT_CODE)
                    {
                        puts("Введите тип детской литературы:");
                        puts("0 - стихи");
                        puts("1 - сказки");
                        if (scanf("%d", &record.book_attrs.child_attrs.type) != 1 || check_child_book_type(record.book_attrs.child_attrs.type) != 1)
                            exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
                    }
                }
            }
        }
        if (exit_code == OK_EXIT_CODE)
            table[(*records_cnt)++] = record;
    }
    return exit_code;
}

void create_key_table(key_record_t *key_table, size_t records_cnt, record_t *table)
{
    for (size_t i = 0; i < records_cnt; i++)
    {
        key_table[i].pos = i + 1;
        strncpy(key_table[i].author, table[i].author, NAME_LEN);
    }
}

int find_novels_by_author(record_t *table, size_t records_cnt, char novels[][NAME_LEN + 1], size_t *novels_cnt)
{
    int exit_code = OK_EXIT_CODE;
    puts("Введите фамилию автора (1 слово, макс. 20 символов):");
    name_t target_author;
    exit_code = parse_str(target_author);
    if (exit_code != OK_EXIT_CODE)
        exit_code = INVALID_AUTHOR_TO_FIND_EXIT_CODE;
    else
    {
        for (size_t i = 0; i < records_cnt; i++)
        {
            if (strcmp(table[i].author, target_author) == 0 && table[i].type == ART_BOOK)
                strcpy(novels[(*novels_cnt)++], table[i].name);
        }
    }
    return exit_code;
}

int delete_record(record_t *table, size_t *records_cnt)
{
    int exit_code = OK_EXIT_CODE;
    if (*records_cnt == 0)
        puts("Пустая таблица");
    else
    {
        puts("Выберите поле, по которому будут удаляться записи:");
        puts("1 - Фамилия автора.");
        puts("2 - Название книги.");
        puts("3 - Издательство.");
        puts("4 - Страницы.");
        int field;
        if (scanf("%d", &field) != 1)
            exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
        else
        {
            if (field == 1)
            {
                puts("Введите фамилию автора:");
                name_t target_author;
                exit_code = parse_str(target_author);
                if (exit_code != OK_EXIT_CODE)
                    exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
                else
                {
                    size_t new_records_cnt = 0;
                    for (size_t i = 0; i < *records_cnt; i++)
                        if (strcmp(table[i].author, target_author) != 0)
                            table[new_records_cnt++] = table[i];
                    if (*records_cnt == new_records_cnt)
                        puts("Нет записей с такой фамилией автора.");
                    else
                    {
                        *records_cnt = new_records_cnt;
                        puts("Все записи с данной фамилией автора были удалены.");
                    }
                }
            }
            else if (field == 2)
            {
                puts("Введите название книги:");
                name_t target_name;
                exit_code = parse_str(target_name);
                if (exit_code != OK_EXIT_CODE)
                    exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
                else
                {
                    size_t new_records_cnt = 0;
                    for (size_t i = 0; i < *records_cnt; i++)
                        if (strcmp(table[i].name, target_name) != 0)
                            table[new_records_cnt++] = table[i];
                    if (*records_cnt == new_records_cnt)
                        puts("Нет записей с таким названием книги.");
                    else
                    {
                        *records_cnt = new_records_cnt;
                        puts("Все записи с данным названием книги были удалены.");
                    }
                }
            }
            else if (field == 3)
            {
                puts("Введите издательство:");
                name_t target_publisher;
                exit_code = parse_str(target_publisher);
                if (exit_code != OK_EXIT_CODE)
                    exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
                else
                {
                    size_t new_records_cnt = 0;
                    for (size_t i = 0; i < *records_cnt; i++)
                        if (strcmp(table[i].publisher, target_publisher) != 0)
                            table[new_records_cnt++] = table[i];
                    if (*records_cnt == new_records_cnt)
                        puts("Нет записей с таким издательством.");
                    else
                    {
                        *records_cnt = new_records_cnt;
                        puts("Все записи с данным издательством были удалены.");
                    }
                }
            }
            else if (field == 4)
            {
                puts("Введите кол-во страниц:");
                int target_pages;
                if (scanf("%d", &target_pages) != 1)
                    exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
                else
                {
                    size_t new_records_cnt = 0;
                    for (size_t i = 0; i < *records_cnt; i++)
                        if (table[i].pages != target_pages)
                            table[new_records_cnt++] = table[i];
                    if (*records_cnt == new_records_cnt)
                        puts("Нет записей с таким количеством страниц.");
                    else
                    {
                        *records_cnt = new_records_cnt;
                        puts("Все записи с данным кол-вом страниц были удалены.");
                    }
                }
            }
            else
                exit_code = INVALID_FIELD_TO_DELETE_EXIT_CODE;
        }
    }
    return exit_code;
}

int parse_str(char *str)
{
    int exit_code = OK_EXIT_CODE;
    if (scanf("%20s", str) != 1)
        exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
    else
    {
        str[strcspn(str, "\n")] = '\0';
        if (strlen(str) == 0)
            exit_code = INVALID_ADDED_RECORD_EXIT_CODE;
    }
    return exit_code;
}

int check_pages(int pages)
{
    return pages > 0;
}

int check_country(int country)
{
    return country >= 0 && country <= 1;
}

int check_year(int year)
{
    return 0 <= year && year <= CUR_YEAR;
}

int check_art_type(char type)
{
    return type == NOVEL || type == PLAY || type == POETRY;
}

int check_age(int age)
{
    return 0 <= age && age < ADULT_AGE;
}

int check_child_book_type(char type)
{
    return type == VERSE || type == FAIRY_TALES;
}