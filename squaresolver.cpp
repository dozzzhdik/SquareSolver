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
    Coefficients_t Coefficients;
    double x1;
    double x2;
} EquationInfo_t;

struct TestData
{
    double a, b, c;
    double x1ref, x2ref;
    SolutionsCount_t Rootsref;
};

const double EPS = 1e-24;   // EPS const

SolutionsCount_t SolveEquation (EquationInfo_t *EquationInfo);   // functions

SolutionsCount_t SolveSquareEquation (EquationInfo_t *EquationInfo);

SolutionsCount_t SolveLinearEquation (EquationInfo_t *EquationInfo);

int OutputAnswer (EquationInfo_t *EquationInfo, SolutionsCount_t Roots);

void DeleteWrongSymbols ();

int IsZero (double a);

EquationInfo_t InputCoefficients ();

int OneTest2R (Coefficients_t Coefficients, double x1ref, double x2ref, SolutionsCount_t Rootsref);

int OneTest1R (Coefficients_t Coefficients, double x1ref, SolutionsCount_t Rootsref);

int OneTestZR (Coefficients_t Coefficients, SolutionsCount_t Rootsref);

int OneTestIR (Coefficients_t Coefficients, SolutionsCount_t Rootsref);

int OneTest (double a, double b, double c, double x1ref, double x2ref, SolutionsCount_t Rootsref);

int AllTests();

int main()
{

    EquationInfo_t EquationInfo = InputCoefficients();   // input coefficients
    EquationInfo.x1 = 0;
    EquationInfo.x2 = 0;

    SolutionsCount_t Roots = SolveEquation(&EquationInfo);   // output answer
    OutputAnswer (&EquationInfo, Roots);

    AllTests();

    return 0;
}

SolutionsCount_t SolveEquation(EquationInfo_t *EquationInfo)   // solve function
{
    double a = EquationInfo->Coefficients.a;
    double b = EquationInfo->Coefficients.b;
    double c = EquationInfo->Coefficients.c;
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
    double b = EquationInfo->Coefficients.b;
    double c = EquationInfo->Coefficients.c;

    assert (EquationInfo->x1 != NULL);

    EquationInfo->x1 = -c / b;
    return ONE;
}

SolutionsCount_t SolveSquareEquation(EquationInfo_t *EquationInfo)   // squaresolve function
{
    double a = EquationInfo->Coefficients.a;
    double b = EquationInfo->Coefficients.b;
    double c = EquationInfo->Coefficients.c;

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

int OutputAnswer(EquationInfo_t *EquationInfo, SolutionsCount_t Roots)   // output function
{
    double x1 = EquationInfo->x1;
    double x2 = EquationInfo->x2;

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

EquationInfo_t InputCoefficients()   // input function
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
    return {a, b, c};
}

int IsZero (double value)   // is zero?
{
    return fabs(value) < EPS;
}

void DeleteWrongSymbols()   // infinity enter fix
{
    while ((getchar()) != '\n'){} // isspace() EOF
}

int OneTest (struct TestData tests)
{

    EquationInfo_t EquationInfo = {{tests.a, tests.b, tests.c}, 0, 0};

    SolutionsCount_t Roots = SolveEquation (&EquationInfo);

    double x1 = EquationInfo.x1, x2 = EquationInfo.x2;

    switch (Roots)
    {
        case ONE:
            if (!((IsZero(x1 - tests.x1ref) && Roots == tests.Rootsref)))
            {
                printf("Error! You have Root %lg. Root should be %lg\n\n", x1, tests.x1ref);
                return 1;
            }
            return 0;
            break;
        case TWO:
            if (((IsZero(x1 - tests.x1ref) && IsZero(x2 - tests.x2ref)) || (IsZero(x1 - tests.x2ref) && IsZero(x2 - tests.x1ref))) && Roots == tests.Rootsref)
            {
                return 0;
            }
            else
            {
                printf("Error! You have Roots %lg and %lg. Roots should be %lg and %lg\n\n", x1, x2, tests.x1ref, tests.x2ref);
                return 1;
            }
            break;
        case ZERO:
            if (!(Roots == tests.Rootsref))
            {
                printf("Error! There are no Roots\n\n");
                return 1;
            }
            return 0;
            break;
        case INF:
            if (!(Roots == tests.Rootsref))
            {
                printf("Error! There are infinity Roots\n\n");
                return 1;
            }
            return 0;
            break;
    }
    return 0;
}

int AllTests()
{
    TestData tests [3] = {{.a = 1, .b = -5, .c = 6, .x1ref = 2, .x2ref = 3, .Rootsref = TWO},  //[0]
                         {.a = 1, .b = 0, .c = -4, .x1ref = 2, .x2ref = -2, .Rootsref = TWO}, // [1]
                         {.a = 1, .b = 0, .c = 0, .x1ref = 0, .x2ref = 0, .Rootsref = ONE}}; //  [2]

    int size = sizeof(tests) / sizeof(tests[0]);
    int TestsFailed = 0;

    for (int i = 0; i < size; i ++)
    {
        OneTest(tests[i]);
        TestsFailed += OneTest(tests[i]);
    }
    printf("\nTests Failed: %d\n", TestsFailed);
}
