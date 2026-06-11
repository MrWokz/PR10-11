#include "test_framework.h"
#include "lexer.h"
#include "parser.h"

int test_lexer_normal() {
    Lexer l;
    lexer_init(&l, "12.5 + 3");
    Token t;
    lexer_next_token(&l, &t); ASSERT_EQ_INT(TOKEN_NUMBER, t.type); ASSERT_EQ_DOUBLE(12.5, t.value, 1e-9);
    lexer_next_token(&l, &t); ASSERT_EQ_INT(TOKEN_OPERATOR, t.type); ASSERT_EQ_INT('+', t.op);
    return 1;
}

int test_lexer_invalid() {
    ASSERT_FALSE(lexer_validate_chars("12 + a"));
    return 1;
}

int test_parser_simple() {
    Token postfix[STACK_MAX];
    int len;
    ASSERT_TRUE(infix_to_postfix("2*3+4", postfix, &len));
    ASSERT_EQ_INT(5, len);
    return 1;
}

int test_parser_unbalanced() {
    Token postfix[STACK_MAX];
    int len;
    ASSERT_FALSE(infix_to_postfix("((1+2)", postfix, &len));
    return 1;
}

int main(void) {
    printf("\n--- МОДУЛЬНІ ТЕСТИ РІВНЯ 1 ---\n");
    RUN_TEST(test_lexer_normal);
    RUN_TEST(test_lexer_invalid);
    RUN_TEST(test_parser_simple);
    RUN_TEST(test_parser_unbalanced);
    PRINT_TEST_SUMMARY();
    return tests_failed;
}
