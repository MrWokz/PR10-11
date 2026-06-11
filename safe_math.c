#include "safe_math.h"
#include <float.h>
#include <math.h>

int safe_add(double a, double b, double *res) {
    *res = a + b;
    if (isinf(*res)) return MATH_OVERFLOW;
    return MATH_SUCCESS;
}

int safe_sub(double a, double b, double *res) {
    *res = a - b;
    if (isinf(*res)) return MATH_OVERFLOW;
    return MATH_SUCCESS;
}

int safe_mul(double a, double b, double *res) {
    *res = a * b;
    if (isinf(*res)) return MATH_OVERFLOW;
    return MATH_SUCCESS;
}

int safe_div(double a, double b, double *res) {
    if (fabs(b) < 1e-9) {
        *res = 0.0;
        return MATH_DIV_BY_ZERO;
    }
    *res = a / b;
    if (isinf(*res)) return MATH_OVERFLOW;
    return MATH_SUCCESS;
}
