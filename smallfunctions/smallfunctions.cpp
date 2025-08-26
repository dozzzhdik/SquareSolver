#include "smallfunctions.h"

int IsZero (double value)
{
    return fabs(value) < EPS;
}

void DeleteWrongSymbols()   // infinity enter fix
{
    while ((getchar()) != '\n'){}   // isspace() EOF
}
