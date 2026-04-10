#include <iostream>
#include <stdexcept>

using namespace std;

double add(double a, double b)
{
    return a + b;
}

double subtract(double a, double b)
{
    return a - b;
}

double multiply(double a, double b)
{
    return a * b;
}

double divide(double a, double b)
{
    if (b == 0)
    {
        throw invalid_argument("Division by zero is not allowed.");
    }
    return a / b;
}

double compute(double a, double b, double (*op)(double, double))
{
    return op(a, b);
}

int main()
{
    double (*ops[])(double, double) = {add, subtract, multiply, divide};
    double a = 15.0;
    double b = 4.0;
    for (int i = 0; i < 4; ++i)
    {
        double result = compute(a, b, ops[i]);
        cout << "Operation " << i + 1 << " Result: " << result << endl;
    }

    return 0;
}