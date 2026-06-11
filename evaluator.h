#ifndef EVALUATOR_H
#define EVALUATOR_H

#include "stack.h"

int evaluate_postfix(const Token *postfix, int len, double *result);

#endif
