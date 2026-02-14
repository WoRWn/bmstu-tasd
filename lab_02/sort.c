#include "sort.h"
#include "defines.h"
#include <stdio.h>
#include <string.h>

void sort_table(record_t *table, size_t records_cnt)
{
    for (size_t i = 1; i < records_cnt; i++)
    {
        int j = i - 1;
        record_t key = table[i];
        while (j >= 0 && strcmp(key.author, table[j].author) < 0)
        {
            table[j + 1] = table[j];
            j -= 1;
        }
        table[j + 1] = key;
    }
}

void quicker_sort_table(record_t *table, size_t records_cnt)
{
    for (size_t i = 1; i < records_cnt; i++)
    {
        record_t key = table[i];
        int l = 0;
        int r = i - 1;
        int pos = i;
        while (l <= r)
        {
            int mid = l + (r - l) / 2;
            int cmp = strcmp(key.author, table[mid].author);
            if (cmp < 0)
            {
                r = mid - 1;
                pos = mid;
            }
            else
            {
                l = mid + 1;
                pos = mid + 1;
            }
        }
        for (int j = i - 1; j >= pos; j--)
            table[j + 1] = table[j];
        table[pos] = key;
    }
}

void sort_key_table(key_record_t *table, size_t records_cnt)
{
    for (size_t i = 1; i < records_cnt; i++)
    {
        int j = i - 1;
        key_record_t key = table[i];
        while (j >= 0 && strcmp(key.author, table[j].author) < 0)
        {
            table[j + 1] = table[j];
            j -= 1;
        }
        table[j + 1] = key;
    }
}

void quicker_sort_key_table(key_record_t *table, size_t records_cnt)
{
    for (size_t i = 1; i < records_cnt; i++)
    {
        key_record_t key = table[i];
        int l = 0;
        int r = i - 1;
        int pos = i;
        while (l <= r)
        {
            int mid = l + (r - l) / 2;
            int cmp = strcmp(key.author, table[mid].author);
            if (cmp < 0)
            {
                r = mid - 1;
                pos = mid;
            }
            else
            {
                l = mid + 1;
                pos = mid + 1;
            }
        }
        for (int j = i - 1; j >= pos; j--)
            table[j + 1] = table[j];
        table[pos] = key;
    }
}