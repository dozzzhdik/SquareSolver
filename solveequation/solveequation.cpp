#include "solveequation.h"
#include "../smallfunctions/smallfunctions.h"

SolutionsCount_t SolveEquation(EquationInfo_t *EquationInfo)
{
    double a = EquationInfo->coefficients.a;
    double b = EquationInfo->coefficients.b;
    double c = EquationInfo->coefficients.c;
    //double x1 = EquationInfo->x1;

    if (IsZero(a))
    {
        if (IsZero(b))
        {
            if (IsZero(c))
            {
                return INF;
            }
            else
            {
                return ZERO;
            }
        }
        else
        {
            if (IsZero(c))
            {
                EquationInfo->x1 = 0;
                return ONE;
            }
            else
            {
                SolveLinearEquation(EquationInfo);
            }
        }
    }
    else
    {
        if (IsZero(b))
        {
            if (IsZero(c))
            {
                EquationInfo->x1 = 0;
                return ONE;
            }
            else
            {
                SolveSquareEquation(EquationInfo);
            }
        }
        else
        {
            SolveSquareEquation(EquationInfo);
        }
    }
}

SolutionsCount_t SolveLinearEquation(EquationInfo_t *EquationInfo)   // linearsolve function
{
    double b = EquationInfo->coefficients.b;
    double c = EquationInfo->coefficients.c;

    //assert (EquationInfo->x1 != NULL);

    EquationInfo->x1 = -c / b;
    return ONE;
}

SolutionsCount_t SolveSquareEquation(EquationInfo_t *EquationInfo)   // squaresolve function
{
    double a = EquationInfo->coefficients.a;
    double b = EquationInfo->coefficients.b;
    double c = EquationInfo->coefficients.c;

    double d = (b * b) - (4 * a * c);

    if (d < -EPS)
    {
        return ZERO;
    }
    else if (IsZero(d))
    {
        EquationInfo->x1 = EquationInfo->x2 = -b / (2 * a);
        return ONE;
    }
    else
    {
        EquationInfo->x1 = (-b - sqrt(d)) / (2 * a);
        EquationInfo->x2 = (-b + sqrt(d)) / (2 * a);
        return TWO;
    }
}

