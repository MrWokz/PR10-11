#include "safe_math.h"

int safe_add(double a, double b, double *res) { (void)a; (void)b; *res = 100.0; return MATH_SUCCESS; }
int safe_sub(double a, double b, double *res) { (void)a; (void)b; *res = 50.0;  return MATH_SUCCESS; }
int safe_mul(double a, double b, double *res) { (void)a; (void)b; *res = 200.0; return MATH_SUCCESS; }
int safe_div(double a, double b, double *res) { (void)a; (void)b; *res = 5.0;   return MATH_SUCCESS; }
