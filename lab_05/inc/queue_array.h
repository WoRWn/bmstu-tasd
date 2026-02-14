#ifndef QUEUE_ARRAY_H
#define QUEUE_ARRAY_H
#include "defines.h"

typedef struct queue_arr_t
{
    elem_t arr[QUEUE_LEN];
    elem_t *pin;
    elem_t *pout;
    size_t size;
    size_t max_size;
} queue_arr_t;

exit_t process_queue_array(void);
void init_queue_array(queue_arr_t *queue);
exit_t fill_queue_array(queue_arr_t *queue_array);
exit_t clear_queue_array(queue_arr_t *queue_array);
exit_t push_queue_array(queue_arr_t *queue, elem_t elem);
exit_t pop_queue_array(queue_arr_t *queue, elem_t *elem);

#endif
