#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// Прототипи функцій
void   Create(int** a, int rowCount, int colCount, int Low, int High);
void   Input(int** a, int rowCount, int colCount);
void   Print(int** a, int rowCount, int colCount);
int    ColCharacteristic(int** a, int rowCount, int col);
void   Part1_SortByChar(int** a, int rowCount, int colCount);
int    Part2_SumNegCols(int** a, int rowCount, int colCount);

// Заповнення матриці випадковими значеннями в діапазоні [Low, High]
void Create(int** a, int rowCount, int colCount, int Low, int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Введення матриці з клавіатури
void Input(int** a, int rowCount, int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

// Виведення матриці на екран
void Print(int** a, int rowCount, int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(6) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Обчислення характеристики стовпця col
// Характеристика = сума модулів від'ємних непарних елементів
int ColCharacteristic(int** a, int rowCount, int col)
{
    int sum = 0;
    for (int i = 0; i < rowCount; i++)
        if (a[i][col] < 0 && a[i][col] % 2 != 0)
            sum += -a[i][col];
    return sum;
}

// сортування стовпців за зростанням характеристики
// Використовується метод бульбашки
void Part1_SortByChar(int** a, int rowCount, int colCount)
{
    // Масив характеристик
    int* ch = new int[colCount];
    for (int j = 0; j < colCount; j++)
        ch[j] = ColCharacteristic(a, rowCount, j);

    // Бульбашкове сортування: міняємо місцями стовпці разом з їх характеристиками
    for (int pass = 0; pass < colCount - 1; pass++)
    {
        for (int j = 0; j < colCount - 1 - pass; j++)
        {
            if (ch[j] > ch[j + 1])
            {
                // Обмін характеристик
                int tmp = ch[j]; 
                ch[j] = ch[j + 1]; 
                ch[j + 1] = tmp;
                
                // Обмін стовпців
                for (int i = 0; i < rowCount; i++)
                {
                    int t = a[i][j]; 
                    a[i][j] = a[i][j + 1]; 
                    a[i][j + 1] = t;
                }
            }
        }
    }
    delete[] ch;
}

// сума елементів стовпців, що містять хоча б один від'ємний елемент
int Part2_SumNegCols(int** a, int rowCount, int colCount)
{
    int total = 0;
    for (int j = 0; j < colCount; j++)
    {
        bool hasNeg = false;
        for (int i = 0; i < rowCount; i++)
            if (a[i][j] < 0)
            {
                hasNeg = true;
                break;
            }
        if (hasNeg)
            for (int i = 0; i < rowCount; i++)
                total += a[i][j];
    }
    return total;
}

// Головна функція
int main()
{
    srand((unsigned)time(NULL));

    int Low = -20;
    int High = 20;

    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    // Input(a, rowCount, colCount);

    cout << "\nInitial matrix:";
    Print(a, rowCount, colCount);

    cout << "Column characteristics:" << endl;
    for (int j = 0; j < colCount; j++)
        cout << "  col[" << j << "] characteristic = "
        << ColCharacteristic(a, rowCount, j) << endl;
    cout << endl;

    Part1_SortByChar(a, rowCount, colCount);
    cout << "Matrix after sorting columns by ascending characteristic:";
    Print(a, rowCount, colCount);

    int result = Part2_SumNegCols(a, rowCount, colCount);
    cout << "Sum of elements in columns containing at least one negative element: "
        << result << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}