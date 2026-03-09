// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include "zad3_human.h"

using namespace std;

Human::Human()
    : surname_("Неизвестно"), name_("Неизвестно"), patronymic_("Неизвестно") {}

Human::Human(const string& surname, const string& name, const string& patronymic)
    : surname_(surname), name_(name), patronymic_(patronymic) {}

string Human::getSurnameAndInitials() const {
    string initials;
    if (!name_.empty()) initials += name_[0];
    initials += ".";
    if (!patronymic_.empty()) initials += patronymic_[0];
    initials += ".";
    return surname_ + " " + initials;
}

string Human::getFullName() const {
    return surname_ + " " + name_ + " " + patronymic_;
}

string Human::getSurname() const { return surname_; }
string Human::getName() const { return name_; }
string Human::getPatronymic() const { return patronymic_; }