#include "input_file_reader.h"
#include "list.h"
#include <stdio.h>
#include <string.h>

#define INPUT_FILE "main.txt"

struct range {
  ssize_t min;
  ssize_t max;
  bool deleted;
};
typedef struct range range_t;

#define ull unsigned long long

size_t max(size_t a, size_t b) { return a < b ? b : a; }

bool coalesce_ranges(range_t candidate, range_t other, range_t *new_range) {
  range_t lt;
  range_t gt;
  if (candidate.min < other.min ||
      (candidate.min == other.min && candidate.max < other.max)) {
    lt = candidate;
    gt = other;
  } else {
    lt = other;
    gt = candidate;
  }
  if (lt.max >= gt.min) {
    new_range->min = lt.min;
    new_range->max = max(lt.max, gt.max);
    return true;
  } else {
    return false;
  }
}

void coalesce(list_node_t *ranges, list_node_t **tried,
              list_node_t **new_ranges) {
  *new_ranges = ranges;

  range_t *candidate;
  {
    list_node_t *new_new_ranges;
    list_pop(ranges, (void **)&candidate, &new_new_ranges);
    *new_ranges = new_new_ranges;
    if (candidate->deleted) {
      free(candidate);
      return;
    }
  }

  range_t candidate_value = *candidate;
  // printf("considering range <%lu, %lu>\n", candidate->min, candidate->max);

  ssize_t old_min;
  ssize_t old_max;
LOOP_BACK:
  old_min = candidate_value.min;
  old_max = candidate_value.max;
  for (list_node_t *other = *new_ranges; list_size(other) > 0;
       other = other->next) {
    range_t *range = other->element;
    if (range->deleted) {
      continue;
    }
    range_t other_value = *(range_t *)(other->element);
    range_t new_candidate_value;
    if (coalesce_ranges(candidate_value, other_value, &new_candidate_value)) {
      range->deleted = true;
      candidate_value = new_candidate_value;
    }
  }

  if (!(candidate_value.min == old_min && candidate_value.max == old_max)) {
    goto LOOP_BACK;
  }

  *candidate = candidate_value;
  // printf("final range <%lu, %lu>\n", candidate->min, candidate->max);
  *tried = list_cons(candidate, *tried);
}

ull sum_ranges(list_node_t *ranges) {
  ull sum = 0;
  for (list_node_t *node = ranges; list_size(node) > 0; node = node->next) {
    range_t *range = node->element;
    sum += range->max - range->min + 1;
  }
  return sum;
}

void pretty_print_ranges(list_node_t *ranges) {
  for (list_node_t *node = ranges; list_size(node) > 0; node = node->next) {
    range_t *range = node->element;
    printf("<min = %lu, max = %lu, deleted = %s>, ", range->min, range->max,
           range->deleted ? "true" : "false");
  }
  printf(".\n");
}

bool range_contains(range_t smaller, range_t bigger) {
  return bigger.min <= smaller.min && smaller.max <= bigger.max;
}

int main() {
  input_file_t file = parse_input_file(INPUT_FILE);
  size_t index = 0;
  list_node_t *ranges = list_empty();
  while (file.line_length[index] > 0 &&
         strchr(file.lines[index], '-') != NULL) {
    range_t *range = malloc(sizeof(range_t));
    range->deleted = false;
    sscanf(file.lines[index], "%ld-%ld", &range->min, &range->max);
    ranges = list_cons(range, ranges);
    index++;
  }

  index = 0;
  list_node_t *ranges_copy = list_empty();
  while (file.line_length[index] > 0 &&
         strchr(file.lines[index], '-') != NULL) {
    range_t *range = malloc(sizeof(range_t));
    range->deleted = false;
    sscanf(file.lines[index], "%ld-%ld", &range->min, &range->max);
    ranges_copy = list_cons(range, ranges_copy);
    index++;
  }

  list_node_t *tried = list_empty();
  list_node_t *new_ranges;
  while (list_size(ranges) > 0) {
    coalesce(ranges, &tried, &new_ranges);
    ranges = new_ranges;
  }

  ull added_ranges = sum_ranges(ranges) + sum_ranges(tried);

  printf("added ranges = %llu\n", added_ranges);

  for (list_node_t *node = ranges_copy; list_size(node) > 0;
       node = node->next) {
    bool any_contains = false;
    range_t *smaller = node->element;
    for (list_node_t *bigger_node = tried; list_size(bigger_node) > 0;
         bigger_node = bigger_node->next) {
      range_t *bigger = bigger_node->element;
      any_contains = any_contains || range_contains(*smaller, *bigger);
    }
    if (!any_contains) {
      fprintf(stderr, "range <%lu, %lu> is not contained\n", smaller->min,
              smaller->max);
    }
  }

  list_free(ranges, &free);
  list_free(ranges_copy, &free);
  list_free(tried, &free);
  free_input_file(file);
  return 0;
}
