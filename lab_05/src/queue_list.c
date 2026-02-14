#include "queue_list.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>

void *free_addresses[FREE_ADDRESSES_LIM];
size_t free_size;

static void print_queue_list(queue_list_t queue);

exit_t process_queue_list(void)
{
    exit_t exit_code = OK;
    queue_list_t queue;
    init_queue_list(&queue);
    int is_running = 1;
    do
    {
        print_queue_menu();
        puts("Введите пункт меню:");
        int command;
        if (scanf("%d", &command) != 1)
        {
            puts("Некорректный ввод команды меню очереди.");
            exit_code = INVALID_QUEUE_MENU_COMMAND;
        }
        else if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            node_t node;
            puts("Введите значение элемента:");
            if (scanf("%d", &(node.elem.value)) != 1)
            {
                puts("Некорректный ввод элемента.");
                exit_code = INVALID_QUEUE_ELEM;
            }
            else
            {
                node.elem.time = 0.0;
                node.elem.count = 1;
                exit_code = push_queue_list(&queue, node);
                if (exit_code == OK)
                    puts("Элемент добавлен в очередь.");
                else if (exit_code == QUEUE_OVERFLOW)
                    puts("Ошибка: очередь переполнена.");
                else if (exit_code == QUEUE_ALLOC_ERR)
                    puts("Ошибка: не удалось выделить память.");
            }
        }
        else if (command == 2)
        {
            node_t node;
            exit_code = pop_queue_list(&queue, &node);
            if (exit_code == OK)
                printf("Элемент %d вынут из очереди.\n", node.elem.value);
            else if (exit_code == EMPTY_QUEUE)
                puts("Ошибка: очередь пуста.");
            else if (exit_code == NULL_FREE_PTR_ERR)
                puts("Ошибка: попытка освободить нулевой указатель.");
        }
        else if (command == 3)
            print_queue_list(queue);
        else
        {
            puts("Неверный пункт меню очереди.");
            exit_code = INVALID_QUEUE_MENU_COMMAND;
        }

        if (exit_code != OK && exit_code != QUEUE_ALLOC_ERR)
            exit_code = OK;

    } while (is_running && exit_code == OK);
    return exit_code;
}

void init_queue_list(queue_list_t *queue)
{
    queue->pin = NULL;
    queue->pout = NULL;
    queue->size = 0;
    queue->max_size = QUEUE_LEN;
    free_size = 0;
}

exit_t free_queue_node(node_t *node)
{
    int exit_code = OK;
    if (node == NULL)
        exit_code = NULL_FREE_PTR_ERR;
    else
    {
        free(node);
        node = NULL;
    }
    return exit_code;
}

exit_t fill_queue_list(queue_list_t *queue_list)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < queue_list->max_size && exit_code == OK; i++)
    {
        node_t node;
        node.elem.value = i;
        node.elem.count = 0;
        node.elem.time = 0.0;
        node.next_node = NULL;
        exit_code = push_queue_list(queue_list, node);
    }
    return exit_code;
}

exit_t clear_queue_list(queue_list_t *queue_list)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < queue_list->max_size && exit_code == OK; i++)
    {
        node_t node;
        exit_code = pop_queue_list(queue_list, &node);
    }
    return exit_code;
}

exit_t push_queue_list(queue_list_t *queue, node_t node)
{
    exit_t exit_code = OK;
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node)
        exit_code = QUEUE_ALLOC_ERR;
    else
    {
        *new_node = node;
        new_node->next_node = NULL;
        if (queue->size == 0)
        {
            queue->pin = new_node;
            queue->pout = new_node;
        }
        else
        {
            queue->pin->next_node = new_node;
            queue->pin = new_node;
        }
    }
    queue->size++;
    return exit_code;
}

exit_t pop_queue_list(queue_list_t *queue, node_t *elem)
{
    exit_t exit_code = OK;
    if (queue->size == 0)
        exit_code = EMPTY_QUEUE;
    else
    {
        node_t *cur_elem = queue->pout;
        elem->elem = cur_elem->elem;
        elem->next_node = NULL;
        queue->pout = queue->pout->next_node;
        queue->size--;
        // if (free_size < FREE_ADDRESSES_LIM)
        //     free_addresses[free_size++] = cur_elem;
        exit_code = free_queue_node(cur_elem);
        if (queue->size == 0)
            queue->pin = NULL;
    }
    return exit_code;
}

static void print_queue_list(queue_list_t queue)
{
    if (queue.size == 0)
        puts("Пустая очередь.");
    else
    {
        puts("Очередь:");
        for (node_t *cur_ptr = queue.pout; cur_ptr != NULL; cur_ptr = cur_ptr->next_node)
            printf("Значение: %d\tАдрес: %p\n", cur_ptr->elem.value, (void *)cur_ptr);
    }

    if (free_size == 0)
        puts("Пустой массив освобождавшихся адресов.");
    else
    {
        puts("Освобождавшиеся адреса:");
        for (size_t i = 0; i < free_size; i++)
            printf("%p\n", (void *)free_addresses[i]);
    }
}
