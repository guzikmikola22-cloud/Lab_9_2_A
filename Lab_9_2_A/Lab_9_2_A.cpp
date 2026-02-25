// Варіант 15.
// 1. Програма має дати користувачеві можливість фізично впорядкувати масив в першу 
// чергу – за значенням середнього балу, в другу чергу(для однакових середніх балів) – 
// за значенням оцінки з математики, в останню чергу(для однакових середніх балів і 
// оцінок з математики) – за прізвищем за зростанням – в алфавітному порядку. 
// 2. Програма має будувати індексний масив, який забезпечує таке індексне 
// впорядкування : в першу чергу – за значенням середнього балу, в другу чергу(для 
// однакових середніх балів) – за значенням оцінки з математики, в останню чергу(для 
// однакових середніх балів і оцінок з математики) – за прізвищем. 
// 3. За допомогою бінарного пошуку визначити, чи навчається студент із вказаним 
// користувачем прізвищем та з вказаним середнім балом та вказаною оцінкою з математики.

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <Windows.h>

using namespace std;

// Перелік для спеціальностей
enum Specialnist { KN, INF, ME, FI, TN };

// Масив рядків для виводу спеціальностей
string specStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// Визначення структури (Рівень А)
struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int fizyka;
    int matematyka;
    int informatyka;
};

// Прототипи функцій
void Create(Student* p, const int N);
void Print(Student* p, const int N);
void Sort(Student* p, const int N);
int* IndexSort(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);
int BinSearch(Student* p, const int N, const string prizv, double avg, int math);
double CalcAvg(Student s); // Допоміжна функція для обчислення середнього балу

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: ";
    cin >> N;

    Student* p = new Student[N];

    int menuItem;
    string search_prizv;
    double search_avg;
    int search_math;
    int found;

    do {
        cout << endl << endl;
        cout << "Виберіть дію:" << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - фізичне впорядкування даних" << endl;
        cout << " [4] - індексне впорядкування та вивід даних" << endl;
        cout << " [5] - бінарний пошук студента" << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        cout << "Введіть значення: ";
        cin >> menuItem;

        // Перевірка на помилки вводу (якщо ввели літеру замість цифри)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(32767, '\n');
            menuItem = -1;
        }

        cout << endl;

        switch (menuItem) {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            cout << "Дані фізично впорядковано!" << endl;
            break;
        case 4:
            PrintIndexSorted(p, IndexSort(p, N), N);
            break;
        case 5:
            cout << "Введіть ключі пошуку:" << endl;
            cout << "  середній бал (напр. 4.33): "; cin >> search_avg;
            cout << "  оцінка з математики: "; cin >> search_math;
            cin.get(); cin.sync(); // Очищення буфера перед вводом рядка
            cout << "  прізвище: "; getline(cin, search_prizv);

            found = BinSearch(p, N, search_prizv, search_avg, search_math);
            if (found != -1)
                cout << "Знайдено студента у позиції № " << found + 1 << endl;
            else
                cout << "Шуканого студента не знайдено (переконайтеся, що масив фізично відсортовано!)" << endl;
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення! Слід ввести номер вибраного пункту меню." << endl;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}

// Допоміжна функція для обчислення середнього балу
double CalcAvg(Student s) {
    return (s.fizyka + s.matematyka + s.informatyka) / 3.0;
}

void Create(Student* p, const int N) {
    int ispec;
    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":" << endl;
        cin.get();
        cin.sync();

        cout << "  прізвище: "; getline(cin, p[i].prizv);
        cout << "  курс: "; cin >> p[i].kurs;
        cout << "  спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ";
        cin >> ispec;
        p[i].spec = (Specialnist)ispec;

        cout << "  оцінка з фізики: "; cin >> p[i].fizyka;
        cout << "  оцінка з математики: "; cin >> p[i].matematyka;
        cout << "  оцінка з інформатики: "; cin >> p[i].informatyka;
        cout << endl;
    }
}

