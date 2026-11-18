// Демонстрация односвязного списка: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "flist.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const FList& list) {
    for (const char* value : {"b", "c d", "zzz"}) {
        cout << "  Contains(\"" << value << "\") -> " << (list.Contains(value) ? "true" : "false") << '\n';
    }
    string found;
    if (list.Get(1, found)) {
        cout << "  Get(1) -> " << found << '\n';
    }
}

}  // namespace

int main() {
    FList list;
    list.PushBack("b");
    list.PushBack("c d");
    list.PushFront("a");
    cout << "FList: " << list.ToString() << '\n';

    // Текстовый формат
    if (!list.SaveTextFile("flist.txt")) {
        cout << "ERROR: cannot write flist.txt" << '\n';
        return 1;
    }
    FList fromText;
    if (fromText.LoadTextFile("flist.txt")) {
        cout << "FList from flist.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load flist.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("flist.bin", ios::binary);
        list.SaveBinary(out);
    }
    FList fromBinary;
    ifstream in("flist.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "FList from flist.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load flist.bin" << '\n';
    }
    return 0;
}
