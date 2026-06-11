#include "lexer.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

void lexer_init(Lexer *l, const char *src) {
    l->src = src;
    l->pos = 0;
}

int lexer_next_token(Lexer *l, Token *t) {
    while (l->src[l->pos] != '\0' && isspace((unsigned char)l->src[l->pos])) {
        l->pos++;
    }

    if (l->src[l->pos] == '\0') {
        t->type = TOKEN_EOF;
        return 1;
    }

    char c = l->src[l->pos];

    if (c == '+' || c == '-' || c == '*' || c == '/') {
        t->type = TOKEN_OPERATOR;
        t->op = c;
        l->pos++;
        return 1;
    }

    if (c == '(') {
        t->type = TOKEN_LPAREN;
        t->op = c;
        l->pos++;
        return 1;
    }

    if (c == ')') {
        t->type = TOKEN_RPAREN;
        t->op = c;
        l->pos++;
        return 1;
    }

    if (isdigit((unsigned char)c) || c == '.') {
        char *endptr;
        t->value = strtod(&l->src[l->pos], &endptr);
        t->type = TOKEN_NUMBER;
        l->pos = endptr - l->src;
        return 1;
    }

    t->type = TOKEN_ERROR;
    l->pos++;
    return 0;
}

int lexer_peek_token(Lexer *l, Token *t) {
    int saved_pos = l->pos;
    int res = lexer_next_token(l, t);
    l->pos = saved_pos;
    return res;
}

int lexer_validate_chars(const char *src) {
    if (!src || strlen(src) == 0) return 0;
    for (int i = 0; src[i] != '\0'; i++) {
        char c = src[i];
        if (!isdigit((unsigned char)c) && !isspace((unsigned char)c) &&
            c != '+' && c != '-' && c != '*' && c != '/' && c != '(' && c != ')' && c != '.') {
            return 0;
        }
    }
    return 1;
}
