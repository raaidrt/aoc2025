#include "list.h"
#include <assert.h>

list_node_t *list_empty() { return NULL; }

size_t list_size(list_node_t *list) {
  if (list == NULL) {
    return 0;
  }
  return list->size;
}

list_node_t *list_cons(void *head, list_node_t *tail) {
  list_node_t *list = malloc(sizeof(list_node_t));
  list->element = head;
  list->next = tail;
  list->size = list_size(tail) + 1;
  return list;
}

list_pop_status_t list_pop(list_node_t *list, void **element,
                           list_node_t **new_list) {
  if (list == NULL) {
    *element = NULL;
    *new_list = NULL;
    return LIST_EMPTY;
  }
  *element = list->element;
  *new_list = list->next;
  free(list);
  return LIST_POPPED_ELEMENT;
}

list_node_t *list_reverse(list_node_t *list) {
  list_node_t *new_list = list_empty();
  size_t initial_size = list_size(list);
  void *element;
  list_node_t *popped_list;
  while (list_pop(list, &element, &popped_list) != LIST_EMPTY) {
    list = popped_list;
    new_list = list_cons(element, new_list);
  }
  assert(initial_size == list_size(new_list));
  return new_list;
}

void list_free(list_node_t *list, free_element_fn_t *free_element) {
  while (list != NULL) {
    list_node_t *new_list = list->next;
    (*free_element)(list->element);
    free(list);
    list = new_list;
  }
}

bool list_contains(list_node_t *list, void *elem, equality_fn_t *eq) {
  for (list_node_t *node = list; node != NULL; node = node->next) {
    if ((*eq)(node->element, elem)) {
      return true;
    }
  }
  return false;
}