void Print(Student* p, const int N) {
    cout << "=================================================================================================" << endl;
    cout << "| " << setw(2) << left << "№"
        << " | " << setw(15) << left << "Прізвище"
        << " | " << setw(4) << left << "Курс"
        << " | " << setw(25) << left << "Спеціальність"
        << " | " << setw(6) << left << "Фізика"
        << " | " << setw(6) << left << "Матем."
        << " | " << setw(7) << left << "Інформ."
        << " | " << setw(8) << left << "Сер. бал" << " |" << endl;
    cout << "-------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << right << i + 1
            << " | " << setw(15) << left << p[i].prizv
            << " | " << setw(4) << right << p[i].kurs
            << " | " << setw(25) << left << specStr[p[i].spec]
            << " | " << setw(6) << right << p[i].fizyka
            << " | " << setw(6) << right << p[i].matematyka
            << " | " << setw(7) << right << p[i].informatyka
            << " | " << setw(8) << setprecision(2) << fixed << right << CalcAvg(p[i]) << " |" << endl;
    }
    cout << "=================================================================================================" << endl;
}

// 1. Фізичне впорядкування (метод бульбашки)
void Sort(Student* p, const int N) {
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++) {
        for (int i1 = 0; i1 < N - i0 - 1; i1++) {
            double avg1 = CalcAvg(p[i1]);
            double avg2 = CalcAvg(p[i1 + 1]);

            if ((avg1 > avg2) ||
                (abs(avg1 - avg2) < 0.001 && p[i1].matematyka > p[i1 + 1].matematyka) ||
                (abs(avg1 - avg2) < 0.001 && p[i1].matematyka == p[i1 + 1].matematyka && p[i1].prizv > p[i1 + 1].prizv))
            {
                tmp = p[i1];
                p[i1] = p[i1 + 1];
                p[i1 + 1] = tmp;
            }
        }
    }
}

// 2. Індексне впорядкування (метод вставки)
int* IndexSort(Student* p, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;

    int i, j, value;
    for (i = 1; i < N; i++) {
        value = I[i];
        for (j = i - 1;
            j >= 0 && (
                CalcAvg(p[I[j]]) > CalcAvg(p[value]) ||
                (abs(CalcAvg(p[I[j]]) - CalcAvg(p[value])) < 0.001 && p[I[j]].matematyka > p[value].matematyka) ||
                (abs(CalcAvg(p[I[j]]) - CalcAvg(p[value])) < 0.001 && p[I[j]].matematyka == p[value].matematyka && p[I[j]].prizv > p[value].prizv)
                );
            j--)
        {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }
    return I;
}

void PrintIndexSorted(Student* p, int* I, const int N) {
    cout << "=================================================================================================" << endl;
    cout << "| " << setw(2) << left << "№"
        << " | " << setw(15) << left << "Прізвище"
        << " | " << setw(4) << left << "Курс"
        << " | " << setw(25) << left << "Спеціальність"
        << " | " << setw(6) << left << "Фізика"
        << " | " << setw(6) << left << "Матем."
        << " | " << setw(7) << left << "Інформ."
        << " | " << setw(8) << left << "Сер. бал" << " |" << endl;
    cout << "-------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << right << i + 1
            << " | " << setw(15) << left << p[I[i]].prizv
            << " | " << setw(4) << right << p[I[i]].kurs
            << " | " << setw(25) << left << specStr[p[I[i]].spec]
            << " | " << setw(6) << right << p[I[i]].fizyka
            << " | " << setw(6) << right << p[I[i]].matematyka
            << " | " << setw(7) << right << p[I[i]].informatyka
            << " | " << setw(8) << setprecision(2) << fixed << right << CalcAvg(p[I[i]]) << " |" << endl;
    }
    cout << "=================================================================================================" << endl;
}

// 3. Бінарний пошук
int BinSearch(Student* p, const int N, const string prizv, double avg, int math) {
    int L = 0, R = N - 1, m;
    do {
        m = (L + R) / 2;
        double m_avg = CalcAvg(p[m]);

        if (abs(m_avg - avg) < 0.001 && p[m].matematyka == math && p[m].prizv == prizv) {
            return m;
        }

        if ((m_avg < avg) ||
            (abs(m_avg - avg) < 0.001 && p[m].matematyka < math) ||
            (abs(m_avg - avg) < 0.001 && p[m].matematyka == math && p[m].prizv < prizv))
        {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    } while (L <= R);

    return -1;
}