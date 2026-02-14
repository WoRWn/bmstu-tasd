#ifndef QUEUE_LIST_H
#define QUEUE_LIST_H
#include "defines.h"

typedef struct node_t
{
    elem_t elem;
    struct node_t *next_node;
} node_t;

typedef struct queue_list_t
{
    node_t *pin;
    node_t *pout;
    size_t size;
    size_t max_size;
} queue_list_t;

exit_t process_queue_list(void);
void init_queue_list(queue_list_t *queue);
exit_t free_queue_node(node_t *node);
exit_t fill_queue_list(queue_list_t *queue_list);
exit_t clear_queue_list(queue_list_t *queue_list);
exit_t push_queue_list(queue_list_t *queue, node_t node);
exit_t pop_queue_list(queue_list_t *queue, node_t *elem);

#endif
