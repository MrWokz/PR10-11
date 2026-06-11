#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "stack.h"

int get_precedence(char op);
int is_operator(char c);
int infix_to_postfix(const char *infix, Token *postfix, int *postfix_len);

#endif
