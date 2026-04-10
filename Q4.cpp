#include <iostream>
#include <functional>
using namespace std;
function<int()> makeCounter(int start, int step)
{
    return [start, step]() mutable -> int
    {
        start += step;
        return start;
    };
}

int main()
{
    auto byOne = makeCounter(0, 1);
    auto byFive = makeCounter(0, 5);
    auto countdown = makeCounter(20, -3);
    cout << "byOne: ";
    for (int i = 0; i < 5; i++)
    {
        cout << byOne() << " ";
    }
    cout << "\n";

    std::cout << "byFive: ";
    for (int i = 0; i < 5; i++)
    {
        cout << byFive() << " ";
    }
    std::cout << "\n";

    cout << "countdown: ";
    for (int i = 0; i < 5; i++)
    {
        cout << countdown() << " ";
    }
    cout << "\n\n";
    cout << "Demonstrating Independence \n\n";
    cout << "Advancing byOne again: " << byOne() << "\n";
    cout << "Advancing byOne again: " << byOne() << "\n";
    cout << "Calling byFive (unaffected, expects 30): " << byFive() << "\n";
    return 0;
}