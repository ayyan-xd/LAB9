#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

template <typename F>
auto compose(F f)
{
    return [f](auto &&...args)
    {
        return f(forward<decltype(args)>(args)...);
    };
}

template <typename F, typename... Rest>
auto compose(F f, Rest... rest)
{
    return [f, rest_composed = compose(rest...)](auto &&...args)
    {
        return f(rest_composed(forward<decltype(args)>(args)...));
    };
}

int main()
{

    auto negate_val = [](int x)
    { return -x; };
    auto addTen = [](int x)
    { return x + 10; };
    auto square = [](int x)
    { return x * x; };

    auto twoFunc = compose(addTen, square);
    cout << "Two-function compose: " << twoFunc(3) << "\n";

    auto pipeline = compose(negate_val, addTen, square);

    vector<int> numbers = {1, 2, 3, 4, 5};
    vector<int> results(numbers.size());

    transform(numbers.begin(), numbers.end(), results.begin(), pipeline);

    cout << "\nPipeline Results: \n";
    cout << "Input:  ";
    for (int n : numbers)
        cout << n << " ";
    cout << "\nOutput: ";
    for (int r : results)
        cout << r << " ";
    cout << "\n\n";

    function<long long(int)> fib;

    fib = [&fib](int n) -> long long
    {
        if (n == 0)
            return 0;
        if (n == 1)
            return 1;

        return fib(n - 1) + fib(n - 2);
    };

    cout << "Fibonacci Sequence: \n";
    for (int n = 0; n <= 10; ++n)
    {
        cout << "fib(" << n << ") = " << fib(n) << "\n";
    }

    return 0;
}