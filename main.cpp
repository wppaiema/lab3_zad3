// Автор: Шилов Никита Дмитриевич
// Группа: Кб-251

#include <iostream>
#include <fstream>
#include <vector>
#include "zad3_human.h"
#include "zad3_student.h"
#include "zad3_teacher.h"

using namespace std;

const string STUDENTS_FILE = "students_data.txt";
const string TEACHERS_FILE = "teachers_data.txt";

void saveStudentsToFile(const vector<Student>& students, const string& filename) {
    ofstream file(filename);
    for (const auto& student : students) {
        file << student.toFileString() << endl;
    }
    cout << "Студенты сохранены: " << filename << endl;
}

void saveTeachersToFile(const vector<Teacher>& teachers, const string& filename) {
    ofstream file(filename);
    for (const auto& teacher : teachers) {
        file << teacher.toFileString() << endl;
    }
    cout << "Преподаватели сохранены: " << filename << endl;
}

vector<Student> loadStudentsFromFile(const string& filename) {
    vector<Student> students;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            students.push_back(Student::fromFileString(line));
        }
    }
    if (!students.empty()) cout << "Студенты загружены: " << students.size() << endl;
    return students;
}

vector<Teacher> loadTeachersFromFile(const string& filename) {
    vector<Teacher> teachers;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            teachers.push_back(Teacher::fromFileString(line));
        }
    }
    if (!teachers.empty()) cout << "Преподаватели загружены: " << teachers.size() << endl;
    return teachers;
}

void createTestData(vector<Student>& students, vector<Teacher>& teachers) {
    students.push_back(Student("Иванов", "Иван", "Иванович", {5, 5, 4, 5, 5}));
    students.push_back(Student("Петров", "Пётр", "Петрович", {4, 4, 4, 4, 4}));
    students.push_back(Student("Сидоров", "Сидор", "Сидорович", {3, 3, 3, 3, 3}));
    students.push_back(Student("Кузнецов", "Кузьма", "Кузьмич", {2, 2, 3, 2, 2}));
    students.push_back(Student("Смирнов", "Смирн", "Смирнович", {5, 5, 5, 5, 5, 5}));
    students.push_back(Student("Попов", "Поп", "Попович", {4, 5, 4, 5, 4}));
    students.push_back(Student("Васильев", "Василий", "Васильевич", {3, 2, 3, 2, 3}));
    students.push_back(Student("Михайлов", "Михаил", "Михайлович", {5, 4, 5, 4, 5, 5, 5}));
    students.push_back(Student("Новиков", "Новик", "Новикович", {4, 4, 5, 4, 4}));
    students.push_back(Student("Фёдоров", "Фёдор", "Фёдорович", {3, 3, 4, 3, 3}));

    teachers.push_back(Teacher("Алексеев", "Алексей", "Алексеевич", Position::Docent,
                               {"Математика", "Физика", "Информатика"}));
    teachers.push_back(Teacher("Борисов", "Борис", "Борисович", Position::Professor,
                               {"Информатика", "Языки программирования", "ООП", "Алгоритмы"}));
    teachers.push_back(Teacher("Викторов", "Виктор", "Викторович", Position::Assistant,
                               {"Лабораторный практикум"}));
    teachers.push_back(Teacher("Григорьев", "Григорий", "Григорьевич", Position::Docent,
                               {"Базы данных", "Информатика"}));
    teachers.push_back(Teacher("Дмитриев", "Дмитрий", "Дмитриевич", Position::SeniorLecturer,
                               {"Сети", "Информатика", "Безопасность"}));
    teachers.push_back(Teacher("Егоров", "Егор", "Егорович", Position::Professor,
                               {"Криптография", "Защита информации", "Информатика", "Сети", "Математика"}));
    teachers.push_back(Teacher("Жуков", "Жук", "Жукович", Position::Docent,
                               {"Программирование", "Веб-технологии"}));
    teachers.push_back(Teacher("Зайцев", "Заяц", "Зайцевич", Position::Assistant,
                               {"Семинары"}));
    teachers.push_back(Teacher("Иванов", "Игорь", "Игоревич", Position::Docent,
                               {"Информатика", "Компьютерная графика"}));
    teachers.push_back(Teacher("Козлов", "Козел", "Козлович", Position::Professor,
                               {"Архитектура ЭВМ", "ОС"}));

    cout << "Созданы тестовые данные" << endl;
}

void printStudentsWithAverageAbove4(const vector<Student>& students) {
    cout << "1) Студенты со средним > 4:" << endl;
    for (const auto& s : students) {
        if (s.getAverageScore() > 4.0) cout << s.getShortStudentInfo() << endl;
    }
}

void printStudentsWithAverageBelow3(const vector<Student>& students) {
    cout << "2) Студенты со средним < 3:" << endl;
    for (const auto& s : students) {
        if (s.getAverageScore() < 3.0) cout << s.getShortStudentInfo() << endl;
    }
}

void printStudentWithMostGrades(const vector<Student>& students) {
    cout << "3) Студент с макс. оценок:" << endl;
    if (students.empty()) return;
    const Student* max = &students[0];
    for (const auto& s : students) {
        if (s.getGradesCount() > max->getGradesCount()) max = &s;
    }
    cout << max->getFullStudentInfo() << endl;
}

void printAllDocents(const vector<Teacher>& teachers) {
    cout << "4) Все доценты:" << endl;
    for (const auto& t : teachers) {
        if (t.getPosition() == Position::Docent) cout << t.getShortTeacherInfo() << endl;
    }
}

void printProfessorWithMostSubjects(const vector<Teacher>& teachers) {
    cout << "5) Профессор с макс. предметов:" << endl;
    const Teacher* max = nullptr;
    size_t maxCount = 0;
    for (const auto& t : teachers) {
        if (t.getPosition() == Position::Professor && t.getSubjectsCount() > maxCount) {
            maxCount = t.getSubjectsCount();
            max = &t;
        }
    }
    if (max) cout << max->getFullTeacherInfo() << endl;
}

void printTeachersTeachingInformatics(const vector<Teacher>& teachers) {
    cout << "6) Преподаватели с Информатикой:" << endl;
    for (const auto& t : teachers) {
        if (t.teachesSubject("Информатика")) cout << t.getFullTeacherInfo() << endl;
    }
}

int main() {

    cout << "Задание 3:" << endl;

    vector<Student> students = loadStudentsFromFile(STUDENTS_FILE);
    vector<Teacher> teachers = loadTeachersFromFile(TEACHERS_FILE);

    if (students.empty() || teachers.empty()) {
        createTestData(students, teachers);
    }

    cout << "Студентов: " << students.size() << endl;
    cout << "Преподавателей: " << teachers.size() << endl;

    printStudentsWithAverageAbove4(students);
    printStudentsWithAverageBelow3(students);
    printStudentWithMostGrades(students);
    printAllDocents(teachers);
    printProfessorWithMostSubjects(teachers);
    printTeachersTeachingInformatics(teachers);


    saveStudentsToFile(students, STUDENTS_FILE);
    saveTeachersToFile(teachers, TEACHERS_FILE);

    return 0;
}