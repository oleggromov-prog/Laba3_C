#ifndef stack_h
#define stack_h

typedef struct node{
    double data;
    struct node* next;
} node;

typedef struct {
    node* top;
} stack;

void create_stack(stack *s);
void push(stack *s, double value);
int pop(stack *s, double *value);
void clean_stack(stack *s);
void copy_stack(stack *s, stack* new_s);

#endif