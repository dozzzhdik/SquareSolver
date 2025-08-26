#include <assert.h>   // important libriries
#include <stdio.h>   // libriries
#include <math.h>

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

const double EPS = 1e-24;   // EPS const

SolutionsCount_t SolveEquation (EquationInfo_t *EquationInfo);   // functions

SolutionsCount_t SolveSquareEquation (EquationInfo_t *EquationInfo);

SolutionsCount_t SolveLinearEquation (EquationInfo_t *EquationInfo);

int OutputAnswer (EquationInfo_t *EquationInfo, SolutionsCount_t roots_count);

void DeleteWrongSymbols ();

int IsZero (double a);

int InputCoefficients (EquationInfo_t *eq_ptr);

int OneTest (EquationInfo_t *test);

int AllTests();

int main()
{

    EquationInfo_t EquationInfo;
    InputCoefficients(&EquationInfo);   // input coefficients
    EquationInfo.x1 = 0;
    EquationInfo.x2 = 0;

    SolutionsCount_t roots_count = SolveEquation(&EquationInfo);   // output answer
    OutputAnswer (&EquationInfo, roots_count);

    AllTests();

    return 0;
}

SolutionsCount_t SolveEquation(EquationInfo_t *EquationInfo)   // solve function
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

    assert (EquationInfo->x1 != NULL);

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

int OutputAnswer(EquationInfo_t *EquationInfo, SolutionsCount_t roots_count)   // output function
{
    double x1 = EquationInfo->x1;
    double x2 = EquationInfo->x2;

    switch (roots_count)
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

int IsZero (double value)   // is zero?
{
    return fabs(value) < EPS;
}

void DeleteWrongSymbols()   // infinity enter fix
{
    while ((getchar()) != '\n'){} // isspace() EOF
}

int OneTest (EquationInfo_t *test)   // unittests
{


    EquationInfo_t EquationInfo = {{test->coefficients.a, test->coefficients.b, test->coefficients.c}, 0, 0, ONE};

    EquationInfo.roots_count = SolveEquation (&EquationInfo);

    double x1 = EquationInfo.x1, x2 = EquationInfo.x2;
    double x1ref = test->x1, x2ref = test->x2;
    SolutionsCount_t roots_count = EquationInfo.roots_count;
    SolutionsCount_t roots_countref = test->roots_count;

    switch (roots_count)
    {
        case ONE:
            if (!((IsZero(x1 - x1ref) && roots_count == roots_countref)))
            {
                printf("Error! You have Root %lg. Root should be %lg\n\n", x1, x1ref);
                return 1;
            }
            return 0;
            break;
        case TWO:
            if (((IsZero(x1 - x1ref) && IsZero(x2 - x2ref)) || (IsZero(x1 - x2ref) && IsZero(x2 - x1ref))) && roots_count == roots_countref)
            {
                return 0;
            }
            else
            {
                printf("Error! You have Roots %lg and %lg. Roots should be %lg and %lg\n\n", x1, x2, x1ref, x2ref);
                return 1;
            }
            break;
        case ZERO:
            if (!(roots_count == roots_countref))
            {
                printf("Error! There are no Roots\n\n");
                return 1;
            }
            return 0;
            break;
        case INF:
            if (!(roots_count == roots_countref))
            {
                printf("Error! There are infinity Roots\n\n");
                return 1;
            }
            return 0;
            break;
    }
    return 0;
}

int AllTests()   // run unittests
{
    EquationInfo_t tests [] = {{.coefficients = {.a = 1,
                                                 .b = -5,
                                                 .c = 6},
                                .x1 = 2,
                                .x2 = 3,
                                .roots_count = TWO}};

    int size = sizeof(tests) / sizeof(tests[0]);
    int TestsFailed = 0;

    for (int i = 0; i < size; i ++)
    {
        TestsFailed += OneTest(&tests[i]);
    }
    printf("\nTests Failed: %d\n", TestsFailed);
}
