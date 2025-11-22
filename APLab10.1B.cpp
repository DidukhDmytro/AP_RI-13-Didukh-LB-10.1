#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Speciality {
    ComputerScience,      
    Informatics,          
    MathEconomy,          
    PhysicsInformatics,   
    LaborTraining         
};

union ThirdMark {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct StudentB {
    string surname;
    int course;
    Speciality speciality;
    int physics;
    int math;
    ThirdMark third;
};

Speciality inputSpeciality() {
    int s;
    cout << "Виберіть спеціальність:\n"
         << "0 - Комп'ютерні науки\n"
         << "1 - Інформатика\n"
         << "2 - Математика та економіка\n"
         << "3 - Фізика та інформатика\n"
         << "4 - Трудове навчання\n"
         << "Ваш вибір: ";
    cin >> s;
    return (Speciality)s;
}

void inputStudent(StudentB &st) {
    cout << "Прізвище: ";
    cin >> st.surname;

    cout << "Курс: ";
    cin >> st.course;

    st.speciality = inputSpeciality();

    cout << "Оцінка з фізики: ";
    cin >> st.physics;

    cout << "Оцінка з математики: ";
    cin >> st.math;

    if (st.speciality == ComputerScience) {
        cout << "Оцінка з програмування: ";
        cin >> st.third.programming;
    }
    else if (st.speciality == Informatics) {
        cout << "Оцінка з чисельних методів: ";
        cin >> st.third.numericalMethods;
    }
    else {
        cout << "Оцінка з педагогіки: ";
        cin >> st.third.pedagogy;
    }
}

void inputArray(StudentB *arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент №" << i + 1 << ":\n";
        inputStudent(arr[i]);
    }
}

string specialityToString(Speciality sp) {
    switch (sp) {
        case ComputerScience:      return "Комп'ютерні науки";
        case Informatics:          return "Інформатика";
        case MathEconomy:          return "Мат. та екон.";
        case PhysicsInformatics:   return "Фіз. та інформ.";
        case LaborTraining:        return "Труд. навчання";
    }
    return "";
}

void printTable(StudentB *arr, int n) {
    const int wNum = 4;
    const int wSurname = 15;
    const int wCourse = 6;
    const int wSpec = 22;
    const int wPhys = 7;
    const int wMath = 7;
    const int wProg = 10;
    const int wNumM = 12;
    const int wPed = 10;

    cout << string(110, '=') << "\n";
    cout << setw(60) << right << "Т А Б Л И Ц Я" << "\n";
    cout << string(110, '=') << "\n";

    cout << left
         << setw(wNum)   << "№"
         << setw(wSurname) << "Прізвище    "
         << setw(wCourse)  << "Курс    "
         << setw(wSpec)    << "Спеціальність    "
         << setw(wPhys)    << "Фіз.    "
         << setw(wMath)    << "Мат.    "
         << setw(wProg)    << "Прогр.    "
         << setw(wNumM)    << "Числ. мет.    "
         << setw(wPed)     << "Педаг.    "
         << "\n";

    cout << string(110, '-') << "\n";

    for (int i = 0; i < n; i++) {
        cout << left
             << setw(wNum)   << i + 1
             << setw(wSurname) << arr[i].surname
             << setw(wCourse)  << arr[i].course
             << setw(wSpec)    << specialityToString(arr[i].speciality)
             << setw(wPhys)    << arr[i].physics
             << setw(wMath)    << arr[i].math;

        // Виводимо тільки одну третю оцінку
        if (arr[i].speciality == ComputerScience) {
            cout << setw(wProg) << arr[i].third.programming
                 << setw(wNumM) << ""
                 << setw(wPed)  << "";
        }
        else if (arr[i].speciality == Informatics) {
            cout << setw(wProg) << ""
                 << setw(wNumM) << arr[i].third.numericalMethods
                 << setw(wPed)  << "";
        }
        else {
            cout << setw(wProg) << ""
                 << setw(wNumM) << ""
                 << setw(wPed)  << arr[i].third.pedagogy;
        }

        cout << "\n";
    }

    cout << string(110, '=') << "\n";
}

int countExcellent(StudentB *arr, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        bool ok = (arr[i].physics == 5 && arr[i].math == 5);

        if (arr[i].speciality == ComputerScience)
            ok = ok && (arr[i].third.programming == 5);
        else if (arr[i].speciality == Informatics)
            ok = ok && (arr[i].third.numericalMethods == 5);
        else
            ok = ok && (arr[i].third.pedagogy == 5);

        if (ok) k++;
    }
    return k;
}

double percentPhys5(StudentB *arr, int n) {
    int k = 0;
    for (int i = 0; i < n; i++)
        if (arr[i].physics == 5)
            k++;
    return n ? (double)k / n * 100.0 : 0;
}

int main() {
    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;

    StudentB *arr = new StudentB[n];

    inputArray(arr, n);
    printTable(arr, n);

    cout << "\nКількість відмінників: " << countExcellent(arr, n) << "\n";
    cout << "Процент студентів з оцінкою 5 з фізики: "
         << percentPhys5(arr, n) << "%\n";

    delete[] arr;
    return 0;
}
