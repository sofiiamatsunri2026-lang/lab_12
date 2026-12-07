#include <iostream>
#include <fstream>
using namespace std;

// створення бінарного файлу цілих чисел (числа вводяться з клавіатури)
void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);      // відкрили файл для запису

    int n, x;
    cout << "how many numbers: "; cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "enter number " << i + 1 << ": "; cin >> x;
        fout.write((char*)&x, sizeof(x));   // записали число у файл
    }
}

// виведення вмісту бінарного файлу на екран
// повертає false, якщо файл не вдалося відкрити
bool PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);       // відкрили файл для зчитування
    if (!fin.is_open())
        return false;

    int x;
    while (fin.read((char*)&x, sizeof(x)))  // поки можна прочитати число
        cout << x << " ";
    cout << endl;
    return true;
}

// запис у файл gname сум: перша непарна, сума перших двох непарних, ...
// повертає кількість записаних чисел або -1, якщо файл fname не відкрився
int ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);         // файл для зчитування
    if (!f.is_open())
        return -1;
    ofstream g(gname, ios::binary);         // файл для запису

    int x;
    int sum = 0;                            // сума непарних, знайдених досі
    int count = 0;                          // кількість записаних сум
    while (f.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)                     // якщо число непарне
        {
            sum += x;                       // додаємо його до суми
            g.write((char*)&sum, sizeof(sum)); // записуємо поточну суму
            count++;
        }
    }
    return count;
}

int main()
{
    char fname[100];                        // ім'я першого файлу
    cout << "enter file name 1: "; cin >> fname;

    CreateBIN(fname);                       // сформували файл
    cout << "file 1: ";
    PrintBIN(fname);                        // вивели його вміст

    char gname[100];                        // ім'я другого файлу
    cout << "enter file name 2: "; cin >> gname;

    ProcessBIN(fname, gname);               // сформували результуючий файл
    cout << "file 2: ";
    PrintBIN(gname);                        // вивели його вміст

    return 0;
}