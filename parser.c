#include "parser.h"

int get_precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

int infix_to_postfix(const char *infix, Token *postfix, int *postfix_len) {
    Lexer l;
    lexer_init(&l, infix);
    
    Stack op_stack;
    stack_init(&op_stack);
    
    Token t;
    int out_idx = 0;
    TokenType last_type = TOKEN_EOF; // Відстежуємо тип попереднього токена

    if (!lexer_validate_chars(infix)) return 0;

    while (lexer_next_token(&l, &t) && t.type != TOKEN_EOF) {
        if (t.type == TOKEN_ERROR) return 0;

        // ЗАХИСТ: Якщо йде два оператори підряд (наприклад, ++ або *+) — це синтаксична помилка
        if (t.type == TOKEN_OPERATOR && last_type == TOKEN_OPERATOR) {
            return 0;
        }

        if (t.type == TOKEN_NUMBER) {
            postfix[out_idx++] = t;
        } else if (t.type == TOKEN_LPAREN) {
            stack_push(&op_stack, t);
        } else if (t.type == TOKEN_RPAREN) {
            Token top_token;
            int found_lparen = 0;
            while (stack_pop(&op_stack, &top_token)) {
                if (top_token.type == TOKEN_LPAREN) {
                    found_lparen = 1;
                    break;
                }
                postfix[out_idx++] = top_token;
            }
            if (!found_lparen) return 0;
        } else if (t.type == TOKEN_OPERATOR) {
            Token top_token;
            while (stack_peek(&op_stack, &top_token) && top_token.type == TOKEN_OPERATOR &&
                   get_precedence(top_token.op) >= get_precedence(t.op)) {
                stack_pop(&op_stack, &top_token);
                postfix[out_idx++] = top_token;
            }
            stack_push(&op_stack, t);
        }
        last_type = t.type; // Запам'ятовуємо тип для наступного кроку
    }

    Token top_token;
    while (stack_pop(&op_stack, &top_token)) {
        if (top_token.type == TOKEN_LPAREN) return 0;
        postfix[out_idx++] = top_token;
    }

    *postfix_len = out_idx;
    return 1;
}