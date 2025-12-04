#include "input_file_reader.h"
#include "list.h"
#include <stdio.h>
#include <string.h>

void free_input_file(input_file_t file) {
  for (size_t i = 0; i < file.num_lines; i++) {
    free(file.lines[i]);
  }
  free((void *)file.lines);
  free((void *)file.line_length);  
}

struct element_line {
  char *line;
  size_t line_length;
};
typedef struct element_line element_line_t;

input_file_t parse_input_file(char *restrict input_file_path) {
  FILE *file = fopen(input_file_path, "r");

  char *buffer = NULL;
  size_t linecapp = 0;
  list_node_t *list = list_empty();
  ssize_t nchars;
  while ((nchars = getline(&buffer, &linecapp, file)) > 0) {
    size_t until = nchars;
    if (buffer[nchars - 1] == '\n') {
      until--;
    }
    char *line_contents = calloc(until + 1, sizeof(char));
    memcpy(line_contents, buffer, until);
    element_line_t *line = malloc(sizeof(element_line_t));
    line->line = line_contents;
    line->line_length = until;
    list = list_cons(line, list);
  }
  fclose(file);
  free(buffer);
  list = list_reverse(list);

  input_file_t f;
  f.lines = (char **)calloc(list_size(list), sizeof(char *));
  f.num_lines = list_size(list);
  f.line_length = calloc(list_size(list), sizeof(size_t));

  void *element;
  list_node_t *popped_list;
  size_t i = 0;  
  while (list_pop(list, &element, &popped_list) != LIST_EMPTY) {
    list = popped_list;
    element_line_t *element_line = element;
    size_t line_length = element_line->line_length;
    char *line = element_line->line;
    free(element_line);
    f.line_length[i] = line_length;
    f.lines[i] = line;
    i++;
  }
  return f;
}
