#define _POSIX_C_SOURCE 199309L
#include "fileop.h"
#include "measures.h"
#include "tree.h"
#include <time.h>
#include <stdlib.h>

#define ITERS 1000
#define SIZES 9

#define NUM 100

size_t sizes[SIZES] = { 10, 25, 50, 75, 100, 250, 500, 750, 1000 };

static size_t get_file_size(const char *filename);

exit_t measure_add_file_and_tree(void)
{
    exit_t exit_code = OK;
    tree_t tree;
    init_tree(&tree);
    double sum_time_file;
    double sum_time_tree;
    struct timespec start, end;
    
    puts("");
    puts("Сравнение времени добавления элементов:");
    puts("+--------+--------------------------------------+--------------------------------------+");
    puts("|        |        Абсолютные значения (нс)      |       Процентное соотношение (%)     |");
    puts("| Кол-во +------------------+-------------------+------------------+-------------------+");
    puts("| добавл |   Добавление в   |   Добавление в    |   Добавление в   |   Добавление в    |");
    puts("|  ений  |      файл        |      дерево       |      файл        |      дерево       |");
    puts("+--------+------------------+-------------------+------------------+-------------------+");

    for (size_t i = 0; i < SIZES; i++)
    {
        sum_time_file = 0.0;
        sum_time_tree = 0.0;
        for (size_t j = 0; j < ITERS && exit_code == OK; j++)
        {
            clock_gettime(CLOCK_MONOTONIC_RAW, &start);
            for (size_t k = 0; k < sizes[i] && exit_code == OK; k++)
                exit_code = insert_tree(&tree, rand() % NUM);
            clock_gettime(CLOCK_MONOTONIC_RAW, &end);
            sum_time_tree += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

            clock_gettime(CLOCK_MONOTONIC_RAW, &start);
            for (size_t k = 0; k < sizes[i] && exit_code == OK; k++)
                exit_code = add_num_in_file("out/measures.txt", "at", rand() % NUM);
            clock_gettime(CLOCK_MONOTONIC_RAW, &end);
            sum_time_file += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
        }
        sum_time_tree /= ITERS;
        sum_time_file /= ITERS;

        double file_percent = 100.0;
        double tree_percent = (sum_time_tree / sum_time_file) * 100;
        
        printf("| %6zu | %16.2lf | %17.2lf | %15.2lf%% | %16.2lf%% |\n", 
               sizes[i], sum_time_file, sum_time_tree, file_percent, tree_percent);
    }
    puts("+--------+--------------------------------------+--------------------------------------+");   
    free_tree(&tree);
    return exit_code;
}

exit_t measure_tree_search(void)
{
    exit_t exit_code = OK;
    tree_t tree_perfect, tree_mid, tree_worst;
    init_tree(&tree_perfect);
    init_tree(&tree_mid);
    init_tree(&tree_worst);

    exit_code = parse_tree_from_file(&tree_perfect, "out/height_perfect.txt");
    if (exit_code == OK)
        exit_code = parse_tree_from_file(&tree_mid, "out/height_mid.txt");
    if (exit_code == OK)
        exit_code = parse_tree_from_file(&tree_worst, "out/height_worst.txt");

    puts("Сравнение времени поиска случайного узла в деревьях для 128 узлов:");
    double sum_time_worst = 0.0, sum_time_mid = 0.0, sum_time_perfect = 0.0;
    struct timespec start, end;
    for (size_t i = 0; i < ITERS && exit_code == OK; i++)
    {
        int search_value = rand() % 128;

        node_t *target = NULL, *parent = NULL;
        int pos;
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        search_tree_node(tree_worst, search_value, &target, &parent, &pos);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_worst += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        search_tree_node(tree_mid, search_value, &target, &parent, &pos);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_mid += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        search_tree_node(tree_perfect, search_value, &target, &parent, &pos);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_perfect += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }
    sum_time_worst /= ITERS;
    sum_time_mid /= ITERS;
    sum_time_perfect /= ITERS;

    int height_perfect, height_mid, height_worst;
    count_tree_height(&tree_perfect, &height_perfect);
    count_tree_height(&tree_mid, &height_mid);
    count_tree_height(&tree_worst, &height_worst);
    printf("Идеальное дерево (мин. высота, макс. ветвление): %lf нс, высота: %d\n", sum_time_perfect, height_perfect);
    printf("Случайное (среднее) дерево (средняя высота, среднее ветвление): %lf нс, высота: %d\n", sum_time_mid, height_mid);
    printf("Вырожденное дерево (макс. высота, мин. ветвление): %lf нс, высота: %d\n", sum_time_worst, height_worst);
    
    free_tree(&tree_perfect);
    free_tree(&tree_mid);
    free_tree(&tree_worst);
    return exit_code;
}

