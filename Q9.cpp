#include <iostream>
#include <string>
#include <vector>
#include <functional>

using namespace std;
using namespace std::placeholders;

string formatMessage(const string &prefix, const string &msg, const string &suffix)
{
    return prefix + msg + suffix;
}

int main()
{
    auto makeInfo = bind(formatMessage, "[INFO] ", _1, "");
    auto makeError = bind(formatMessage, "[ERROR] ", _1, " !!!");
    auto makeDebug = bind(formatMessage, "[DEBUG] ", _1, " (line?)");

    vector<function<string(const string &)>> formatters = {makeInfo, makeError, makeDebug};

    vector<string> messages = {
        "System boot sequence initiated",
        "Failed to load configuration file",
        "Network latency high",
        "Parsing user input",
        "Memory leak detected"};

    cout << "--- Applying Formatters to Messages ---\n\n";

    for (size_t i = 0; i < messages.size(); ++i)
    {
        cout << "Message " << i + 1 << ":\n";
        for (const auto &formatter : formatters)
        {
            cout << formatter(messages[i]) << '\n';
        }
        cout << '\n';
    }

    return 0;
}