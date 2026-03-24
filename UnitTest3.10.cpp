#include "pch.h"
#include "CppUnitTest.h"
#include "../lab3.10/lab3.10.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest310
{
	TEST_CLASS(UnitTest310)
	{
	public:
		
        TEST_METHOD(TestProcessVariantSwap)
        {
            Node* root = createNode(10);
            root->left = createNode(20);
            root->right = createNode(30);

            processVariant(root);

            Assert::AreEqual(30, root->left->info);
            Assert::AreEqual(20, root->right->info);

            deleteTree(root);
        }
	};
}
