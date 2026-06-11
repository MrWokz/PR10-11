#ifndef STACK_H
#define STACK_H

#define STACK_MAX 100

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_EOF,
    TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType type;
    double value;
    char op;
} Token;

typedef struct {
    Token data[STACK_MAX];
    int top;
} Stack;

void stack_init(Stack *s);
int stack_push(Stack *s, Token t);
int stack_pop(Stack *s, Token *t);
int stack_peek(Stack *s, Token *t);
int stack_size(Stack *s);

#endif
