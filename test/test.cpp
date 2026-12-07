#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../ЛР 12.2 B/Students.h"
#include "../ЛР 12.2 B/Students.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestCountSatisfactory)
		{
			char fname[] = "students.bin";

			// 1. готуємо трьох студентів
			Student s[3] = {};

			s[0].specialty = COMPUTER_SCIENCE;
			s[0].physics = 3;
			s[0].math = 4;
			s[0].programming = 3;

			s[1].specialty = INFORMATICS;
			s[1].physics = 5;
			s[1].math = 3;
			s[1].numericalMethods = 3;

			s[2].specialty = MATH_ECONOMICS;
			s[2].physics = 3;
			s[2].math = 3;
			s[2].pedagogy = 3;

			// 2. записуємо їх у файл
			ofstream f(fname, ios::binary);
			for (int i = 0; i < 3; i++)
				f.write((char*)&s[i], sizeof(Student));
			f.close();

			// 3. викликаємо функцію
			int physics, math, programming, numMethods, pedagogy;
			CountSatisfactory(fname, physics, math, programming, numMethods, pedagogy);

			// 4. перевіряємо кількість трійок
			Assert::AreEqual(2, physics);
			Assert::AreEqual(2, math);
			Assert::AreEqual(1, programming);
			Assert::AreEqual(1, numMethods);
			Assert::AreEqual(1, pedagogy);
		}
	};
}