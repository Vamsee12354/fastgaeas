#include "c/stack.h"
#include <stdlib.h>

Stack* mk_stack(int capacity) {
    Stack* s = malloc(sizeof(Stack));

    s->backing = malloc(sizeof(int) * capacity);
    s->top_index = -1;
    s->capacity = capacity;

    return s;
}

int top(Stack* s) {
    return s->backing[s->top_index];
}
int* top_ref(Stack* s) {
    return s->backing + s->top_index;
}
int top_n(Stack* s, int n) {
    return s->backing[s->top_index - n];
}

int* top_n_ref(Stack* s, int n) {
    return s->backing + (s->top_index - n);
}

int pop(Stack* s) {
    return s->backing[s->top_index--];
}
void pop_n(Stack* s, int n) {
    s->top_index -= n;
}
void unpop(Stack* s) {
    s->top_index++;
}

void push(Stack* s, int i) {
    s->backing[++(s->top_index)] = i;
}

int is_empty(Stack* s) {
    return s->top_index == -1;
}

int stack_size(Stack* s) {
    return s->top_index + 1;
}

void clear_stack(Stack* s) {
    s->top_index = -1;
}

void free_stack(Stack* s) {
    free(s->backing);
    s->backing = 0;
}