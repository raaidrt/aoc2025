#include "input_file_reader.h"
#include "list.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#define INPUT_FILE "inp.txt"

bool in_bounds(ssize_t row, ssize_t col, ssize_t num_rows, ssize_t num_cols) {
  return 0 <= row && row < num_rows && 0 <= col && col < num_cols;
}

char get_adjacent_rolls(size_t row, size_t col, size_t num_rows,
                        size_t num_cols, char **lines) {
  ssize_t int_row = row;
  ssize_t int_col = col;
  ssize_t int_num_rows = num_rows;
  ssize_t int_num_cols = num_cols;

  char adjacent_rolls = 0;
  for (ssize_t drow = -1; drow <= 1; drow++) {
    for (ssize_t dcol = -1; dcol <= 1; dcol++) {
      if (drow == 0 && dcol == 0)
        continue;
      if (in_bounds(int_row + drow, int_col + dcol, int_num_rows,
                    int_num_cols) &&
          lines[int_row + drow][int_col + dcol] == '@') {
        adjacent_rolls++;
      }
    }
  }
  return adjacent_rolls;
}

bool forklift_liftable(size_t row, size_t col, size_t num_rows, size_t num_cols,
                       char **lines) {
  return get_adjacent_rolls(row, col, num_rows, num_cols, lines) < 4;
}

size_t encode_row_col_pair(size_t row, size_t col, size_t num_cols) {
  return row * num_cols + col;
}

struct row_col_pair {
  size_t row;
  size_t col;
};
typedef struct row_col_pair row_col_pair_t;

row_col_pair_t decode_row_col_pair(size_t encoding, size_t num_cols) {
  row_col_pair_t pair;
  pair.row = encoding / num_cols;
  pair.col = encoding % num_cols;
  return pair;
}

void do_nothing(void *ptr) { (void)ptr; }

list_node_t *remove_roll_and_add_new_liftable_nodes(row_col_pair_t pair,
                                                    list_node_t *list,
                                                    char **lines,
                                                    size_t num_rows,
                                                    size_t num_cols) {
  ssize_t int_row = pair.row;
  ssize_t int_col = pair.col;
  ssize_t int_num_rows = num_rows;
  ssize_t int_num_cols = num_cols;
  list_node_t *new_list = list;

  lines[int_row][int_col] = '.';

  for (ssize_t drow = -1; drow <= 1; drow++) {
    for (ssize_t dcol = -1; dcol <= 1; dcol++) {
      if (drow == 0 && dcol == 0)
        continue;
      if (in_bounds(int_row + drow, int_col + dcol, int_num_rows,
                    int_num_cols) &&
          lines[int_row + drow][int_col + dcol] == '@') {
        if (forklift_liftable(int_row + drow, int_col + dcol, num_rows,
                              num_cols, lines)) {
          new_list = list_cons((void *)encode_row_col_pair(
                                   int_row + drow, int_col + dcol, num_cols),
                               new_list);
        }
      }
    }
  }
  return new_list;
}

int main() {
  input_file_t file = parse_input_file(INPUT_FILE);
  size_t num_rows;
  if (file.line_length[file.num_lines - 1] == 0) {
    num_rows = file.num_lines - 1;
  } else {
    num_rows = file.num_lines;
  }

  size_t num_cols = file.line_length[0];
  for (size_t row = 1; row < num_rows; row++) {
    assert(num_cols == file.line_length[row]);
  }

  list_node_t *list = list_empty();
  for (size_t row = 0; row < num_rows; row++) {
    for (size_t col = 0; col < num_cols; col++) {
      if (forklift_liftable(row, col, num_rows, num_cols, file.lines) &&
          file.lines[row][col] == '@') {
        list = list_cons((void *)encode_row_col_pair(row, col, num_cols), list);
      }
    }
  }

  size_t can_be_removed = 0;
  while (list_size(list) > 0) {
    void *pair_ptr;
    list_node_t *new_list;
    list_pop(list, &pair_ptr, &new_list);
    list = new_list;
    row_col_pair_t pair = decode_row_col_pair((size_t)pair_ptr, num_cols);
    if (file.lines[pair.row][pair.col] == '@')
      can_be_removed++;
    list = remove_roll_and_add_new_liftable_nodes(pair, list, file.lines,
                                                  num_rows, num_cols);
  }

  printf("%lu\n", can_be_removed);

  list_free(list, &do_nothing);
  free_input_file(file);

  return 0;
}
