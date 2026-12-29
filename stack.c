#include "stack.h"
#include <stdlib.h>

void create_stack(stack *s) {
    s->top = NULL;
}

void push(stack *s, double value) {
    node *new_node = (node*)malloc(sizeof(node));

    if (new_node == NULL) {
        return;
    }

    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
}

int pop(stack *s, double *value) {
    if (s->top == NULL) {
        return 0;
    }

    node *n = s->top;
    if (value != NULL) {
        *value = n->data;
    }
    s->top = n->next;
    free(n);
    return 1;
}

void clean_stack(stack *s) {
    double trash;
    while(pop(s, &trash));
}

void copy_stack(stack *s, stack *copied_s) {
    stack temp_s;
    create_stack(&temp_s);
    double value;

    while (pop(s, &value)) {
        push(&temp_s, value);
    }
    
    while (pop(&temp_s, &value)) {
        push(s, value);
        push(copied_s, value);
    }
}