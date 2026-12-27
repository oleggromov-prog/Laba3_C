#include "file.h"
#include <stdio.h>
#include <string.h>

int write_lines_in_file(char* file_name, stack* orig_stack, stack* sorted_stack) {
    stack temp_s;
    create_stack(&temp_s);
    double value;

    FILE* f;
    f = fopen(file_name, "w");

    if (f == NULL) {
        return 0;
    }

    
    while (pop(orig_stack, &value)) {
        fprintf(f, "%g ", value);
        push(&temp_s, value);
    }

    while (pop(&temp_s, &value)) {
        push(orig_stack, value);
    }

    
    fputs("\n", f);

    create_stack(&temp_s);
    while (pop(sorted_stack, &value)) {
        fprintf(f, "%g ", value);
        push(&temp_s, value);
    }

    while (pop(&temp_s, &value)) {
        push(sorted_stack, value);
    }


    fputs("\n", f);

    fclose(f);
    return 1;
}

int print_line_from_file(char* file_name, FILE* output_stream) {
    FILE* f = fopen(file_name, "r");
    if (f == NULL) {
        return 0;
    }

    char buffer[BUFSIZ];
    while (fgets(buffer, sizeof(buffer), f)) {
        if (strchr(buffer, 0x1A) != NULL) {
            fclose(f);
            return 0;
        }
        fputs(buffer, output_stream);
    }

    fclose(f);
    return 1;
}

int load_stack_from_file(char* file_name, stack* s) {
    FILE* f = fopen(file_name, "r");
    if (f == NULL) {
        return -1;
    }

    int count = 0;
    double value;

    while (fscanf(f, "%lf", &value) == 1) {
        push(s, value);
        count++;
    }

    fclose(f);
    return count;
}