#include <iostream>
#include <vector>
using namespace std;
int main()
{
    int min = 10;
    int max = 50;
    int count = 0;
    auto inRange = [min, max](int val) -> bool
    {
        return val >= min && val <= max;
    };
    auto countInRange = [&count, inRange](int val) -> int
    {
        if (inRange(val))
        {
            count++;
        }
        return count;
    };

    auto scaleAndCheck = [inRange](auto x, auto factor) -> double
    {
        if (inRange(x * factor))
            return x * factor;
        else
            return -1;
    };

    vector<int> numbers = {1, 5, 10, 15, 20, 25};
    cout << "Count In Range :" << endl;
    for (int val : numbers)
    {
        int runningCount = countInRange(val);
        cout << "Value passed: " << val << " | Is in range? " << (inRange(val) ? "Yes" : "No ") << " | Running count: " << runningCount << '\n';
    }
    auto res1 = scaleAndCheck(10, 3);
    cout << "scaleAndCheck(10, 3)   -> " << res1 << '\n';

    auto res2 = scaleAndCheck(12.0, 5.0);
    cout << "scaleAndCheck(12.0, 5.0) -> " << res2 << '\n';

    auto res3 = scaleAndCheck(20, 1.5);
    cout << "scaleAndCheck(20, 1.5) -> " << res3 << '\n';
    return 0;
}