#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <functional>
#include <iomanip>

using namespace std;

struct Order
{
    int id;
    string customer;
    double amount;
    bool isPaid;
};

int main()
{
    vector<Order> orders = {
        {1, "Alice", 150.0, true},
        {2, "Bob", 50.0, true},
        {3, "Charlie", 200.0, false},
        {4, "Diana", 120.0, true},
        {5, "Eve", 300.0, true},
        {6, "Frank", 90.0, false},
        {7, "Grace", 500.0, true},
        {8, "Hank", 105.0, false} //
    };

    function<bool(const Order &)> filterQualifying = [](const Order &o)
    {
        return o.isPaid && o.amount > 100.0;
    };

    function<double(const Order &)> mapDiscount = [](const Order &o)
    {
        return o.amount * 0.90;
    };

    function<double(double, double)> reduceRevenue = [](double acc, double val)
    {
        return acc + val;
    };

    vector<Order> qualifiedOrders;
    copy_if(orders.begin(), orders.end(), back_inserter(qualifiedOrders), filterQualifying);

    vector<double> discountedAmounts(qualifiedOrders.size());
    transform(qualifiedOrders.begin(), qualifiedOrders.end(), discountedAmounts.begin(), mapDiscount);

    double totalRevenue = accumulate(discountedAmounts.begin(), discountedAmounts.end(), 0.0, reduceRevenue);

    int qualifyingCount = qualifiedOrders.size();

    cout << fixed << setprecision(2);
    cout << "**Order Pipeline Summary**\n";
    cout << "\nQualifying Orders: " << qualifyingCount << "\n";
    cout << "Total Discounted Revenue: $" << totalRevenue << "\n";

    return 0;
}