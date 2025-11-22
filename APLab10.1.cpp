#include<iostream>
#include<iomanip>
#include<string>
using namespace std;

enum Speciality { ComputerScience, Informatics, MathEconomy, PhysicsInformatics, LaborTraining};

struct Student
{
    string surname;
    int course;
    Speciality speciality;
    int physics;
    int math;
    int informatics;
};

Speciality inputSpeciality() {
    int s;
    cout << "0 - Комп'ютерні науки\n"
         << "1 - Інформатика\n"
         << "2 - Математика та економіка\n"
         << "3 - Фізика та інформатика\n"
         << "4 - Трудове навчання\n"
         << "Введіть спеціальність: ";
    cin >> s;
    return (Speciality)s;
}

void inputStudent(Student &student) {
    cout << "Введіть прізвище студента: ";
    cin >> student.surname;
    cout << "Введіть курс студента: ";
    cin >> student.course;
    student.speciality = inputSpeciality();
    cout << "Введіть оцінку з фізики: ";
    cin >> student.physics;
    cout << "Введіть оцінку з математики: ";
    cin >> student.math;
    cout << "Введіть оцінку з інформатики: ";
    cin >> student.informatics;
}

void inputStudents(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Студент " << i + 1 << ":\n";
        inputStudent(students[i]);
    }
}

string specialityToString(Speciality speciality) {
    switch (speciality) {
        case ComputerScience: return "Комп'ютерні науки";
        case Informatics: return "Інформатика";
        case MathEconomy: return "Математика та економіка";
        case PhysicsInformatics: return "Фізика та інформатика";
        case LaborTraining: return "Трудове навчання";
        default: return "Невідома спеціальність";
    }
}

void printTable(Student student[], int n) {
    // ширини колонок
    const int wNum = 4;
    const int wSurname = 15;
    const int wCourse = 6;
    const int wSpec = 22;
    const int wPhys = 7;
    const int wMath = 7;
    const int wInf = 8;

    // верхній заголовок
    cout << string(80, '=') << "\n";
    cout << setw(45) << right << "Т А Б Л И Ц Я" << "\n";
    cout << string(80, '=') << "\n";

    // шапка таблиці
    cout << left
         << setw(wNum)     << "№"
         << setw(wSurname) << "Прізвище     "
         << setw(wCourse)  << "Курс     "
         << setw(wSpec)    << "Спеціальність     "
         << setw(wPhys)    << "Фіз.   "
         << setw(wMath)    << "Мат.   "
         << setw(wInf)     << "Інф.   "
         << "\n";

    cout << string(80, '-') << "\n";

    // рядки студентів
    for (int i = 0; i < n; i++) {
        cout << left
             << setw(wNum)     << i + 1
             << setw(wSurname) << student[i].surname
             << setw(wCourse)  << student[i].course
             << setw(wSpec)    << specialityToString(student[i].speciality)
             << setw(wPhys)    << student[i].physics
             << setw(wMath)    << student[i].math
             << setw(wInf)     << student[i].informatics
             << "\n";
    }

    cout << string(80, '=') << "\n";
}



int countExcellentStudents(Student students[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (students[i].physics == 5 && students[i].math == 5 && students[i].informatics == 5) {
            count++;
        }
    }
    return count;
}

double PercentPhysicsFive(Student students[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (students[i].physics == 5) {
            count++;
        }
    }
    return (double)count / n * 100;
}

int main()
{
    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;

    Student* students = new Student[n];
    inputStudents(students, n);
    printTable(students, n);

    int excellentCount = countExcellentStudents(students, n);
    cout << "\nКількість студентів з відмінними оцінками з усіх предметів: " << excellentCount << endl;

    double percentPhysicsFive = PercentPhysicsFive(students, n);
    cout << "Відсоток студентів з оцінкою 5 з фізики: " << fixed << setprecision(2) << percentPhysicsFive << "%" << endl;

    delete[] students;
    return 0;
}