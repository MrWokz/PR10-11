#include "stack.h"

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_push(Stack *s, Token t) {
    if (s->top >= STACK_MAX - 1) return 0;
    s->data[++(s->top)] = t;
    return 1;
}

int stack_pop(Stack *s, Token *t) {
    if (s->top < 0) return 0;
    *t = s->data[(s->top)--];
    return 1;
}

int stack_peek(Stack *s, Token *t) {
    if (s->top < 0) return 0;
    *t = s->data[s->top];
    return 1;
}

int stack_size(Stack *s) {
    return s->top + 1;
}
