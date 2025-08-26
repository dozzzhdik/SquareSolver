#include "alltests.h"
#include "../smallfunctions/smallfunctions.h"
#include "../solveequation/solveequation.h"

int OneTest (EquationInfo_t *test)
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
        default:
            printf("roots_count error");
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

    return 0;
}
