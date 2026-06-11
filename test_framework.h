#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>

static int tests_run = 0;
static int tests_failed = 0;

#define RUN_TEST(test) do { \
    printf("Запуск %s... ", #test); \
    tests_run++; \
    if (test()) { \
        printf("\033[0;32mУСПІХ\033[0m\n"); \
    } else { \
        printf("\033[0;31mПОМИЛКА\033[0m\n"); \
        tests_failed++; \
    } \
} while (0)

#define ASSERT_TRUE(expr) do { if (!(expr)) return 0; } while (0)
#define ASSERT_FALSE(expr) do { if ((expr)) return 0; } while (0)
#define ASSERT_EQ_INT(expected, actual) do { if ((expected) != (actual)) return 0; } while (0)
#define ASSERT_EQ_DOUBLE(expected, actual, eps) do { if (((expected) - (actual) > (eps)) || ((actual) - (expected) > (eps))) return 0; } while (0)

#define PRINT_TEST_SUMMARY() do { \
    printf("\n=== ЗВЕДЕНА СТАТИСТИКА ===\n"); \
    printf("Запущено тестів: %d\n", tests_run); \
    printf("Успішно:         %d\n", tests_run - tests_failed); \
    printf("Провалено:       %d\n", tests_failed); \
    if (tests_failed == 0) { \
        printf("\033[0;32mУСІ ТЕСТИ ПРОЙДЕНО УСПІШНО!\033[0m\n"); \
    } else { \
        printf("\033[0;31mЄ ПРОВАЛЕНІ ТЕСТИ.\033[0m\n"); \
    } \
} while (0)

#endif
