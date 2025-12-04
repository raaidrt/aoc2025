#ifndef _INPUT_FILE_READER_H
#define _INPUT_FILE_READER_H

#include <stdlib.h>

struct input_file {
  size_t num_lines;
  char **lines;
  size_t *line_length;
};
typedef struct input_file input_file_t;

/**
 * free_input_file takes in a the input file representation
 * and frees the internal heap-allocated data structures.
 *
 * @param file is the input file representation to free
 */
void free_input_file(input_file_t file);

/**
 * parse_input_file takes in an input file path and parses the lines
 * into our internal data structure input_file_t
 * 
 * @param input_file_path is the input file location
 */
input_file_t parse_input_file(char *restrict input_file_path);

#endif
