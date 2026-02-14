#include "menu.h"
#include <stdio.h>
#include "bst_op.h"
#include "avlt_op.h"
#include "fileop.h"
#include "tree_io.h"
#include "hash_open.h"
#include "hash_funcs.h"
#include "hash_chain.h"
#include "measures.h"

typedef struct settings_t
{
    int cmp_cnt_lim;
    int func_type;
} settings_t;

settings_t settings = { 4, DIV };

static void print_menu(void);
static void print_bst_menu(void);
static void print_avlt_menu(void);
static void print_hash_open_menu(void);
static void print_hash_chain_menu(void);
static exit_t parse_bst_command(bst_t *tree);
static exit_t parse_avlt_command(avlt_t *tree);
static exit_t parse_hash_open_command(hash_open_t *hash_open, hash_stats_t *stats);
static exit_t parse_hash_chain_command(hash_chain_t *table, hash_stats_t *stats);

exit_t parse_command(void)
{
    exit_t exit_code = OK;
    int command;

    bst_t bst;
    init_bst(&bst);

    avlt_t avlt;
    init_avlt(&avlt);

    hash_open_t hash_open;
    hash_stats_t hash_open_stats;
    hash_open_stats.collisions = NULL;
    hash_open_stats.func = hash_func_del;
    init_hash_open(&hash_open, &hash_open_stats);

    hash_chain_t hash_chain;
    hash_stats_t hash_chain_stats;
    hash_chain_stats.collisions = NULL;
    hash_chain_stats.func = hash_func_del;
    init_hash_chain(&hash_chain, &hash_chain_stats);

    int is_running = 1;
    do
    {
        print_menu();
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
        {
            puts("Ошибка ввода команды меню.");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        if (command == 0)
            is_running = 0;
        else if (command == 1)
            exit_code = parse_bst_command(&bst);
        else if (command == 2)
            exit_code = parse_avlt_command(&avlt);
        else if (command == 3)
            exit_code = parse_hash_open_command(&hash_open, &hash_open_stats);
        else if (command == 4)
            exit_code = parse_hash_chain_command(&hash_chain, &hash_chain_stats);
        else if (command == 5)
            measures();
        else
            puts("Ошибка ввода команды меню.");       
    } while (is_running && exit_code != ALLOC_ERR);
    return exit_code;
}

static void print_menu(void)
{
    puts("");
    puts("Меню программы:");
    puts("=====================================================================");
    puts("0 - Выйти из программы.");
    puts("1 - Операции с бинарным деревом поиска."); 
    puts("2 - Операции с АВЛ-деревом."); 
    puts("3 - Операции с хеш-таблицей (открытая адресация).");
    puts("4 - Операции с хеш-таблицей (метод цепочек).");
    puts("5 - Замеры."); 
    puts("=====================================================================");
    puts("");
}

static void print_bst_menu(void)
{
    puts("");
    puts("Меню работы с бинарным деревом поиска:");
    puts("=====================================================================");
    puts("0 - Выйти из меню.");
    puts("1 - Построить дерево чисел из файла."); 
    puts("2 - Вывести дерево на экран."); 
    puts("3 - Визуализировать дерево рисунком.");
    puts("4 - Включение узла в дерево.");
    puts("5 - Исключение узла из дерева."); 
    puts("6 - Поиск узла в дереве."); 
    puts("=====================================================================");
    puts("");
}

static void print_avlt_menu(void)
{
    puts("");
    puts("Меню работы с АВЛ деревом:");
    puts("=====================================================================");
    puts("0 - Выйти из меню.");
    puts("1 - Построить дерево чисел из файла."); 
    puts("2 - Вывести дерево на экран."); 
    puts("3 - Визуализировать дерево рисунком.");
    puts("4 - Включение узла в дерево.");
    puts("5 - Исключение узла из дерева."); 
    puts("6 - Поиск узла в дереве."); 
    puts("=====================================================================");
    puts("");
}

static void print_hash_open_menu(void)
{
    puts("");
    puts("Меню работы с хеш-таблицей (открытая адресация):");
    puts("=====================================================================");
    puts("0 - Выйти из меню.");
    puts("1 - Построить хеш-таблицу из файла."); 
    puts("2 - Вывести хеш-таблицу на экран."); 
    puts("3 - Вставить число в хеш-таблицу.");
    puts("4 - Удаление числа из хеш-таблицы."); 
    puts("5 - Поиск числа в хеш-таблице."); 
    puts("6 - Настройки.");
    puts("=====================================================================");
    puts("");
}

static void print_hash_chain_menu(void)
{
    puts("");
    puts("Меню работы с хеш-таблицей (метод цепочек):");
    puts("=====================================================================");
    puts("0 - Выйти из меню.");
    puts("1 - Построить хеш-таблицу из файла."); 
    puts("2 - Вывести хеш-таблицу на экран."); 
    puts("3 - Вставить число в хеш-таблицу.");
    puts("4 - Удаление числа из хеш-таблицы."); 
    puts("5 - Поиск числа в хеш-таблице."); 
    puts("6 - Настройки.");
    puts("=====================================================================");
    puts("");
}

static exit_t parse_hash_chain_command(hash_chain_t *table, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    int command;
    int is_running = 1;
    do
    {
        print_hash_chain_menu();
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
        {
            puts("Ошибка ввода команды меню.");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        int value;
        int scan_result;
        char filename[BUF_SIZE + 1];
        if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            puts("Введите название файла:");
            exit_code = input_filename(filename);
            if (exit_code == OK)
            {
                if (!stats->func)
                    printf("ERRRR!\n");
                exit_code = parse_hash_chain_from_file(table, filename, stats->func, stats);
                if (exit_code == FILE_NOT_FOUND)
                    puts("Файл с таким именем не был найден.");
                else
                    puts("Хеш-таблица была успешно заполнена значениями из файла.");
            }
            else
                puts("Некорректное имя файла.");
        }
        else if (command == 2)
            print_hash_chain(*table, stats);
        else if (command == 3)
        {
            do
            {
                puts("Введите целое число для включения в хеш-таблицу:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            exit_code = insert_hash_chain(table, value, stats->func, stats, 1);
            if (exit_code == OK)
            {
                puts("Значение было успешно добавлено.");
                // printf("Количество коллизий: %d\n", stats->collisions);
            }
            else if (exit_code == DUPLICATE_ERR)
            {
                puts("Такое значение уже присутствует в таблице.");
                exit_code = OK;
            }
        }
        else if (command == 4)
        {
            do
            {
                puts("Введите целое число для удаления из хеш-таблицы:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            exit_code = delete_from_hash_chain(table, value, stats->func, stats);
            if (exit_code == OK)
                puts("Значение было успешно удалено.");
            else if (exit_code == VALUE_NOT_FOUND)
            {
                puts("Значение не было найдено в хеш-таблице.");
                exit_code = OK;
            }
            else if (exit_code == EMPTY_TABLE_ERR)
            {
                puts("Ошибка удаления: пустая хеш-таблица.");
                exit_code = OK;
            }
        }
        else if (command == 5)
        {
            do
            {
                puts("Введите целое число для поиска в хеш-таблице:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            size_t found_pos;
            exit_code = search_hash_chain(table, value, stats->func, &found_pos, stats);
            if (exit_code == EMPTY_TABLE_ERR)
            {
                puts("Ошибка: поиск в пустой хеш-таблице.");
                exit_code = OK;
            }
            else if (exit_code == VALUE_NOT_FOUND)
            {
                puts("Значение не было найдено в хеш-таблице.");
                exit_code = OK;
            }
            else
            {
                printf("Число %d было успешно найдено по индексу %zu.\n", value, found_pos);
                printf("Количество сравнений: %d\n", stats->cmp_cnt);
                if (stats->cmp_cnt > settings.cmp_cnt_lim)
                {
                    printf("Количество сравнений превышает лимит - %d\n", settings.cmp_cnt_lim);
                    printf("Поменяйте хеш-функцию!\n");
                    printf("Текущий тип хеш-функции: ");
                    if (stats->func == hash_func_del)
                        printf("метод деления.\n");
                    else if (stats->func == hash_func_mul)
                        printf("метод умножения.\n");
                }  
            }  
        }
        else if (command == 6)
        {
            puts("Текущие настройки:");
            puts("0 - Выход из меню.");
            printf("1 - Лимит количества сравнений при поиске: %d\n", settings.cmp_cnt_lim);
            printf("2 - Тип хеш-функции: ");
            if (stats->func == hash_func_del)
                printf("метод деления.\n");
            else if (stats->func == hash_func_mul)
                printf("метод умножения.\n");
            int cmd;
            int run = 1;
            do
            {
                puts("Введите команду:");
                if (scanf("%d", &cmd) != 1)
                {
                    puts("Ошибка ввода команды меню.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    continue;
                }
                else if (cmd == 0)
                    run = 0;
                else if (cmd == 1)
                {
                    do
                    {
                        puts("Введите лимит кол-ва сравнений при поиске:");
                        scan_result = scanf("%d", &value) && (value > 0);
                        if (scan_result != 1)
                        {
                            puts("Некорректный ввод.");
                            int c;
                            while ((c = getchar()) != '\n' && c != EOF);
                        }
                    } while (scan_result != 1);      
                    settings.cmp_cnt_lim = value;
                    stats->lim_collisions = value - 1;             
                }
                else if (cmd == 2)
                {
                    do
                    {
                        puts("Введите тип функции: 1 - метод деления, 2 - метод умножения");
                        scan_result = scanf("%d", &value) && (value == 1 || value == 2);
                        if (scan_result != 1)
                        {
                            puts("Некорректный ввод.");
                            int c;
                            while ((c = getchar()) != '\n' && c != EOF);
                        }
                    } while (scan_result != 1);   
                    stats->func = (value == DIV) ? hash_func_del : hash_func_mul;  
                }
                else
                    puts("Ошибка ввода команды меню.");
            } while (run);
        }
        else
            puts("Ошибка ввода команды меню.");       
    } while (is_running && exit_code != ALLOC_ERR);    
    return exit_code;
}

static exit_t parse_hash_open_command(hash_open_t *table, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    int command;
    int is_running = 1;
    do
    {
        print_hash_open_menu();
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
        {
            puts("Ошибка ввода команды меню.");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        int value;
        int scan_result;
        char filename[BUF_SIZE + 1];
        if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            puts("Введите название файла:");
            exit_code = input_filename(filename);
            if (exit_code == OK)
            {
                exit_code = parse_hash_open_from_file(table, filename, stats->func, stats);
                for (size_t i = 0; i < table->capacity; i++)
                    if (table->slots[i].status != OCCUPIED)
                        stats->collisions[i] = 0;
                if (exit_code == FILE_NOT_FOUND)
                    puts("Файл с таким именем не был найден.");
                else
                    puts("Хеш-таблица была успешно заполнена значениями из файла.");
            }
            else
                puts("Некорректное имя файла.");
        }
        else if (command == 2)
            print_hash_open(*table, stats);
        else if (command == 3)
        {
            do
            {
                puts("Введите целое число для включения в хеш-таблицу:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            exit_code = insert_hash_open(table, value, stats->func, stats, 1);
            if (exit_code == OK)
            {
                puts("Значение было успешно добавлено.");
                // printf("Количество коллизий: %d\n", stats->collisions);
            }
            else if (exit_code == DUPLICATE_ERR)
            {
                puts("Такое значение уже присутствует в таблице.");
                exit_code = OK;
            }
        }
        else if (command == 4)
        {
            do
            {
                puts("Введите целое число для удаления из хеш-таблицы:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            exit_code = delete_from_hash_open(table, value, stats->func, stats);
            if (exit_code == OK)
                puts("Значение было успешно удалено.");
            else if (exit_code == VALUE_NOT_FOUND)
            {
                puts("Значение не было найдено в хеш-таблице.");
                exit_code = OK;
            }
            else if (exit_code == EMPTY_TABLE_ERR)
            {
                puts("Ошибка удаления: пустая хеш-таблица.");
                exit_code = OK;
            }
        }
        else if (command == 5)
        {
            do
            {
                puts("Введите целое число для поиска в хеш-таблице:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            size_t found_pos;
            exit_code = search_hash_open(table, value, stats->func, &found_pos, stats);
            if (exit_code == EMPTY_TABLE_ERR)
            {
                puts("Ошибка: поиск в пустой хеш-таблице.");
                exit_code = OK;
            }
            else if (exit_code == VALUE_NOT_FOUND)
            {
                puts("Значение не было найдено в хеш-таблице.");
                exit_code = OK;
            }
            else
            {
                printf("Число %d было успешно найдено по индексу %zu.\n", value, found_pos);
                printf("Количество сравнений: %d\n", stats->cmp_cnt);
                if (stats->cmp_cnt > settings.cmp_cnt_lim)
                {
                    printf("Количество сравнений превышает лимит - %d\n", settings.cmp_cnt_lim);
                    printf("Поменяйте хеш-функцию!\n");
                    printf("Текущий тип хеш-функции: ");
                    if (stats->func == hash_func_del)
                        printf("метод деления.\n");
                    else if (stats->func == hash_func_mul)
                        printf("метод умножения.\n");
                }  
            }  
        }
        else if (command == 6)
        {
            puts("Текущие настройки:");
            puts("0 - Выход из меню.");
            printf("1 - Лимит количества сравнений при поиске: %d\n", settings.cmp_cnt_lim);
            printf("2 - Тип хеш-функции: ");
            if (stats->func == hash_func_del)
                printf("метод деления.\n");
            else if (stats->func == hash_func_mul)
                printf("метод умножения.\n");
            int cmd;
            int run = 1;
            do
            {
                puts("Введите команду:");
                if (scanf("%d", &cmd) != 1)
                {
                    puts("Ошибка ввода команды меню.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    continue;
                }
                else if (cmd == 0)
                    run = 0;
                else if (cmd == 1)
                {
                    do
                    {
                        puts("Введите лимит кол-ва сравнений при поиске:");
                        scan_result = scanf("%d", &value) && (value > 0);
                        if (scan_result != 1)
                        {
                            puts("Некорректный ввод.");
                            int c;
                            while ((c = getchar()) != '\n' && c != EOF);
                        }
                    } while (scan_result != 1);      
                    settings.cmp_cnt_lim = value;
                    stats->lim_collisions = value - 1;             
                }
                else if (cmd == 2)
                {
                    do
                    {
                        puts("Введите тип функции: 1 - метод деления, 2 - метод умножения");
                        scan_result = scanf("%d", &value) && (value == 1 || value == 2);
                        if (scan_result != 1)
                        {
                            puts("Некорректный ввод.");
                            int c;
                            while ((c = getchar()) != '\n' && c != EOF);
                        }
                    } while (scan_result != 1);   
                    stats->func = (value == DIV) ? hash_func_del : hash_func_mul;  
                }
                else
                    puts("Ошибка ввода команды меню.");
            } while (run);
        }
        else
            puts("Ошибка ввода команды меню.");       
    } while (is_running && exit_code != ALLOC_ERR);    
    return exit_code;
}

static exit_t parse_bst_command(bst_t *tree)
{
    exit_t exit_code = OK;
    int cmp_cnt;
    int command;
    bst_node_t *target_node = NULL;
    int is_running = 1;
    do
    {
        print_bst_menu();
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
        {
            puts("Ошибка ввода команды меню.");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        int value;
        int scan_result;
        char filename[BUF_SIZE + 1];
        if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            puts("Введите название файла:");
            exit_code = input_filename(filename);
            if (exit_code == OK)
            {
                exit_code = parse_tree_from_file((void *)tree, BST, filename);
                if (exit_code == FILE_NOT_FOUND)
                    puts("Файл с таким именем не был найден.");
                else
                    puts("Дерево было успешно считано с файла.");
            }
            else
                puts("Некорректное имя файла.");
        }
        else if (command == 2)
            print_tree(tree, BST);
        else if (command == 3)
            visualize_tree(tree, BST, "tree");
        else if (command == 4)
        {
            do
            {
                puts("Введите целое число для включения в дерево:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = insert_bst(tree, value);
            if (exit_code == OK)
                puts("Значение было успешно добавлено.");
        }
        else if (command == 5)
        {
            do
            {
                puts("Введите целое число для исключения из дерева:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = remove_from_bst(tree, value);
            if (exit_code == OK)
                puts("Значение было успешно удалено.");
            else if (exit_code == NODE_NOT_FOUND)
            {
                puts("Значение не было найдено в дереве.");
                exit_code = OK;
            }
            else if (exit_code == EMPTY_TREE_ERR)
            {
                puts("Ошибка удаления: пустое дерево.");
                exit_code = OK;
            }
        }
        else if (command == 6)
        {
            do
            {
                puts("Введите целое число для поиска в дереве:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = search_bst_node(*tree, value, &target_node, &cmp_cnt);
            if (exit_code == EMPTY_TREE_ERR)
            {
                puts("Ошибка: поиск в пустом дереве.");
                exit_code = OK;
            }
            else if (exit_code == NODE_NOT_FOUND)
            {
                puts("Значение не было найдено в дереве.");
                exit_code = OK;
            }
            else
            {
                printf("Значение %d было успешно найдено.\n", value);
                if (target_node->parent)
                {
                    printf("Предок: %d\n", target_node->parent->value);
                }   
                else
                    printf("Является корнем дерева.\n");
                printf("Количество сравнений: %d\n", cmp_cnt);
            }
        }
        else if (command == 7)
            print_tree_debug(tree, BST);
        else
            puts("Ошибка ввода команды меню.");       
    } while (is_running && exit_code != ALLOC_ERR);
    return exit_code;
}

static exit_t parse_avlt_command(avlt_t *tree)
{
    exit_t exit_code = OK;
    int command;
    int cmp_cnt;
    avlt_node_t *target_node = NULL;
    int is_running = 1;
    do
    {
        print_avlt_menu();
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
        {
            puts("Ошибка ввода команды меню.");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        int value;
        int scan_result;
        char filename[BUF_SIZE + 1];
        if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            puts("Введите название файла:");
            exit_code = input_filename(filename);
            if (exit_code == OK)
            {
                exit_code = parse_tree_from_file((void *)tree, AVLT, filename);
                if (exit_code == FILE_NOT_FOUND)
                    puts("Файл с таким именем не был найден.");
                else
                    puts("Дерево было успешно считано с файла.");
            }
            else
                puts("Некорректное имя файла.");
        }
        else if (command == 2)
            print_tree(tree, AVLT);
        else if (command == 3)
            visualize_tree(tree, AVLT, "tree");
        else if (command == 4)
        {
            do
            {
                puts("Введите целое число для включения в дерево:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = insert_avlt(tree, value);
            if (exit_code == OK)
                puts("Значение было успешно добавлено.");
        }
        else if (command == 5)
        {
            do
            {
                puts("Введите целое число для исключения из дерева:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = remove_from_avlt(tree, value);
            if (exit_code == OK)
                puts("Значение было успешно удалено.");
            else if (exit_code == NODE_NOT_FOUND)
            {
                puts("Значение не было найдено в дереве.");
                exit_code = OK;
            }
            else if (exit_code == EMPTY_TREE_ERR)
            {
                puts("Ошибка удаления: пустое дерево.");
                exit_code = OK;
            }
        }
        else if (command == 6)
        {
            do
            {
                puts("Введите целое число для поиска в дереве:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
            } while (scan_result != 1);
            
            exit_code = search_avlt_node(*tree, value, &target_node, &cmp_cnt);
            if (exit_code == EMPTY_TREE_ERR)
            {
                puts("Ошибка: поиск в пустом дереве.");
                exit_code = OK;
            }
            else if (exit_code == NODE_NOT_FOUND)
            {
                puts("Значение не было найдено в дереве.");
                exit_code = OK;
            }
            else
            {
                printf("Значение %d было успешно найдено.\n", value);
                if (target_node->parent != NULL)
                {
                    printf("Предок: %d\n", target_node->parent->value);
                }   
                else
                    printf("Является корнем дерева.\n");
                printf("Количество сравнений: %d\n", cmp_cnt);
            }
        }
        else if (command == 7)
            print_tree_debug(tree, AVLT);
        else
            puts("Ошибка ввода команды меню.");       
    } while (is_running && exit_code != ALLOC_ERR);
    return exit_code;
}
