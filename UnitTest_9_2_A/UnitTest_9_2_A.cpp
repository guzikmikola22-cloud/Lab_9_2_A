#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_9_2_A/Lab_9_2_A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest92A
{
    TEST_CLASS(UnitTest92A)
    {
    public:

        // Тест 1: Перевірка правильності обчислення середнього балу
        TEST_METHOD(TestCalcAvg)
        {
            Student s;
            s.fizyka = 4;
            s.matematyka = 5;
            s.informatyka = 3;

            double avg = CalcAvg(s);

            // Очікуємо (4+5+3)/3 = 4.0
            Assert::AreEqual(4.0, avg, 0.001);
        }

        // Тест 2: Перевірка успішного бінарного пошуку (коли студент є)
        TEST_METHOD(TestBinSearch_Found)
        {
            Student p[2];
            // Створюємо вже відсортований масив з 2 студентів
            p[0].prizv = "Авраменко"; p[0].fizyka = 4; p[0].matematyka = 4; p[0].informatyka = 4; // Сер. бал: 4.0
            p[1].prizv = "Бойко"; p[1].fizyka = 5; p[1].matematyka = 5; p[1].informatyka = 5;     // Сер. бал: 5.0

            // Шукаємо "Бойко" з балом 5.0 та математикою 5
            int index = BinSearch(p, 2, "Бойко", 5.0, 5);

            // Очікуємо, що його індекс = 1 (другий елемент у масиві)
            Assert::AreEqual(1, index);
        }

        // Тест 3: Перевірка бінарного пошуку (коли студента немає)
        TEST_METHOD(TestBinSearch_NotFound)
        {
            Student p[2];
            p[0].prizv = "Авраменко"; p[0].fizyka = 4; p[0].matematyka = 4; p[0].informatyka = 4;
            p[1].prizv = "Бойко"; p[1].fizyka = 5; p[1].matematyka = 5; p[1].informatyka = 5;

            // Шукаємо неіснуючого студента "Іваненко"
            int index = BinSearch(p, 2, "Іваненко", 5.0, 3);

            // Очікуємо, що функція поверне -1 (не знайдено)
            Assert::AreEqual(-1, index);
        }
    };
}