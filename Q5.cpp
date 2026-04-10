#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Student
{
    string name;
    double score;
};

int main()
{
    vector<Student> students = {
        {"Alice", 85.5},
        {"Bob", 92.0},
        {"Charlie", 78.0},
        {"Diana", 88.5},
        {"Ethan", 91.0}};

    vector<string> grade(students.size());
    transform(students.begin(), students.end(), grade.begin(), [](const Student &s) -> string
              {
                  if (s.score >= 80)
                      return "A";
                  else if (s.score >= 65)
                      return "B";
                  else if (s.score >= 50)
                      return "C";
                  else
                      return "F"; });
    vector<double> scaledScores(students.size());
    transform(students.begin(), students.end(), scaledScores.begin(), [](const Student &s) -> double
              { 
                if (s.score + 5.0 > 100.0)
                    return 100.0;
                return s.score + 5.0; });
    vector<string> nameAndGrades(students.size());
    transform(students.begin(), students.end(), grade.begin(), nameAndGrades.begin(), [](const Student &s, const string &g) -> string
              { return s.name + ": " + g; });
    cout << "Name\tScore\tGrade\tScaled\tCombined\n";
    cout << "-----------------------------------------\n";

    for (int i = 0; i < students.size(); i++)
    {
        cout << students[i].name << "\t"
             << students[i].score << "\t"
             << grade[i] << "\t"
             << scaledScores[i] << "\t"
             << nameAndGrades[i] << '\n';
    }

    return 0;
}