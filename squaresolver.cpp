#include <assert.h>                                                                //ВАЖНЫЕ библиотеки
#include <stdio.h>                                                                 //библиотеки
#include <math.h>

typedef enum SolutionsCount                                                        //замена цифр на слова
{
    ZERO, ONE, TWO, INF
} SolutionsCount_t;

const double EPS = 1e-24;                                                          //константа для учета погрешности

SolutionsCount_t SolveEquation (double a, double b, double c, double* x1, double* x2);          //функции

SolutionsCount_t SolveSquareEquation (double a, double b, double c, double* x1, double* x2);

SolutionsCount_t SolveLinearEquation (double b, double c, double* x1);

int OutputAnswer (double x1, double x2, SolutionsCount_t Roots);

void DeleteWrongSymbols ();

int IsZero (double a);

double InputCoefficients (double* a, double* b, double* c);                                                         //константа для учета погрешности

int main()
{
    double a = 0, b = 0, c = 0;

    InputCoefficients(&a, &b, &c);                                                 //ввод коэффициентов

    double x1 = 0, x2 = 0;

    //printf("a = %lg, b = %lg, c = %lg\n\n", a, b, c);

    SolutionsCount_t Roots = SolveEquation(a, b, c, &x1, &x2);                     //вывод ответа
    OutputAnswer (x1, x2, Roots);

    //printf("\n\na = %lg, b = %lg, c = %lg", a, b, c);

    return 0;
}

SolutionsCount_t SolveEquation(double a, double b, double c, double* x1, double* x2)      //общая функция для решения
{
    if (IsZero(a) && IsZero(c))
    {
        *x1 = 0;
        return ONE;
    }
    else if (IsZero(b) && IsZero(c))
    {
        *x1 = 0;
        return ONE;
    }
    else if (IsZero(a))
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
            return SolveLinearEquation(b, c, x1);
        }
    }
    else
    {
        return SolveSquareEquation(a, b, c, x1, x2);
    }
}

SolutionsCount_t SolveLinearEquation(double b, double c, double* x1)                            //функция решения линейного уравнения
{
    assert (x1 != NULL);

    *x1 = -c / b;
    return ONE;
}

SolutionsCount_t SolveSquareEquation(double a, double b, double c, double* x1, double* x2)      //функция решения квадратного уравнения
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

int OutputAnswer(double x1, double x2, SolutionsCount_t Roots)                                  //функция вывода
{
    if (Roots == INF)              //switch
    {
        printf ("Infinity roots");
    }
    else if (Roots == ZERO)
    {
        printf ("Zero roots");
    }
    else if (Roots == ONE)
    {
        printf ("x1 = %lg", x1);
    }
    else
    {
        printf ("x1 = %lg\nx2 = %lg\n", x1, x2);
    }
    return 0;
}

double InputCoefficients(double* a, double* b, double* c)                          //функция ввода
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
    printf("%lg, %lg, %lg\n\n", a, b, c);
    return 0;
}

int IsZero (double value)                                                          //проверка на являемость нулем
{
    return fabs(value) < EPS;
}

void DeleteWrongSymbols()                                                           //фикс бесконечного ввода
{
    while ((getchar()) != '\n'){} // isspace() EOF
}

int OneTest (double a, double b, double c, double x1ref, double x2ref, double Rootsref)
{
    double x1 = 0, x2 = 0;
    if (SolveEquation(a, b, c, &x1, &x2) == TWO)
    {
        SolutionsCount_t Roots = SolveEquation(a, b, c, &x1, &x2);
        if (!((IsZero(x1 - x1ref) && IsZero(x2 - x2ref) || IsZero(x1 - x1ref) && IsZero(x2 - x2ref)) && Roots == TWO)
        {
            printf("Error! You have Roots %lg and %lg. Roots should be %lg and %lg", x1, x2, x1ref, x2ref);
            return 0;
        }
        else
        {
            return 1;
        }
        }
    else if (SolveEquation(a, b, c, &x1, &x2) == ONE)
    {
        SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
        if (!((IsZero(x1 - x1ref) && Roots == ONE)
        {
            printf("Error! You have Root %lg. Root should be %lg", x1, x1ref);
            return 0;
        }
        else
        {
            return 1;
        }
    }
    else if (SolveEquation(a, b, c, &x1, &x2) == ZERO)
    {
        SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
        if (!(Roots == ZERO))
        {
            printf("Error! There are no Roots");
        }
        else
        {
            return 1;
        }
    }
    else
    {
        SolutionsCount_t Roots = SolveEquation (a, b, c, &x1, &x2);
        if (!(Roots == INF))
        {
            printf("Error! There are infinity Roots");
        }
    }
}





