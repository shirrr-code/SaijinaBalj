#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

double R(double x, double y)
{
    return (1 / tan(3.14 * x)) - (1 / cos(y));
}

double S(double x, double y)
{
    return tan(x) - log(abs(pow(x, 3) + pow(y, 3)));
}

double C(double x, double y)
{
    return max(R(x, y), S(x, y));
}

int main()
{
    return 0;
}