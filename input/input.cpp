#include "input.h"

int InputCoefficients(EquationInfo_t *eq_ptr)   // input function
{
    double a = 0, b = 0, c = 0;
    printf("Square Equation Solver\n\n");
    printf("Enter coefficient a: ");

    while(scanf("%lg", &a) == 0)
    {
        printf("Enter coefficient a: ");
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient a: ");
    }

    printf("Enter coefficient b: ");

    while(scanf("%lg", &b) == 0)
    {
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient b: ");
    }
    printf("Enter coefficient c: ");

    while(scanf("%lg", &c) == 0)
    {
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient c: ");
    }

    printf("\n");
    printf("Your Equation is %lgx^2 + (%lg)x + (%lg) = 0\n\n", a, b, c);

    eq_ptr->coefficients.a = a;
    eq_ptr->coefficients.b = b;
    eq_ptr->coefficients.c = c;

    /*(*eq_ptr).coefficients.a = a;  */

    return 0;
}
