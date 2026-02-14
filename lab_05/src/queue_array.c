#include "queue_array.h"
#include "menu.h"
#include <stdio.h>

static void print_queue_array(queue_arr_t queue);

exit_t process_queue_array(void)
{
    exit_t exit_code = OK;
    queue_arr_t queue;
    init_queue_array(&queue);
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
            elem_t elem;
            puts("Введите значение элемента:");
            if (scanf("%d", &(elem.value)) != 1)
            {
                puts("Некорректный ввод элемента.");
                exit_code = INVALID_QUEUE_ELEM;
            }
            else
            {
                elem.time = 0.0;
                elem.count = 1;
                exit_code = push_queue_array(&queue, elem);
                if (exit_code == OK)
                    puts("Элемент добавлен в очередь.");
                else if (exit_code == QUEUE_OVERFLOW)
                    puts("Ошибка: очередь переполнена.");
            }
        }
        else if (command == 2)
        {
            elem_t elem;
            exit_code = pop_queue_array(&queue, &elem);
            if (exit_code == OK)
                printf("Элемент %d вынут из очереди.\n", elem.value);
            else if (exit_code == EMPTY_QUEUE)
                puts("Ошибка: очередь пуста.");
        }
        else if (command == 3)
            print_queue_array(queue);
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

void init_queue_array(queue_arr_t *queue)
{
    queue->pin = queue->arr;
    queue->pout = queue->arr;
    queue->size = 0;
    queue->max_size = QUEUE_LEN;
}

exit_t fill_queue_array(queue_arr_t *queue_array)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < queue_array->max_size && exit_code == OK; i++)
    {
        elem_t elem;
        elem.value = i;
        elem.count = 0;
        elem.time = 0.0;
        exit_code = push_queue_array(queue_array, elem);
    }
    return exit_code;
}

exit_t clear_queue_array(queue_arr_t *queue_array)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < queue_array->max_size && exit_code == OK; i++)
    {
        elem_t elem;
        exit_code = pop_queue_array(queue_array, &elem);
    }
    return exit_code;
}

exit_t push_queue_array(queue_arr_t *queue, elem_t elem)
{
    exit_t exit_code = OK;
    if (queue->size == queue->max_size)
        exit_code = QUEUE_OVERFLOW;
    else
    {
        if (queue->pin == queue->arr + queue->max_size)
            queue->pin = queue->arr;
        *(queue->pin) = elem;
        queue->pin++;
        queue->size++;
    }
    return exit_code;
}

exit_t pop_queue_array(queue_arr_t *queue, elem_t *elem)
{
    exit_t exit_code = OK;
    if (queue->size == 0)
        exit_code = EMPTY_QUEUE;
    else
    {
        if (queue->pout == queue->arr + queue->max_size)
            queue->pout = queue->arr;
        *elem = *(queue->pout);
        queue->pout++;
        queue->size--;
    }
    return exit_code;
}

static void print_queue_array(queue_arr_t queue)
{
    if (queue.size == 0)
        puts("Пустая очередь.");
    else
    {
        puts("Очередь:");

        if (queue.pout < queue.pin)
            for (elem_t *cur_ptr = queue.pout; cur_ptr < queue.pin; cur_ptr++)
                printf("Значение: %d\tАдрес: %p\n", cur_ptr->value, (void *)cur_ptr);
        else
        {
            for (elem_t *cur_ptr = queue.pout; cur_ptr < queue.arr + queue.max_size; cur_ptr++)
                printf("Значение: %d\tАдрес: %p\n", cur_ptr->value, (void *)cur_ptr);
            for (elem_t *cur_ptr = queue.arr; cur_ptr < queue.pin; cur_ptr++)
                printf("Значение: %d\tАдрес: %p\n", cur_ptr->value, (void *)cur_ptr);
        }
    }
}
