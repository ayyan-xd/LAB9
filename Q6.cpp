#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

using namespace std;
struct Event
{
    string level;
    string message;
    int code;
};

template <typename T, typename Pred>
vector<T> filter(vector<T> &v, Pred p)
{
    vector<T> result;
    copy_if(v.begin(), v.end(), back_inserter(result), p);
    return result;
}

int main()
{
    vector<Event> events = {
        {"INFO", "System started", 100},
        {"ERROR", "File not found", 404},
        {"WARNING", "Low disk space", 300},
        {"ERROR", "Access denied", 403},
        {"INFO", "User logged in", 101},
        {"ERROR", "Database connection failed", 500},
        {"WARNING", "High memory usage", 301},
        {"INFO", "System shutdown", 102}};

    vector<Event> errorLogs;
    copy_if(events.begin(), events.end(), back_inserter(errorLogs), [](const Event &e)
            { return e.level == "ERROR"; });
    cout << "Error Logs:\n";
    for (const auto &e : errorLogs)
    {
        cout << e.level << ": " << e.message << " (Code: " << e.code << ")\n";
    }

    events.erase(remove_if(events.begin(), events.end(), [](const Event &e)
                           { return e.level == "INFO"; }),
                 events.end());

    cout << "\n\nRemaining Events after removing INFO:\n";
    for (const auto &e : events)
    {
        cout << e.level << ": " << e.message << " (Code: " << e.code << ")\n";
    }

    vector<Event> warnings = filter(events, [](const Event &e)
                                    { return e.level == "WARNING"; });
    cout << "\n\nFiltered Warnings:\n";
    for (const auto &e : warnings)
    {
        cout << e.level << ": " << e.message << " (Code: " << e.code << ")\n";
    }
    vector<int> numbers = {10, 15, 20, 25, 30, 35, 40};
    vector<int> evenNumbers = filter(numbers, [](int n)
                                     { return n % 2 == 0; });

    cout << "\n\nOriginal numbers: 10 15 20 25 30 35 40\n";
    cout << "\n\nFiltered evens:   ";
    for (int n : evenNumbers)
    {
        cout << n << " ";
    }

    return 0;
}