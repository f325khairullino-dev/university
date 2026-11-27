#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

using Matrix = vector<vector<int>>;

bool isPositive(int x) { return x > 0; }

Matrix readMatrix(int rows, int cols)
{
    Matrix m(rows, vector<int>(cols));
    for (auto& row : m)
        for (auto& x : row)
            cin >> x;
    return m;
}

void printMatrix(const Matrix& m)
{
    for_each(m.begin(), m.end(), [](const vector<int>& row) {
        for (int x : row)
            cout << setw(5) << x;
        cout << '\n';
    });
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    int rows, cols;
    cout << "Кількість рядків і стовпців: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0) {
        cout << "Некоректні розміри матриці\n";
        return 1;
    }

    cout << "Елементи матриці (" << rows * cols << "):\n";
    Matrix m = readMatrix(rows, cols);

    cout << "\nМатриця:\n";
    printMatrix(m);

    vector<int> flat;
    for_each(m.begin(), m.end(), [&flat](const vector<int>& row) {
        copy(row.begin(), row.end(), back_inserter(flat));
    });

    auto first = find_if(flat.begin(), flat.end(), isPositive);
    auto second = (first == flat.end())
        ? flat.end()
        : find_if(next(first), flat.end(), isPositive);

    if (second == flat.end()) {
        cout << "\nУ матриці менше двох додатних елементів\n";
        return 0;
    }

    int p1 = static_cast<int>(distance(flat.begin(), first));
    int p2 = static_cast<int>(distance(flat.begin(), second));
    int sum = accumulate(next(first), second, 0);

    cout << "\nПерший додатний: " << *first
         << " [" << p1 / cols + 1 << "][" << p1 % cols + 1 << "]\n";
    cout << "Другий додатний: " << *second
         << " [" << p2 / cols + 1 << "][" << p2 % cols + 1 << "]\n";
    cout << "Сума елементів між ними: " << sum << '\n';

    return 0;
}