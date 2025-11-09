#include "pch.h"
#include "CppUnitTest.h"
#include <map>
#include "../Lab_7.1/Lab_7.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

        TEST_METHOD(TestGraphArray)
        {
            int n = 4;
            int m = 5;
            int** adj = new int* [n];
            for (int i = 0; i < n; i++) {
                adj[i] = new int[n] {0};
            }

            int from[] = { 0, 1, 2, 2, 3 };
            int to[] = { 1, 2, 0, 3, 1 };

            for (int i = 0; i < m; i++) {
                adj[from[i]][to[i]] = 1;
            }

            // Перевірка кількості ребер
            int edgeCount = 0;
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (adj[i][j] == 1) {
                        edgeCount++;
                    }
                }
            }
            Assert::AreEqual(5, edgeCount);

            // Перевірка конкретних ребер
            Assert::AreEqual(1, adj[0][1]);
            Assert::AreEqual(1, adj[1][2]);
            Assert::AreEqual(1, adj[2][0]);
            Assert::AreEqual(1, adj[2][3]);
            Assert::AreEqual(1, adj[3][1]);

            // Степені та однорідність
            int* inDeg = new int[n] {0};
            int* outDeg = new int[n] {0};
            calculateDegrees(adj, n, inDeg, outDeg);

            int degree;
            bool homogeneous = isHomogeneous(inDeg, outDeg, n, degree);
            Assert::IsFalse(homogeneous);

            for (int i = 0; i < n; i++) {
                delete[] adj[i];
            }
            delete[] adj;
            delete[] inDeg;
            delete[] outDeg;
        }
    };
}