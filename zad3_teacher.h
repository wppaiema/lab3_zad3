#ifndef ZAD3_TEACHER_H
#define ZAD3_TEACHER_H

// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include "zad3_human.h"
#include <vector>

using namespace std;

enum class Position {
    Unknown,
    Assistant,
    SeniorLecturer,
    Docent,
    Professor
};

class Teacher : public Human {
private:
    Position position_;
    vector<string> subjects_;

    static string positionToString(Position pos);
    static Position stringToPosition(const string& str);

public:
    Teacher();
    Teacher(const string& surname, const string& name,
            const string& patronymic, Position position,
            const vector<string>& subjects);

    void addSubject(const string& subject);
    string getShortTeacherInfo() const;
    string getFullTeacherInfo() const;
    Position getPosition() const;
    size_t getSubjectsCount() const;
    const vector<string>& getSubjects() const;
    bool teachesSubject(const string& subject) const;

    string toFileString() const;
    static Teacher fromFileString(const string& line);
};

#endif