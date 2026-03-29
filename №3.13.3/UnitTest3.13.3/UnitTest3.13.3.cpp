#include "pch.h"
#include "CppUnitTest.h"
#include "../№3.13.3 ПКР/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest3132
{
	TEST_CLASS(UnitTest3132)
	{
	public:
		TEST_METHOD(TestOpenHashInsertAndSearch)
		{
			std::vector<std::list<Zodiac>> table(10);
			Zodiac p = { "Test User", "Aries", {1, 1, 2000} };

			// Act
			insertToOpenHash(table, p);
			auto results = searchInOpenHash(table, "Aries");

			// Assert
			Assert::AreEqual((size_t)1, results.size());
			Assert::AreEqual(std::string("Test User"), results[0].fullName);
		}

		TEST_METHOD(TestOpenHashRemoval)
		{
			std::vector<std::list<Zodiac>> table(10);
			Zodiac p = { "Delete Me", "Leo", {1, 1, 2000} };

			insertToOpenHash(table, p);
			bool removed = removeFromOpenHash(table, "Leo", "Delete Me");
			auto results = searchInOpenHash(table, "Leo");

			Assert::IsTrue(removed);
			Assert::AreEqual((size_t)0, results.size());
		}
	};
}
