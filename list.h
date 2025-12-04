#ifndef _LIST_H
#define _LIST_H

#include <stdbool.h>
#include <stdlib.h>

struct list_node {
  void *element;
  struct list_node *next;
  size_t size;
};
typedef struct list_node list_node_t;

/**
 * list_empty creates an empty list and returns it
 */
list_node_t *list_empty();

/**
 * list_size returns the size of a list
 */
size_t list_size(list_node_t *list);

/**
 * cons adds an element head to the tail of an existing list
 */
list_node_t *list_cons(void *head, list_node_t *tail);

enum list_pop_status { LIST_POPPED_ELEMENT, LIST_EMPTY };
typedef enum list_pop_status list_pop_status_t;

/**
 * pop pops the head of a list
 *
 * @param list is the list to pop
 * @param element is a pointer to the location which will contain
 *   the popped element. if list is empty, then this will contain
 *   NULL, otherwise will contain the element at the head
 * @param new_list contains the new list. if list is empty, then will
 *  store NULL, otherwise the new list
 * @returns whether a new element was popped or not
 */
list_pop_status_t list_pop(list_node_t *list, void **element,
                           list_node_t **new_list);

/**
 * list_reverse reverse a list
 *
 * @param list is the list to reverse. note that this list is
 *   is free'd after reversing
 * @returns the new reversed list
 */
list_node_t *list_reverse(list_node_t *list);

typedef void free_element_fn_t(void *element);

/** list_free frees the list
 *
 * @param list is the list to free
 * @param free_element is the function to call on the elements
 *   to free the elements
 */
void list_free(list_node_t *list, free_element_fn_t *free_element);

typedef bool equality_fn_t(void *a, void *b);

/** list_contains tells us whether the list contains elem
 *
 * @param list is the list to check
 * @param elem is the element to find
 * @param eq is the equality function
 * @returns true if elem is in list, false otherwise
 */
bool list_contains(list_node_t *list, void *elem, equality_fn_t *eq);

#endif
