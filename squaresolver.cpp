#include <assert.h>                                                                // important libriries
#include <stdio.h>                                                                 // libriries
#include <math.h>

typedef enum SolutionsCount                                                        // enum
{
    ZERO, ONE, TWO, INF
} SolutionsCount_t;

const double EPS = 1e-24;                                                          // EPS const

SolutionsCount_t SolveEquation (double a, double b, double c, double* x1, double* x2);          // functions

SolutionsCount_t SolveSquareEquation (double a, double b, double c, double* x1, double* x2);

SolutionsCount_t SolveLinearEquation (double b, double c, double* x1);

int OutputAnswer (double x1, double x2, SolutionsCount_t Roots);

void DeleteWrongSymbols ();

int IsZero (double a);

double InputCoefficients (double* a, double* b, double* c);

int OneTest2R (double a, double b, double c, double x1ref, double x2ref, SolutionsCount_t Rootsref);

int OneTest1R (double a, double b, double c, double x1ref, SolutionsCount_t Rootsref);

int OneTestZR (double a, double b, double c, SolutionsCount_t Rootsref);

int OneTestIR (double a, double b, double c, SolutionsCount_t Rootsref);

int RunTests();

int main()
{
    double a = 0, b = 0, c = 0;

    InputCoefficients(&a, &b, &c);                                                 // input coefficients

    double x1 = 0, x2 = 0;

    //printf("a = %lg, b = %lg, c = %lg\n\n", a, b, c);

    SolutionsCount_t Roots = SolveEquation(a, b, c, &x1, &x2);                     // output answer
    OutputAnswer (x1, x2, Roots);

    //printf("\n\na = %lg, b = %lg, c = %lg", a, b, c);

    RunTests();

    return 0;
}

SolutionsCount_t SolveEquation(double a, double b, double c, double* x1, double* x2)            // solve function
{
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
                *x1 = 0;
                return ONE;
            }
            else
            {
                SolveLinearEquation(b, c, x1);
            }
        }
    }
    else
    {
        if (IsZero(b))
        {
            if (IsZero(c))
            {
                *x1 = 0;
                return ONE;
            }
            else
            {
                SolveSquareEquation(a, b, c, x1, x2);
            }
        }
        else
        {
            SolveSquareEquation(a, b, c, x1, x2);
        }
    }
}

SolutionsCount_t SolveLinearEquation(double b, double c, double* x1)                            // linearsolve function
{
    assert (x1 != NULL);

    *x1 = -c / b;
    return ONE;
}

SolutionsCount_t SolveSquareEquation(double a, double b, double c, double* x1, double* x2)      // squaresolve function
{
    double d = (b * b) - (4 * a * c);
    if (d < EPS)
    {
        return ZERO;
    }
    else if (IsZero(d))
    {
        *x1 = *x2 = -b / (2 * a);
        return ONE;
    }
    else
    {
        *x1 = (-b - sqrt(d)) / (2 * a);
        *x2 = (-b + sqrt(d)) / (2 * a);
        return TWO;
    }
}

int OutputAnswer(double x1, double x2, SolutionsCount_t Roots)                                  // output function
{
    switch (Roots)
    {
        case ONE:
            printf("x1 = %lg\n", x1);
            break;
        case TWO:
            printf("x1 = %lg\nx2 = %lg\n", x1, x2);
            break;
        case ZERO:
            printf("Zero Roots\n");
            break;
        case INF:
            printf("Infinity Roots\n");
            break;
    }

    return 0;
}

double InputCoefficients(double* a, double* b, double* c)                                       // input function
{
    printf("Square Equation Solver\n\n");
    printf("Enter coefficient a: ");
    while(scanf("%lg", a) == 0)
    {
        printf("Enter coefficient a: ");
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient a: ");
    }
    printf("Enter coefficient b: ");
    while(scanf("%lg", b) == 0)
    {
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient b: ");
    }
    printf("Enter coefficient c: ");
    while(scanf("%lg", c) == 0)
    {
        DeleteWrongSymbols();
        printf("Wrong symbol!\n\nEnter coefficient c: ");
    }
    printf("\n");
    printf("Your Equotion is %lgx^2 + (%lg)x + (%lg) = 0\n\n", *a, *b, *c);       // ÑÄÅËÀÒÜ ÊÐÀÑÈÂÎ
    return 0;
}

int IsZero (double value)                                                                       // is zero?
{
    return fabs(value) < EPS;
}

void DeleteWrongSymbols()                                                                       // infinity enter fix
{
    while ((getchar()) != '\n'){} // isspace() EOF
}

int OneTest2R (double a, double b, double c, double x1ref, double x2ref, SolutionsCount_t Rootsref)     // 2 roots test
{
    double x1 = 0, x2 = 0;
    SolutionsCount_t Roots = SolveEquation(a, b, c, &x1, &x2);
    if (((IsZero(x1 - x1ref) && IsZero(x2 - x2ref)) || (IsZero(x1 - x2ref) && IsZero(x2 - x1ref))) && Roots == TWO)
    {
        return 0;
    }
    else
        printf("Error! You have Roots %lg and %lg. Roots should be %lg and %lg\n\n", x1, x2, x1ref, x2ref);
        return 1;
}

int OneTest1R (double a, double b, double c, double x1ref, SolutionsCount_t Rootsref)           // 1 root test
{
    double x1 = 0, x2 = 0;
    SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
    if (!((IsZero(x1 - x1ref) && Roots == Rootsref)))
    {
        printf("Error! You have Root %lg. Root should be %lg\n\n", x1, x1ref);
        return 1;
    }
    else
        return 0;
}

int OneTestZR (double a, double b, double c, SolutionsCount_t Rootsref)                         // zero roots test
{
    double x1 = 0, x2 = 0;
    SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
    if (!(Roots == Rootsref))
    {
        printf("Error! There are no Roots\n\n");
        return 1;
    }
    else
        return 0;
}

int OneTestIR (double a, double b, double c, SolutionsCount_t Rootsref)                         // infinity roots test
{
    double x1 = 0, x2 = 0;
    SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
    if (!(Roots == Rootsref))
    {
        printf("Error! There are infinity Roots\n\n");
        return 1;
    }
    else
        return 0;
}

int RunTests()                                                                                  // run tests
{
    int TestsFailed = 0;
    TestsFailed += OneTest2R (1, -5, 6, 2, 3, TWO);
    TestsFailed += OneTest2R (1, 0, -4, 2, -2, TWO);
    TestsFailed += OneTest1R (1, 0, 0, 0, ONE);
    printf("\nTests Failed: %d\n", TestsFailed);
}



