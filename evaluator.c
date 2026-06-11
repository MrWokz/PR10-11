#include "evaluator.h"
#include "safe_math.h"

int evaluate_postfix(const Token *postfix, int len, double *result) {
    Stack s;
    stack_init(&s);

    for (int i = 0; i < len; i++) {
        Token cur = postfix[i];
        if (cur.type == TOKEN_NUMBER) {
            stack_push(&s, cur);
        } else if (cur.type == TOKEN_OPERATOR) {
            Token op2, op1;
            if (!stack_pop(&s, &op2) || !stack_pop(&s, &op1)) return 0;

            double calc_res = 0;
            int math_status = 0;

            switch (cur.op) {
                case '+': math_status = safe_add(op1.value, op2.value, &calc_res); break;
                case '-': math_status = safe_sub(op1.value, op2.value, &calc_res); break;
                case '*': math_status = safe_mul(op1.value, op2.value, &calc_res); break;
                case '/': math_status = safe_div(op1.value, op2.value, &calc_res); break;
                default: return 0;
            }

            if (math_status != MATH_SUCCESS) return 0;

            Token res_token;
            res_token.type = TOKEN_NUMBER;
            res_token.value = calc_res;
            stack_push(&s, res_token);
        }
    }

    if (stack_size(&s) != 1) return 0;
    Token t;
    stack_pop(&s, &t);
    *result = t.value;
    return 1;
}
