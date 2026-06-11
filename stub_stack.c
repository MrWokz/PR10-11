// stub_stack.c
#include "stack.h"

void stack_init(Stack *s) { (void)s; }
int stack_push(Stack *s, Token t) { (void)s; (void)t; return 1; }

// Повертаємо 0, щоб розірвати будь-які внутрішні цикли while у парсері та обчислювачі
int stack_pop(Stack *s, Token *t) { (void)s; (void)t; return 0; }
int stack_peek(Stack *s, Token *t) { (void)s; (void)t; return 0; }
int stack_size(Stack *s) { (void)s; return 0; }