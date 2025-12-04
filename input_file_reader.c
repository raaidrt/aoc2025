#include "input_file_reader.h"

void free_input_file(input_file_t file) {
  for (size_t i = 0; i < file.num_lines; i++) {
    free(file.lines[i]);
  }
  free((void *) file.lines);
}

input_file_t parse_input_file(char *restrict input_file_path) {
  
}




