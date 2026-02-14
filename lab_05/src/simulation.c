#include "simulation.h"
#include "queue_array.h"
#include "queue_list.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OK 0
#define FAILURE 1

stats_t stats = { 0, 0, 0.0, 0, 0, 0, 0.0 };

sim_settings_t settings = { 0, 6, 0, 1, 5 };

static void print_settings_menu(void);
static double rand_range(double min, double max);
static void print_cur_stats(void);
static void print_res_stats(void);

exit_t simulate(int size)
{
    int exit_code = OK;
    int command;
    puts("");
    puts("Выберите релизацию очереди для симуляции:");
    puts("1 - Очередь на массиве.");
    puts("2 - Очередь на списке.");
    if (scanf("%d", &command) != 1)
    {
        puts("Некорректный ввод команды симуляции.");
        exit_code = INVALID_SIMULATION_MENU_COMMAND;
    }
    else if (command == 1)
        simulate_array(size);
    else if (command == 2)
        simulate_list(size);
    else
    {
        puts("Неверный пункт меню симуляции.");
        exit_code = INVALID_SIMULATION_MENU_COMMAND;
    }

    if (exit_code != OK)
        exit_code = OK;

    return exit_code;
}

void edit_sim_settings(void)
{
    int exit_code = OK;
    int is_running = 1;
    do
    {
        print_settings_menu();
        int command;
        while (scanf("%d", &command) != 1 || command < 0 || command > 3)
        {
            puts("Некорректный ввод.");
            print_settings_menu();
        }

        if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            do
            {
                puts("Введите интервал времени Т1:");
                if (scanf("%lf%lf", &settings.t1_start, &settings.t1_end) != 2)
                {
                    puts("Некорректный ввод.");
                    exit_code = FAILURE;
                }
                else
                    exit_code = OK;
            } while (exit_code != OK);
        }
        else if (command == 2)
        {
            do
            {
                puts("Введите интервал времени Т2:");
                if (scanf("%lf%lf", &settings.t2_start, &settings.t2_end) != 2)
                {
                    puts("Некорректный ввод.");
                    exit_code = FAILURE;
                }
                else
                    exit_code = OK;
            } while (exit_code != OK);
        }
        else if (command == 3)
        {
            do
            {
                puts("Введите количество повторений цикла обработки автоматом:");
                if (scanf("%d", &settings.count) != 1)
                {
                    puts("Некорректный ввод.");
                    exit_code = FAILURE;
                }
                else
                    exit_code = OK;
            } while (exit_code != OK);
        }
    } while (is_running);
}

