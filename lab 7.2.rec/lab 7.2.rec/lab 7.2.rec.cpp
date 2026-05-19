#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

void CreateMatrixRecursive(int** a, int rows, int cols, int Low, int High, int i = 0, int j = 0);
void PrintMatrixRecursive(int** a, int rows, int cols, int i = 0, int j = 0);
void FindMaxInColRecursive(int** a, int rows, int j, int i, int& maxInCol);
bool FindMinOfMaxRecursive(int** a, int rows, int cols, int j, int& minOfMax, bool& firstFound);

int main()
{
    srand((unsigned)time(NULL));

    const int rows = 5;
    const int cols = 6;
    const int Low = 10;
    const int High = 90;

    int** A = new int* [rows];
    for (int i = 0; i < rows; i++)
        A[i] = new int[cols];

    CreateMatrixRecursive(A, rows, cols, Low, High);
    cout << "Initial matrix:\n";
    PrintMatrixRecursive(A, rows, cols);

    int minOfMax = 0;
    bool firstFound = false;

    if (FindMinOfMaxRecursive(A, rows, cols, 1, minOfMax, firstFound))
    {
        cout << "Minimum of maximum elements in odd columns (recursive): " << minOfMax << endl;
    }
    else
    {
        cout << "No odd columns found for calculation." << endl;
    }

    for (int i = 0; i < rows; i++)
        delete[] A[i];
    delete[] A;

    return 0;
}

void CreateMatrixRecursive(int** a, int rows, int cols, int Low, int High, int i, int j)
{
    a[i][j] = Low + rand() % (High - Low + 1);
    if (j < cols - 1)
        CreateMatrixRecursive(a, rows, cols, Low, High, i, j + 1);
    else if (i < rows - 1)
        CreateMatrixRecursive(a, rows, cols, Low, High, i + 1, 0);
}

void PrintMatrixRecursive(int** a, int rows, int cols, int i, int j)
{
    cout << setw(4) << a[i][j];
    if (j < cols - 1)
    {
        PrintMatrixRecursive(a, rows, cols, i, j + 1);
    }
    else
    {
        cout << endl;
        if (i < rows - 1)
            PrintMatrixRecursive(a, rows, cols, i + 1, 0);
    }
}

void FindMaxInColRecursive(int** a, int rows, int j, int i, int& maxInCol)
{
    if (i >= rows)
        return; 

    if (a[i][j] > maxInCol)
        maxInCol = a[i][j];

    FindMaxInColRecursive(a, rows, j, i + 1, maxInCol);
}

bool FindMinOfMaxRecursive(int** a, int rows, int cols, int j, int& minOfMax, bool& firstFound)
{
    if (j >= cols)
        return firstFound; 

    int maxInCol = a[0][j];
    FindMaxInColRecursive(a, rows, j, 1, maxInCol);

    if (!firstFound)
    {
        minOfMax = maxInCol;
        firstFound = true;
    }
    else if (maxInCol < minOfMax)
    {
        minOfMax = maxInCol;
    }

    return FindMinOfMaxRecursive(a, rows, cols, j + 2, minOfMax, firstFound);
}