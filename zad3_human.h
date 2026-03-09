#ifndef ZAD3_HUMAN_H
#define ZAD3_HUMAN_H

// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include <string>

using namespace std;

class Human {
protected:
    string surname_;
    string name_;
    string patronymic_;

public:
    Human();
    Human(const string& surname, const string& name, const string& patronymic);
    virtual ~Human() = default;

    string getSurnameAndInitials() const;
    string getFullName() const;
    string getSurname() const;
    string getName() const;
    string getPatronymic() const;
};

#endif