void simulate_array(int size)
{
    exit_t exit_code = OK;
    queue_arr_t queue;
    init_queue_array(&queue);

    stats.cur_queue_size = 0;
    stats.avg_queue_size = 0;
    stats.cur_time = 0.0;
    stats.input_cnt = 0;
    stats.output_cnt = 0;
    stats.service_device_activations = 0;
    stats.service_device_free_time = 0.0;

    double next_arrival_time = rand_range(settings.t1_start, settings.t1_end);
    double service_device_time_to_free = 0.0;
    int service_device_is_busy = 0;
    elem_t cur_request;
    int sum_queue_size = 0;
    int queue_size_measurements = 0;

    puts("");
    puts("Начало симуляции для очереди-массива.");
    printf("Параметры: T1 = [%lf-%lf], T2 = [%lf-%lf], циклов: %d\n", settings.t1_start, settings.t1_end, settings.t2_start, settings.t2_end, settings.count);

    while (stats.output_cnt < size && exit_code == OK)
    {
        int event_was_processed = 0;

        if (stats.cur_time >= next_arrival_time)
        {
            elem_t new_request;
            new_request.value = stats.input_cnt + 1;
            new_request.time = stats.cur_time;
            new_request.count = 0;

            if (push_queue_array(&queue, new_request) == OK)
            {
                stats.input_cnt++;
                stats.cur_queue_size = queue.size;

                sum_queue_size += queue.size;
                queue_size_measurements++;
            }
            else
                exit_code = QUEUE_OVERFLOW;

            next_arrival_time = stats.cur_time + rand_range(settings.t1_start, settings.t1_end);
            event_was_processed = 1;
        }

        if (service_device_is_busy && stats.cur_time >= service_device_time_to_free && exit_code == OK)
        {
            service_device_is_busy = 0;
            stats.service_device_activations++;
            cur_request.count++;

            if (cur_request.count >= settings.count)
            {
                stats.output_cnt++;
                if (stats.output_cnt == size)
                    break;
                if (stats.output_cnt % 100 == 0)
                {
                    stats.avg_queue_size = (queue_size_measurements > 0) ? sum_queue_size / queue_size_measurements : 0;
                    print_cur_stats();
                }
            }
            else
            {
                cur_request.time = stats.cur_time;
                if (push_queue_array(&queue, cur_request) == OK)
                {
                    stats.cur_queue_size = queue.size;
                    sum_queue_size += queue.size;
                    queue_size_measurements++;
                }
                else
                    exit_code = QUEUE_OVERFLOW;
            }
            event_was_processed = 1;
        }

        if (!service_device_is_busy && queue.size > 0 && exit_code == OK)
        {
            if (pop_queue_array(&queue, &cur_request) == OK)
            {
                service_device_is_busy = 1;
                service_device_time_to_free = stats.cur_time + rand_range(settings.t2_start, settings.t2_end);
                stats.cur_queue_size = queue.size;
                sum_queue_size += queue.size;
                queue_size_measurements++;
                event_was_processed = 1;
            }
        }

        if (!event_was_processed && exit_code == OK)
        {
            double next_event = (service_device_is_busy && service_device_time_to_free < next_arrival_time) ? service_device_time_to_free : next_arrival_time;
            if (next_event > stats.cur_time)
            {
                if (!service_device_is_busy && queue.size == 0)
                    stats.service_device_free_time += (next_event - stats.cur_time);
                stats.cur_time = next_event;
            }
        }
    }
    if (exit_code != OK)
        puts("Во время симуляции была переполнена очередь.");
    else
    {
        stats.avg_queue_size = (queue_size_measurements > 0) ? sum_queue_size / queue_size_measurements : 0;
        puts("Конец симуляции.");
        print_res_stats();

        puts("Анализ:");
        double expected_time = stats.service_device_activations * ((settings.t2_end + settings.t2_start) / 2) + stats.service_device_free_time;
        printf("Время моделирования (через работу и простаивание аппарата): ожидаемое - %lf, фактическое - %lf\n", expected_time, stats.cur_time);
        printf("Погрешность: %lf%%\n", fabs(expected_time - stats.cur_time) / expected_time * 100);

        double expected_input_cnt = stats.cur_time / ((settings.t1_end + settings.t1_start) / 2);
        printf("Количество вошедших заявок: ожидаемое - %lf, фактическое - %d\n", expected_input_cnt, stats.input_cnt);
        printf("Погрешность: %lf%%\n", fabs(expected_input_cnt - stats.input_cnt) / expected_input_cnt * 100);
    }
    clear_queue_array(&queue);
}

