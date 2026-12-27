#ifndef file_h
#define file_h

#include "stack.h"
#include <stdio.h>

int write_lines_in_file(char* file_name, stack* orig_stack, stack* sorted_stack);
int print_line_from_file(char* file_name, FILE* output_stream);
int load_stack_from_file(char* file_name, stack* s);

#endif