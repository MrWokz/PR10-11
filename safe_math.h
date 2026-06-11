#ifndef SAFE_MATH_H
#define SAFE_MATH_H

#define MATH_SUCCESS 0
#define MATH_DIV_BY_ZERO 1
#define MATH_OVERFLOW 2

int safe_add(double a, double b, double *res);
int safe_sub(double a, double b, double *res);
int safe_mul(double a, double b, double *res);
int safe_div(double a, double b, double *res);

#endif
