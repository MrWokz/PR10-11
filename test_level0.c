#include "test_framework.h"
#include "safe_math.h"
#include "stack.h"

int test_math_add() {
    double res;
    ASSERT_EQ_INT(MATH_SUCCESS, safe_add(5.5, 4.5, &res));
    ASSERT_EQ_DOUBLE(10.0, res, 1e-9);
    return 1;
}

int test_math_div_by_zero() {
    double res;
    ASSERT_EQ_INT(MATH_DIV_BY_ZERO, safe_div(10.0, 0.0, &res));
    return 1;
}

int test_stack_push_pop() {
    Stack s;
    stack_init(&s);
    Token t = {TOKEN_NUMBER, 42.0, 0};
    ASSERT_TRUE(stack_push(&s, t));
    ASSERT_EQ_INT(1, stack_size(&s));
    
    Token popped;
    ASSERT_TRUE(stack_pop(&s, &popped));
    ASSERT_EQ_DOUBLE(42.0, popped.value, 1e-9);
    ASSERT_EQ_INT(0, stack_size(&s));
    return 1;
}

int test_stack_underflow() {
    Stack s;
    stack_init(&s);
    Token t;
    ASSERT_FALSE(stack_pop(&s, &t));
    return 1;
}

int test_stack_overflow() {
    Stack s;
    stack_init(&s);
    Token t = {TOKEN_NUMBER, 1.0, 0};
    for (int i = 0; i < STACK_MAX; i++) {
        stack_push(&s, t);
    }
    ASSERT_FALSE(stack_push(&s, t));
    return 1;
}

int main(void) {
    printf("--- МОДУЛЬНІ ТЕСТИ РІВНЯ 0 ---\n");
    RUN_TEST(test_math_add);
    RUN_TEST(test_math_div_by_zero);
    RUN_TEST(test_stack_push_pop);
    RUN_TEST(test_stack_underflow);
    RUN_TEST(test_stack_overflow);
    PRINT_TEST_SUMMARY();
    return tests_failed;
}
