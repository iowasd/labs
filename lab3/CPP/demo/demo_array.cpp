// Демонстрация динамического массива: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "array.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const Array& array) {
    string value;
    for (int index : {1, 10}) {
        if (array.Get(index, value)) {
            cout << "  Get(" << index << ") -> " << value << '\n';
        } else {
            cout << "  Get(" << index << ") -> not found" << '\n';
        }
    }
}

}  // namespace

int main() {
    Array array;
    array.PushBack("a");
    array.PushBack("b c");
    array.PushBack("d");
    cout << "Array: " << array.ToString() << '\n';

    // Текстовый формат
    if (!array.SaveTextFile("array.txt")) {
        cout << "ERROR: cannot write array.txt" << '\n';
        return 1;
    }
    Array fromText;
    if (fromText.LoadTextFile("array.txt")) {
        cout << "Array from array.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load array.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("array.bin", ios::binary);
        array.SaveBinary(out);
    }
    Array fromBinary;
    ifstream in("array.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "Array from array.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load array.bin" << '\n';
    }
    return 0;
}