exit_t measure_tree_traversal_infix(void)
{
    exit_t exit_code = OK;
    tree_t tree_perfect, tree_mid, tree_worst;
    init_tree(&tree_perfect);
    init_tree(&tree_mid);
    init_tree(&tree_worst);

    exit_code = parse_tree_from_file(&tree_perfect, "out/height_perfect.txt");
    if (exit_code == OK)
        exit_code = parse_tree_from_file(&tree_mid, "out/height_mid.txt");
    if (exit_code == OK)
        exit_code = parse_tree_from_file(&tree_worst, "out/height_worst.txt");

    puts("Сравнение времени сортировки дерева из 128 узлов:");
    double sum_time_worst = 0.0, sum_time_mid = 0.0, sum_time_perfect = 0.0;
    struct timespec start, end;
    for (size_t i = 0; i < ITERS && exit_code == OK; i++)
    {
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        tree_traversal_infix(tree_worst, NO_PRINT);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_worst += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        tree_traversal_infix(tree_mid, NO_PRINT);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_mid += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        tree_traversal_infix(tree_perfect, NO_PRINT);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        sum_time_perfect += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }
    sum_time_worst /= ITERS;
    sum_time_mid /= ITERS;
    sum_time_perfect /= ITERS;

    int height_perfect, height_mid, height_worst;
    count_tree_height(&tree_perfect, &height_perfect);
    count_tree_height(&tree_mid, &height_mid);
    count_tree_height(&tree_worst, &height_worst);
    printf("Идеальное дерево (мин. высота, макс. ветвление): %lf нс, высота: %d\n", sum_time_perfect, height_perfect);
    printf("Случайное (среднее) дерево (средняя высота, среднее ветвление): %lf нс, высота: %d\n", sum_time_mid, height_mid);
    printf("Вырожденное дерево (макс. высота, мин. ветвление): %lf нс, высота: %d\n", sum_time_worst, height_worst);
    
    free_tree(&tree_perfect);
    free_tree(&tree_mid);
    free_tree(&tree_worst);
    return exit_code;
}

void measure_bytes(void)
{
    tree_t tree10, tree25, tree50, tree75, tree100, tree250, tree500, tree750, tree1000;
    init_tree(&tree10);
    init_tree(&tree25);
    init_tree(&tree50);
    init_tree(&tree75);
    init_tree(&tree100);
    init_tree(&tree250);
    init_tree(&tree500);
    init_tree(&tree750);
    init_tree(&tree1000);

    puts("");
    puts("Сравнение объема памяти в зависимости от количества элементов:");
    puts("+--------+--------------------------------------+--------------------------------------+");
    puts("|        |      Абсолютные значения (байт)      |       Процентное соотношение (%)     |");
    puts("| Кол-во +------------------+-------------------+------------------+-------------------+");
    puts("|  узлов |       Файл       |      Дерево       |       Файл       |       Дерево      |");
    puts("+--------+------------------+-------------------+------------------+-------------------+");
    int tree10_size = sizeof(tree_t) + 10 * sizeof(node_t);
    int tree25_size = sizeof(tree_t) + 25 * sizeof(node_t);
    int tree50_size = sizeof(tree_t) + 50 * sizeof(node_t);
    int tree75_size = sizeof(tree_t) + 75 * sizeof(node_t);
    int tree100_size = sizeof(tree_t) + 100 * sizeof(node_t);
    int tree250_size = sizeof(tree_t) + 250 * sizeof(node_t);
    int tree500_size = sizeof(tree_t) + 500 * sizeof(node_t);
    int tree750_size = sizeof(tree_t) + 750 * sizeof(node_t);
    int tree1000_size = sizeof(tree_t) + 1000 * sizeof(node_t);

    int file10_size = get_file_size("out/tree10.txt");
    int file25_size = get_file_size("out/tree25.txt");
    int file50_size = get_file_size("out/tree50.txt");
    int file75_size = get_file_size("out/tree75.txt");
    int file100_size = get_file_size("out/tree100.txt");
    int file250_size = get_file_size("out/tree250.txt");
    int file500_size = get_file_size("out/tree500.txt");
    int file750_size = get_file_size("out/tree750.txt");
    int file1000_size = get_file_size("out/tree1000.txt");

    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               10, file10_size, tree10_size, 100, (double) tree10_size / (double) file10_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               25, file25_size, tree25_size, 100, (double) tree25_size / (double) file25_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               50, file50_size, tree50_size, 100, (double) tree50_size / (double) file50_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               75, file75_size, tree75_size, 100, (double) tree75_size / (double) file75_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               100, file100_size, tree100_size, 100, (double) tree100_size / (double) file100_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               250, file250_size, tree250_size, 100, (double) tree250_size / (double) file250_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               500, file500_size, tree500_size, 100, (double) tree500_size / (double) file500_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               750, file750_size, tree750_size, 100, (double) tree750_size / (double) file750_size * 100);
    printf("| %6d | %16d | %17d | %15d%% | %16.2lf%% |\n", 
               1000, file1000_size, tree1000_size, 100, (double) tree1000_size / (double) file1000_size * 100);
    puts("+--------+--------------------------------------+--------------------------------------+");  
}
 
static size_t get_file_size(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fclose(file);
    return size;
}
