#include "common.h"
#include "smallfunctions/smallfunctions.h"
#include "solveequation/solveequation.h"
#include "output/output.h"
#include "input/input.h"
#include "alltests/alltests.h"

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
