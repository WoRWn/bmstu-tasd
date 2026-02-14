#include <stdio.h>
#include "defines.h"
#include "graph.h"
#include "file_op.h"
#include <string.h>

#define FILENAME_LIM 50

static void print_menu(void);
static void clear_stdin(void);

int main(void)
{
    exit_t exit_code = OK;
    graph_t graph;
    init_graph(&graph);
    exit_code = alloc_graph(&graph);
    
    if (exit_code == OK)
    {
        int is_running = 1;
        do
        {
            print_menu();
            puts("Введите команду:");
            int cmd;
            if (scanf("%d", &cmd) != 1)
            {
                clear_stdin();
                puts("Некорректная команда.");
            }
            else if (cmd == 0)
                is_running = 0;
            else if (cmd == 1)
            {
                char filename[FILENAME_LIM + 1];
                FILE *file = NULL;
                clear_stdin();
                do
                {  
                    puts("Введите название файла:");
                    if (exit_code != OK)
                        puts("Некорректный файл.");

                    if (fgets(filename, sizeof(filename), stdin) == NULL)
                        exit_code = INVALID_FILE;
                    else
                    {
                        filename[strcspn(filename, "\n")] = '\0';
                        exit_code = file_open(&file, filename, "rt");
                    }    
                }   
                while (exit_code != OK);
                exit_code = parse_graph_from_file(file, &graph);
                file_close(&file);
                if (exit_code == INVALID_FILE_DATA)
                    puts("Некорректные данные в файле.");
                else if (exit_code == DUPLICATE_EDGE_ERR)
                    puts("Ребро уже есть в графе.");
                else if (exit_code == OK)
                    puts("Граф успешно считан с файла.");
                
                if (exit_code != ALLOC_ERR)
                    exit_code = OK;
            }
            else if (cmd == 2)
            {
                int src, dst;
                puts("Введите ребро:");
                if (scanf("%d%d", &src, &dst) != 2 || src < 0 || dst < 0)
                    exit_code = INVALID_GRAPH_EDGE;
                else
                    exit_code = add_graph_edge(&graph, src, dst);
                clear_stdin();
                if (exit_code == INVALID_GRAPH_EDGE)
                    puts("Некорректное ребро графа.");
                else if (exit_code == DUPLICATE_EDGE_ERR)
                    puts("Ребро уже есть в графе.");
                else if (exit_code == OK)
                    puts("Ребро успешно добавлено в граф.");
                
                if (exit_code != ALLOC_ERR)
                    exit_code = OK;
            }
            else if (cmd == 3)
            {
                int src, dst;
                puts("Введите ребро:");
                if (scanf("%d%d", &src, &dst) != 2 || src < 0 || dst < 0)
                    exit_code = INVALID_GRAPH_EDGE;
                else
                    exit_code = remove_graph_edge(&graph, src, dst);
                clear_stdin();
                if (exit_code == INVALID_GRAPH_EDGE)
                    puts("Некорректное ребро графа.");
                else if (exit_code == EMPTY_GRAPH_ERR)
                    puts("Ошибка удаления: пустой граф.");
                else if (exit_code == EDGE_NOT_FOUND)
                    puts("Ребро не было найдено в графе.");
                else if (exit_code == OK)
                    puts("Ребро успешно удаено из графа.");
                
                if (exit_code != ALLOC_ERR)
                    exit_code = OK;
            }
            else if (cmd == 4)
            {
                char filename[FILENAME_LIM + 1];
                clear_stdin();
                do
                {  
                    puts("Введите название файла:");
                    if (exit_code != OK)
                        puts("Некорректный файл.");

                    if (fgets(filename, sizeof(filename), stdin) == NULL)
                        exit_code = INVALID_FILE;
                    else
                        exit_code = OK;
                }   
                while (exit_code != OK);
                filename[strcspn(filename, "\n")] = '\0';
                visualize_graph(&graph, filename);
            }
            else if (cmd == 5)
            {
                int start;
                int *visited = NULL;
                puts("Введите стартовую вершину:");
                if (scanf("%d", &start) != 1 || start < 0)
                    exit_code = INVALID_DOT;
                else
                    exit_code = find_unreachable_dots(&graph, start, visited);
                if (exit_code == EMPTY_GRAPH_ERR)
                    puts("Пустой граф.");
                else if (exit_code == INVALID_DOT)
                    puts("Некорректная вершина.");

                if (exit_code != ALLOC_ERR)
                    exit_code = OK;
            }
            else
                puts("Некорректная команда.");

        } while (is_running && exit_code != ALLOC_ERR);
    }
        
    free_graph(&graph);
    if (exit_code == ALLOC_ERR)
        puts("Ошибка выделения памяти.");
    return exit_code;
}

static void print_menu(void)
{
    puts("");
    puts("Меню:");
    puts("0 - Выйти из программы.");
    puts("1 - Ввести граф из файла.");
    puts("2 - Добавить ребро в граф.");
    puts("3 - Удалить ребро из графа.");
    puts("4 - Визуализировать граф.");
    puts("5 - Найти все вершины орграфа, недостижимые из заданной вершины.");
    puts("");
}

static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        continue;
}
