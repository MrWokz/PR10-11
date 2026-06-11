#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "evaluator.h"

int main(void) {
    char expr[256];
    printf("=== Інтерактивний калькулятор виразів ===\n");
    printf("Введіть математичний вираз (або 'exit' для виходу):\n");

    while (1) {
        printf("> ");
        if (!fgets(expr, sizeof(expr), stdin)) break;
        
        if (expr[0] == '\n') continue;
        if (strncmp(expr, "exit", 4) == 0) break;

        Token postfix[STACK_MAX];
        int len = 0;
        double result = 0.0;

        if (infix_to_postfix(expr, postfix, &len)) {
            if (evaluate_postfix(postfix, len, &result)) {
                printf("Результат: %.4f\n", result);
            } else {
                printf("Помилка обчислення (ділення на 0 або переповнення).\n");
            }
        } else {
            printf("Синтаксична помилка виразу (некоректні символи/дужки).\n");
        }
    }
    return 0;
}
