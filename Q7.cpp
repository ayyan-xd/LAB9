#include <iostream>
#include <vector>
#include <numeric>
#include <iomanip>
#include <algorithm>

using namespace std;

int main()
{
    vector<double> data = {4, 8, 15, 16, 23, 42, 7, 3, 19, 11};
    double size = data.size();

    double sum = accumulate(data.begin(), data.end(), 0.0);
    double mean = sum / size;

    double min_val = accumulate(data.begin(), data.end(), data[0],
                                [](double acc, double val)
                                {
                                    return min(acc, val);
                                });

    double max_val = accumulate(data.begin(), data.end(), data[0], [](double acc, double val)
                                { return max(acc, val); });

    double sum_squares = accumulate(data.begin(), data.end(), 0.0, [](double acc, double val)
                                    { return acc + (val) * (val); });

    double variance = accumulate(data.begin(), data.end(), 0.0,
                                 [mean](double acc, double val)
                                 {
                                     double diff = val - mean;
                                     return acc + (diff * diff);
                                 }) /
                      size;

    double reduce_sum = reduce(data.begin(), data.end(), 0.0);
    double reduce_mean = reduce_sum / size;

    cout << "\t**Descriptive Statistics (std::accumulate)**\t\n";
    cout << "Sum:            " << sum << "\n";
    cout << "Mean:           " << mean << "\n";
    cout << "Minimum:        " << min_val << "\n";
    cout << "Maximum:        " << max_val << "\n";
    cout << "Sum of Squares: " << sum_squares << "\n";
    cout << "Variance:       " << variance << "\n";

    cout << "\n\t**C++17 std::reduce Verification**\t\n";
    cout << "Reduce Sum:     " << reduce_sum << " (Matches: " << (sum == reduce_sum ? "Yes" : "No") << ")\n";
    cout << "Reduce Mean:    " << reduce_mean << " (Matches: " << (mean == reduce_mean ? "Yes" : "No") << ")\n";

    return 0;
}