#include <iostream>
#include <vector>
#include <functional>
using namespace std;

class Multiplier
{
private:
    double factor;
    int callCount;

public:
    Multiplier(double f) : factor(f), callCount(0) {}

    double operator()(double x)
    {
        callCount++;
        return factor * x;
    }

    int getCallCount()
    {
        return callCount;
    }
};

void dispatch(double val, vector<function<double(double)>> &handlers)
{
    cout << "Dispatching value: " << val << "\n";

    for (int i = 0; i < handlers.size(); i++)
    {
        double result = handlers[i](val);
        cout << "Handler " << i + 1 << " returned: " << result << endl;
    }
}

int main()
{
    Multiplier timesTwo(2.0);
    Multiplier timesThree(3.0);
    Multiplier timesFive(5.0);

    vector<function<double(double)>> handlers;
    handlers.push_back(ref(timesTwo));
    handlers.push_back(ref(timesThree));
    handlers.push_back(ref(timesFive));

    dispatch(6.0, handlers);

    cout << "Times Two was called " << timesTwo.getCallCount() << " times.\n";
    cout << "Times Three was called " << timesThree.getCallCount() << " times.\n";
    cout << "Times Five was called " << timesFive.getCallCount() << " times.\n";

    return 0;
}