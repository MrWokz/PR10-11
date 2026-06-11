#ifndef LEXER_H
#define LEXER_H

#include "stack.h"

typedef struct {
    const char *src;
    int pos;
} Lexer;

void lexer_init(Lexer *l, const char *src);
int lexer_next_token(Lexer *l, Token *t);
int lexer_peek_token(Lexer *l, Token *t);
int lexer_validate_chars(const char *src);

#endif