void simulate_list(int size)
{
    exit_t exit_code = OK;
    queue_list_t queue;
    init_queue_list(&queue);

    stats.cur_queue_size = 0;
    stats.avg_queue_size = 0;
    stats.cur_time = 0.0;
    stats.input_cnt = 0;
    stats.output_cnt = 0;
    stats.service_device_activations = 0;
    stats.service_device_free_time = 0.0;

    double next_arrival_time = rand_range(settings.t1_start, settings.t1_end);
    double service_device_time_to_free = 0.0;
    int service_device_is_busy = 0;
    node_t cur_request;
    int sum_queue_size = 0;
    int queue_size_measurements = 0;

    puts("");
    puts("Начало симуляции для очереди-списка.");
    printf("Параметры: T1 = [%lf-%lf], T2 = [%lf-%lf], циклов: %d\n", settings.t1_start, settings.t1_end, settings.t2_start, settings.t2_end, settings.count);

    while (stats.output_cnt < size && exit_code == OK)
    {
        int event_was_processed = 0;

        if (stats.cur_time >= next_arrival_time)
        {
            node_t new_request;
            new_request.elem.value = stats.input_cnt + 1;
            new_request.elem.time = stats.cur_time;
            new_request.elem.count = 0;
            new_request.next_node = NULL;

            if (push_queue_list(&queue, new_request) == OK)
            {
                stats.input_cnt++;
                stats.cur_queue_size = queue.size;

                sum_queue_size += queue.size;
                queue_size_measurements++;
            }
            else
                exit_code = QUEUE_OVERFLOW;

            next_arrival_time = stats.cur_time + rand_range(settings.t1_start, settings.t1_end);
            event_was_processed = 1;
        }

        if (service_device_is_busy && stats.cur_time >= service_device_time_to_free && exit_code == OK)
        {
            service_device_is_busy = 0;
            stats.service_device_activations++;
            cur_request.elem.count++;

            if (cur_request.elem.count >= settings.count)
            {
                stats.output_cnt++;
                if (stats.output_cnt == size)
                    break;
                if (stats.output_cnt % 100 == 0)
                {
                    stats.avg_queue_size = (queue_size_measurements > 0) ? sum_queue_size / queue_size_measurements : 0;
                    print_cur_stats();
                }
            }
            else
            {
                cur_request.elem.time = stats.cur_time;
                if (push_queue_list(&queue, cur_request) == OK)
                {
                    stats.cur_queue_size = queue.size;
                    sum_queue_size += queue.size;
                    queue_size_measurements++;
                }
                else
                    exit_code = QUEUE_OVERFLOW;
            }
            event_was_processed = 1;
        }

        if (!service_device_is_busy && queue.size > 0 && exit_code == OK)
        {
            if (pop_queue_list(&queue, &cur_request) == OK)
            {
                service_device_is_busy = 1;
                service_device_time_to_free = stats.cur_time + rand_range(settings.t2_start, settings.t2_end);
                stats.cur_queue_size = queue.size;
                sum_queue_size += queue.size;
                queue_size_measurements++;
                event_was_processed = 1;
            }
        }

        if (!event_was_processed && exit_code == OK)
        {
            double next_event = (service_device_is_busy && service_device_time_to_free < next_arrival_time) ? service_device_time_to_free : next_arrival_time;
            if (next_event > stats.cur_time)
            {
                if (!service_device_is_busy && queue.size == 0)
                    stats.service_device_free_time += (next_event - stats.cur_time);
                stats.cur_time = next_event;
            }
        }
    }
    if (exit_code != OK)
        puts("Во время симуляции была переполнена очередь.");
    else
    {
        stats.avg_queue_size = (queue_size_measurements > 0) ? sum_queue_size / queue_size_measurements : 0;
        puts("Конец симуляции.");
        print_res_stats();

        puts("Анализ:");
        double expected_time = stats.service_device_activations * ((settings.t2_end + settings.t2_start) / 2) + stats.service_device_free_time;
        printf("Время моделирования (через работу и простаивание аппарата): ожидаемое - %lf, фактическое - %lf\n", expected_time, stats.cur_time);
        printf("Погрешность: %lf%%\n", fabs(expected_time - stats.cur_time) / expected_time * 100);

        double expected_input_cnt = stats.cur_time / ((settings.t1_end + settings.t1_start) / 2);
        printf("Количество вошедших заявок: ожидаемое - %lf, фактическое - %d\n", expected_input_cnt, stats.input_cnt);
        printf("Погрешность: %lf%%\n", fabs(expected_input_cnt - stats.input_cnt) / expected_input_cnt * 100);
    }
    clear_queue_list(&queue);
}

static void print_settings_menu(void)
{
    puts("");
    puts("Введите номер настройки для изменения:");
    puts("==================================================================");
    puts("0 - Выход из меню.");
    printf("1 - Интервал времени Т1 (текущее значение: %lf-%lf)\n", settings.t1_start, settings.t1_end);
    printf("2 - Интервал времени Т2 (текущее значение: %lf-%lf)\n", settings.t2_start, settings.t2_end);
    printf("3 - Количество повторений обработки (текущее значение: %d):\n", settings.count);
    puts("==================================================================");
    puts("");
}

static double rand_range(double min, double max)
{
    return min + ((double)rand() / (double)RAND_MAX) * (max - min);
}

static void print_cur_stats(void)
{
    puts("");
    printf("Обработано заявок: %d\n", stats.output_cnt);
    printf("Текущая длина очереди: %d\n", stats.cur_queue_size);
    printf("Средняя длина очереди: %d\n", stats.avg_queue_size);
    puts("");
}

static void print_res_stats(void)
{
    puts("");
    printf("Общее время моделирования: %lf\n", stats.cur_time);
    printf("Количество вошедших заявок: %d\n", stats.input_cnt);
    printf("Количество вышедших заявок: %d\n", stats.output_cnt);
    printf("Количество срабатываний ОА: %d\n", stats.service_device_activations);
    printf("Время простоя аппарата: %lf\n", stats.service_device_free_time);
    puts("");
}
