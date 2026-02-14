#include "defines.h"
#include "tree.h"
#include <stdio.h>
#include "menu.h"
#include "fileop.h"
#include <stdlib.h>
#include "measures.h"

int main(void)
{
    exit_t exit_code = OK;

    tree_t tree;
    init_tree(&tree);
    int is_running = 1;
    do
    {
        print_menu();
        int command;
        puts("Введите пункт меню:");
        if (scanf("%d", &command) != 1)
            puts("Ошибка ввода команды меню.");
        else if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            do
            {
                puts("Введите название файла:");
                char filename[BUF_SIZE + 1];
                exit_code = input_filename(filename);
                if (exit_code == OK)
                    exit_code = parse_tree_from_file(&tree, filename);
                if (exit_code == INVALID_FILE_NAME)
                    puts("Некорректное имя файла.");
                else if (exit_code == FILE_NOT_FOUND)
                    puts("Файл с таким именем не был найден.");
                else if (exit_code == OK)
                    puts("Дерево было успешно считано с файла.");                
            } while (exit_code != OK || exit_code == ALLOC_NODE_ERR);
            if (exit_code != ALLOC_NODE_ERR)
                exit_code = OK;
        }
        else if (command == 2)
            print_tree(&tree);
        else if (command == 3)
            tree_traversal_prefix(tree);
        else if (command == 4)
            tree_traversal_infix(tree, PRINT);
        else if (command == 5)
            tree_traversal_postfix(tree);
        else if (command == 6)
        {
            int value;
            int scan_result;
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
            exit_code = insert_tree(&tree, value);
            if (exit_code == OK)
                puts("Значение было успешно добавлено.");
        }
        else if (command == 7)
        {
            int value;
            int scan_result;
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
            exit_code = remove_tree(&tree, value);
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
        else if (command == 8)
        {
            int value;
            int scan_result;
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
            node_t *target_node = NULL;
            node_t *parent_node = NULL;
            int pos;
            exit_code = search_tree_node(tree, value, &target_node, &parent_node, &pos);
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
                if (parent_node != NULL)
                {
                    printf("Предок: %d\n", parent_node->value);
                    printf((pos == 0) ? "Левый" : "Правый");
                    printf(" узел\n");
                }   
                else
                    printf("Является корнем дерева.\n");
            }
        }
        else if (command == 9)
        {
            int *nodes_cnt = NULL;
            size_t len;
            exit_code = count_tree_level_nodes(&tree, &nodes_cnt, &len);
            if (exit_code == EMPTY_TREE_ERR)
            {
                puts("Ошибка подсчета узлов на каждом уровне дерева: пустое дерево.");
                exit_code = OK;
            }
            else if (exit_code == OK)
            {
                puts("Количество узлов на каждом уровне дерева:");
                for (size_t i = 0; i < len; i++)
                    printf("Уровень %zu: %d\n", i + 1, nodes_cnt[i]);
            }
            if (nodes_cnt)
                free(nodes_cnt);
        }
        else if (command == 10)
        {
            int value;
            int scan_result;
            do
            {
                puts("Введите целое число для добавления в файл:");
                scan_result = scanf("%d", &value);
                if (scan_result != 1)
                {
                    puts("Некорректный ввод.");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                }
                    
            } while (scan_result != 1);
            puts("Введите название файла:");
            char filename[BUF_SIZE + 1];
            exit_code = input_filename(filename);
            if (exit_code == OK)
                exit_code = add_num_in_file(filename, "at", value);
            if (exit_code == OK)
                puts("Значение было успешно добавлено.");
        }
        else if (command == 11)
            exit_code = measure_add_file_and_tree();
        else if (command == 12)
            exit_code = measure_tree_search();
        else if (command == 13)
            exit_code = measure_tree_traversal_infix();
        else if (command == 14)
            measure_bytes();
    }
    while (is_running && exit_code == OK);
    free_tree(&tree);
    if (exit_code == ALLOC_NODE_ERR)
        puts("Ошибка выделения памяти.");
    return exit_code;
}
