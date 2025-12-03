#include <stdio.h>
#include <stdlib.h>

#define INPUT_FILE_NAME "inp.txt"

struct list_node {
  struct list_node *next;
  char c;
  int freq;
};
typedef struct list_node list_node_t;

list_node_t *empty() { return NULL; }

list_node_t *cons(char head_c, int head_freq, list_node_t *tail) {
  list_node_t *list = malloc(sizeof(list_node_t));
  list->c = head_c;
  list->freq = head_freq;
  list->next = tail;
  return list;
}

struct list_items {
  char c;
  int freq;
  list_node_t *list;
};
typedef struct list_items list_items_t;

list_items_t *pop(list_node_t *list) {
  if (list == NULL) {
    return NULL;
  } else {
    char c = list->c;
    int freq = list->freq;
    list_node_t *tail = list->next;
    free(list);
    list_items_t *items = malloc(sizeof(list_items_t));
    items->c = c;
    items->freq = freq;
    items->list = tail;

    return items;
  }
}

ssize_t handle_error(ssize_t code) {
  if (code < 0) {
    fprintf(stderr, "An error occurred with code %ld\n", code);
    exit(1);
  }
  return code;
}

list_node_t *reverse(list_node_t *list) {
  list_items_t *items;
  list_node_t *new_list = empty();
  while ((items = pop(list)) != NULL) {
    new_list = cons(items->c, items->freq, new_list);
    list = items->list;
    free(items);
  }
  return new_list;
}

int main() {
  FILE *file = fopen(INPUT_FILE_NAME, "r");

  char *buffer = NULL;
  size_t linecapp = 0;
  list_node_t *list = empty();
  while (getline(&buffer, &linecapp, file) > 0) {
    char c;
    int freq;
    sscanf(buffer, "%c%d\n", &c, &freq);
    list = cons(c, freq, list);
  }
  list = reverse(list);
  if (buffer != NULL) {
    free(buffer);
  }

  int counter = 50;
  size_t num_zeros = 0;
  list_items_t *items = pop(list);
  while (items != NULL) {
    char c = items->c;
    int freq = items->freq;
    list_items_t *new_items = pop(items->list);

    free(items);
    int new_counter;

    switch (c) {
    case 'L':
      new_counter = (counter - freq + (freq / 100 + 1) * 100) % 100;
      num_zeros +=
          (freq / 100) +
          (new_counter != 0 && counter != 0 && new_counter > counter ? 1 : 0);
      counter = new_counter;
      break;
    case 'R':
      new_counter = (counter + freq) % 100;
      num_zeros +=
          (freq / 100) +
          (new_counter != 0 && counter != 0 && new_counter < counter ? 1 : 0);
      counter = new_counter;
      break;
    default:
      fprintf(stderr, "received unexpected character %c\n", c);
      exit(1);
    }

    if (counter == 0) {
      num_zeros++;
    }

    items = new_items;
  }

  fclose(file);
  printf("%lu\n", num_zeros);

  return 0;
}
