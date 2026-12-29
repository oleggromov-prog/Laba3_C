#include "sorts.h"

void insertion_sort(stack *s) {
    stack sorted_stack;
    create_stack(&sorted_stack);
    double current_value;
    double top_value;

    while (pop(s, &current_value)) {
        while (pop(&sorted_stack, &top_value)) {
            if (top_value > current_value) {
                push(s, top_value);
            } 
            else {
                push(&sorted_stack, top_value);
                break;
            }
        }
        push(&sorted_stack, current_value);
    }

    while (pop(&sorted_stack, &current_value)) {
        push(s, current_value);
    }
}

void merge_sort_stacks(stack *left_stack, stack *right_stack, stack *result_stack) {
    stack temp_stack;
    create_stack(&temp_stack);
    double left_value, right_value, moved_value;
    int has_left_value;
    int has_right_value;

    has_left_value = pop(left_stack, &left_value);
    has_right_value = pop(right_stack, &right_value);
    while (has_left_value && has_right_value) {
        if (left_value <= right_value) {
            push(&temp_stack, left_value);
            has_left_value = pop(left_stack, &left_value);
        } 
        else {
            push(&temp_stack, right_value);
            has_right_value = pop(right_stack, &right_value);
        }
    }

    if (has_left_value) {
        push(&temp_stack, left_value);
        while (pop(left_stack, &left_value)) {
            push(&temp_stack, left_value);
        }
    }

    if (has_right_value) {
        push(&temp_stack, right_value);
        while (pop(right_stack, &right_value)) {
            push(&temp_stack, right_value);
        }
    }

    while (pop(&temp_stack, &moved_value)) {
        push(result_stack, moved_value);
    }
}

void merge_sort(stack *s) {
    double first_value, second_value;

    if (pop(s, &first_value) == 0) {
        return;
    }

    if (pop(s, &second_value) == 0) {
        push(s, first_value);
        return;
    }

    push(s, second_value);
    push(s, first_value);

    stack left_stack;
    create_stack(&left_stack);
    stack right_stack;
    create_stack(&right_stack);
    double temp_value;
    int put_to_left = 1;

    while (pop(s, &temp_value)) {
        if (put_to_left) {
            push(&left_stack, temp_value);
            put_to_left = 0;
        } 
        else {
            push(&right_stack, temp_value);
            put_to_left = 1;
        }
    }

    merge_sort(&left_stack);
    merge_sort(&right_stack);
    merge_sort_stacks(&left_stack, &right_stack, s);
}