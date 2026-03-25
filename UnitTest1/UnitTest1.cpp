#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_10_3/lab_10_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            const int size = 3;
            Note* notes = new Note[size];

            notes[0].surname = "Zubchenko"; 
            notes[1].surname = "Abramov";   
            notes[2].surname = "Ivanenko";  

            // 2. Виконання дії (Act)
            Sort(notes, size);

            // 3. Перевірка результату (Assert)
            // Після сортування Abramov має бути першим (індекс 0)
            Assert::AreEqual(string("Abramov"), notes[0].surname);
            // Ivanenko має бути другим (індекс 1)
            Assert::AreEqual(string("Ivanenko"), notes[1].surname);
            // Zubchenko має бути останнім (індекс 2)
            Assert::AreEqual(string("Zubchenko"), notes[2].surname);

            delete[] notes;
		}
	};
}
