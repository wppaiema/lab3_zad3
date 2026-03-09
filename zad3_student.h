#ifndef ZAD3_STUDENT_H
#define ZAD3_STUDENT_H

// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include "zad3_human.h"
#include <vector>

using namespace std;

class Student : public Human {
private:
    vector<int> grades_;

public:
    Student();
    Student(const string& surname, const string& name,
            const string& patronymic, const vector<int>& grades);

    void addScore(int score);
    double getAverageScore() const;
    string getShortStudentInfo() const;
    string getFullStudentInfo() const;
    size_t getGradesCount() const;

    string toFileString() const;
    static Student fromFileString(const string& line);
};

#endif