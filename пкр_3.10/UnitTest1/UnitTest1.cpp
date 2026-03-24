#include "pch.h"
#include "CppUnitTest.h"
#include "../пкр_3.10/Source.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTestTree)
	{
	public:

		TEST_METHOD(TestInsertAndSearch)
		{
			Node* root = nullptr;
			root = insertNode(root, "variableX", 10);

			Assert::IsNotNull(root);
			Assert::AreEqual(std::string("variableX"), root->identifier);
			Assert::AreEqual(10, root->lineNumbers[0]);

			destroyTree(root);
		}

		TEST_METHOD(TestDuplicateIdentifier)
		{
			Node* root = nullptr;
			root = insertNode(root, "counter", 5);
			root = insertNode(root, "counter", 12);

			Node* found = findNode(root, "counter");

			Assert::IsNotNull(found);
			Assert::AreEqual((size_t)2, found->lineNumbers.size());
			Assert::AreEqual(5, found->lineNumbers[0]);
			Assert::AreEqual(12, found->lineNumbers[1]);

			destroyTree(root);
		}

		TEST_METHOD(TestRemoveNode)
		{
			Node* root = nullptr;
			root = insertNode(root, "abc", 1);
			root = insertNode(root, "def", 2);

			root = removeNode(root, "abc");
			Node* found = findNode(root, "abc");

			Assert::IsNull(found); 
			Assert::IsNotNull(findNode(root, "def")); 

			destroyTree(root);
		}

		TEST_METHOD(TestSearchEmpty)
		{
			Node* root = nullptr;
			Node* found = findNode(root, "anything");
			Assert::IsNull(found);
		}
	};
}