#include "output.h"

int OutputAnswer(EquationInfo_t *EquationInfo)
{
    double x1 = EquationInfo->x1;
    double x2 = EquationInfo->x2;
    SolutionsCount roots_count = EquationInfo->roots_count;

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
        default:
            printf("roots_count error");
            break;
    }
    return 0;
}
