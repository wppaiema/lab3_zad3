// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include "zad3_student.h"
#include <sstream>
#include <iomanip>
#include <numeric>

using namespace std;

Student::Student() : Human() {}

Student::Student(const string& surname, const string& name,
                 const string& patronymic, const vector<int>& grades)
    : Human(surname, name, patronymic), grades_(grades) {}

void Student::addScore(int score) {
    if (score >= 2 && score <= 5) {
        grades_.push_back(score);
    }
}

double Student::getAverageScore() const {
    if (grades_.empty()) return 0.0;
    double sum = accumulate(grades_.begin(), grades_.end(), 0.0);
    return sum / grades_.size();
}

string Student::getShortStudentInfo() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << getSurnameAndInitials() << ": " << getAverageScore();
    return oss.str();
}

string Student::getFullStudentInfo() const {
    ostringstream oss;
    oss << getFullName() << ": ";
    for (size_t i = 0; i < grades_.size(); ++i) {
        oss << grades_[i];
        if (i < grades_.size() - 1) oss << " ";
    }
    oss << " -" << fixed << setprecision(2) << getAverageScore();
    return oss.str();
}

size_t Student::getGradesCount() const {
    return grades_.size();
}

string Student::toFileString() const {
    ostringstream oss;
    oss << surname_ << "|" << name_ << "|" << patronymic_ << "|";
    for (size_t i = 0; i < grades_.size(); ++i) {
        oss << grades_[i];
        if (i < grades_.size() - 1) oss << ",";
    }
    return oss.str();
}

Student Student::fromFileString(const string& line) {
    istringstream iss(line);
    string surname, name, patronymic, gradesStr;

    getline(iss, surname, '|');
    getline(iss, name, '|');
    getline(iss, patronymic, '|');
    getline(iss, gradesStr, '|');

    vector<int> grades;
    if (!gradesStr.empty()) {
        istringstream gradeStream(gradesStr);
        string grade;
        while (getline(gradeStream, grade, ',')) {
            grades.push_back(stoi(grade));
        }
    }

    return Student(surname, name, patronymic, grades);
}