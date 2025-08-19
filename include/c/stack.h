#ifndef FASTGRAPH_STACK_H
#define FASTGRAPH_STACK_H

typedef struct Stack {
    int* backing;
    int top_index;
    int capacity;
} Stack;

Stack* mk_stack(int capacity);

int top(Stack* s);
int* top_ref(Stack* s);
int top_n(Stack *s, int n);
int* top_n_ref(Stack *s, int n);

int pop(Stack* s);
void pop_n(Stack* s, int n);
void unpop(Stack* s);

void push(Stack* s, int i);

int is_empty(Stack* s);

int stack_size(Stack* s);

void clear_stack(Stack* s);

void free_stack(Stack* s);

#endif