#include "defines.h"
#include "measure.h"
#include "menu.h"
#include "queue_array.h"
#include "queue_list.h"
#include "simulation.h"
#include <stdio.h>

#define REQUESTS_TO_SERVICE 1000

int main(void)
{
    int exit_code = OK;
    printf("%zu\n", sizeof(elem_t));
    int is_running = 1;
    do
    {
        print_menu();
        puts("Введите пункт меню:");
        int command;
        if (scanf("%d", &command) != 1)
        {
            puts("Некорректный ввод команды меню.");
            exit_code = INVALID_MENU_COMMAND;
        }
        else if (command == 0)
            is_running = 0;
        else if (command == 1)
            exit_code = process_queue_array();
        else if (command == 2)
            exit_code = process_queue_list();
        else if (command == 3)
            exit_code = measure_queues_operations();
        else if (command == 4)
            exit_code = simulate(REQUESTS_TO_SERVICE);
        else if (command == 5)
            edit_sim_settings();
        else if (command == 6)
            measure_simulation_performance();
        else
        {
            puts("Неверный пункт меню.");
            exit_code = INVALID_MENU_COMMAND;
        }
    } while (is_running && exit_code == OK);
    if (exit_code == QUEUE_ALLOC_ERR)
        puts("Ошибка выделения памяти.");
    return exit_code;
}
