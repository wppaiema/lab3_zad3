// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include "zad3_teacher.h"
#include <sstream>

using namespace std;

Teacher::Teacher() : Human(), position_(Position::Unknown) {}

Teacher::Teacher(const string& surname, const string& name,
                 const string& patronymic, Position position,
                 const vector<string>& subjects)
    : Human(surname, name, patronymic), position_(position), subjects_(subjects) {}

string Teacher::positionToString(Position pos) {
    switch (pos) {
    case Position::Assistant: return "ассистент";
    case Position::SeniorLecturer: return "старший преподаватель";
    case Position::Docent: return "доцент";
    case Position::Professor: return "профессор";
    default: return "Неизвестно";
    }
}

Position Teacher::stringToPosition(const string& str) {
    if (str == "ассистент") return Position::Assistant;
    if (str == "старший преподаватель") return Position::SeniorLecturer;
    if (str == "доцент") return Position::Docent;
    if (str == "профессор") return Position::Professor;
    return Position::Unknown;
}

void Teacher::addSubject(const string& subject) {
    subjects_.push_back(subject);
}

string Teacher::getShortTeacherInfo() const {
    return getSurnameAndInitials() + " " + positionToString(position_) +
           ":" + to_string(subjects_.size());
}

string Teacher::getFullTeacherInfo() const {
    ostringstream oss;
    oss << getFullName() << " " + positionToString(position_) << ":";
    for (size_t i = 0; i < subjects_.size(); ++i) {
        oss << " " << subjects_[i];
        if (i < subjects_.size() - 1) oss << ",";
    }
    return oss.str();
}

Position Teacher::getPosition() const { return position_; }
size_t Teacher::getSubjectsCount() const { return subjects_.size(); }
const vector<string>& Teacher::getSubjects() const { return subjects_; }

bool Teacher::teachesSubject(const string& subject) const {
    for (const auto& subj : subjects_) {
        if (subj.find(subject) != string::npos) return true;
    }
    return false;
}

string Teacher::toFileString() const {
    ostringstream oss;
    oss << surname_ << "|" << name_ << "|" << patronymic_ << "|"
        << positionToString(position_) << "|";
    for (size_t i = 0; i < subjects_.size(); ++i) {
        oss << subjects_[i];
        if (i < subjects_.size() - 1) oss << ",";
    }
    return oss.str();
}

Teacher Teacher::fromFileString(const string& line) {
    istringstream iss(line);
    string surname, name, patronymic, posStr, subjectsStr;

    getline(iss, surname, '|');
    getline(iss, name, '|');
    getline(iss, patronymic, '|');
    getline(iss, posStr, '|');
    getline(iss, subjectsStr, '|');

    Position pos = stringToPosition(posStr);

    vector<string> subjects;
    if (!subjectsStr.empty()) {
        istringstream subjStream(subjectsStr);
        string subject;
        while (getline(subjStream, subject, ',')) {
            subjects.push_back(subject);
        }
    }

    return Teacher(surname, name, patronymic, pos, subjects);
}