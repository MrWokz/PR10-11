#include "test_framework.h"
#include "parser.h"
#include "evaluator.h"

int test_integ_full_cycle() {
    Token postfix[STACK_MAX];
    int len;
    double res;
    ASSERT_TRUE(infix_to_postfix("(10 + 5) * 2 - 6 / 2", postfix, &len));
    ASSERT_TRUE(evaluate_postfix(postfix, len, &res));
    ASSERT_EQ_DOUBLE(27.0, res, 1e-9);
    return 1;
}

int test_integ_div_zero() {
    Token postfix[STACK_MAX];
    int len;
    double res;
    ASSERT_TRUE(infix_to_postfix("10 / (5 - 5)", postfix, &len));
    ASSERT_FALSE(evaluate_postfix(postfix, len, &res));
    return 1;
}

int test_integ_bad_syntax() {
    Token postfix[STACK_MAX];
    int len;
    ASSERT_FALSE(infix_to_postfix("10 ++ 5", postfix, &len));
    return 1;
}

int main(void) {
    printf("\n--- ІНТЕГРАЦІЙНІ ТЕСТИ ---\n");
    RUN_TEST(test_integ_full_cycle);
    RUN_TEST(test_integ_div_zero);
    RUN_TEST(test_integ_bad_syntax);
    PRINT_TEST_SUMMARY();
    return tests_failed;
}
