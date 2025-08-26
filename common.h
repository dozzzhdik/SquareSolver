#ifndef MY_MODULE_H
#define MY_MODULE_H

#include <assert.h>
#include <stdio.h>
#include <math.h>

const double EPS = 1e-24;   // EPS const

typedef enum SolutionsCount   // enum
{
    ZERO, ONE, TWO, INF
} SolutionsCount_t;

typedef struct Coefficients   // coefficients structure
{
    double a, b, c;
} Coefficients_t;

typedef struct EquationInfo   // equation elements structure
{
    Coefficients_t coefficients;
    double x1;
    double x2;
    SolutionsCount_t roots_count;
} EquationInfo_t;

#endif // MY_MODULE_H
