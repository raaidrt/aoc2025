#include "input_file_reader.h"
#include <stdio.h>

#define INPUT_FILE "main.txt"
#define ull unsigned long long

ull max(ull a, ull b) { return a > b ? a : b; }

int main() {
  input_file_t file = parse_input_file(INPUT_FILE);
  size_t sum = 0;
  for (size_t i = 0; i < file.num_lines; i++) {
    if (file.line_length[i] == 0) {
      continue;
    }
    size_t n = file.line_length[i];
    ull best = 0;
    ssize_t last_digit = -1;
    for (size_t digit = 0; digit < 12; digit++) {
      ull best_digit = 0;
      for (ssize_t k = last_digit + 1; k < (ssize_t)(n - 12 + digit + 1); k++) {
        ull c = file.lines[i][k] - '0';
        if (best_digit < c) {
          last_digit = k;
        }
        best_digit = max(best_digit, (ull)(file.lines[i][k] - '0'));
      }
      best = best * 10 + best_digit;
    }
    sum += best;
  }
  free_input_file(file);
  printf("%lu\n", sum);
  return 0;
}
