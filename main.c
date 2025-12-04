#include "input_file_reader.h"
#include "list.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILE_PATH "main.txt"

struct range {
  size_t min;
  size_t max;
};
typedef struct range range_t;

range_t parse_range(char *str) {
  range_t range;
  sscanf(str, "%lu-%lu", &range.min, &range.max);
  return range;
}

bool is_invalid(size_t num) {
  if (num < 100) {
    return false;
  }

  size_t pattern = num % 100;
  if (pattern < 10) {
    return false;
  }
  while (num > 0) {
    if (num % 100 != pattern) {
      return false;
    }
  }
  return true;
}

size_t num_digits(size_t num) {
  size_t result = 0;
  while (num > 0) {
    result++;
    num /= 10;
  }
  return result;
}

size_t pow_size_t(size_t a, size_t b) {
  assert(b >= 0);
  if (b == 0) {
    return 1;
  }
  return a * pow_size_t(a, b - 1);
}

size_t rep(size_t pattern, size_t rep_factor) {
  size_t pattern_num_digits = num_digits(pattern);
  size_t result = 0;
  while (rep_factor--) {
    result = result * pow_size_t(10, pattern_num_digits) + pattern;
  }
  return result;
}

bool size_t_eq(void *a, void *b) { return *((size_t *)a) == *((size_t *)b); }

int main() {
  input_file_t input = parse_input_file(INPUT_FILE_PATH);

  size_t sum = 0;
  for (size_t i = 0; i < input.num_lines; i++) {
    char *line = input.lines[i];
    if (input.line_length[i] == 0) {
      continue;
    }
    char *token;
    char *str;
    char *to_free;
    to_free = str = strdup(line);
    assert(str != NULL);

    list_node_t *seen = list_empty();

    while ((token = strsep(&str, ",")) != NULL) {
      range_t range = parse_range(token);
      printf("parsed range %lu - %lu\n", range.min, range.max);
      size_t min_num_digits = num_digits(range.min);
      size_t max_num_digits = num_digits(range.max);
      for (size_t rep_factor = 2; rep_factor <= max_num_digits; rep_factor++) {
        for (size_t num_digits =
                 min_num_digits / rep_factor + !!(min_num_digits % rep_factor);
             num_digits <= max_num_digits / rep_factor; num_digits++) {
          printf("range = [%lu, %lu], trying num_digits = %lu and rep_factor = "
                 "%lu\n",
                 range.min, range.max, num_digits, rep_factor);
          bool broken = false;
          for (size_t pattern = pow_size_t(10, num_digits - 1);
               pattern <= pow_size_t(10, num_digits) - 1; pattern++) {
            size_t trial = rep(pattern, rep_factor);
            if (range.max < trial) {
              broken = true;
              break;
            }
            if (range.min <= trial &&
                !list_contains(seen, &trial, &size_t_eq)) {
              printf("range.min = %lu, range.max = %lu, trial is %lu\n",
                     range.min, range.max, trial);
              size_t *elem = malloc(sizeof(size_t));
              *elem = trial;
              seen = list_cons(elem, seen);
              sum += trial;
            }
          }
          if (broken) {
            break;
          }
        }
      }
    }
    list_free(seen, &free);

    free(to_free);
  }
  printf("sum is %lu\n", sum);

  free_input_file(input);

  return 0;
}
