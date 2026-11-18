// Демонстрация двусвязного списка: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "dlist.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const DList& list) {
    for (const char* value : {"b", "c d", "zzz"}) {
        cout << "  Contains(\"" << value << "\") -> " << (list.Contains(value) ? "true" : "false") << '\n';
    }
    string found;
    if (list.Get(1, found)) {
        cout << "  Get(1) -> " << found << '\n';
    }
    if (list.Back(found)) {
        cout << "  Back() -> " << found << '\n';
    }
}

}  // namespace

int main() {
    DList list;
    list.PushBack("b");
    list.PushBack("c d");
    list.PushFront("a");
    cout << "DList: " << list.ToString() << '\n';

    // Текстовый формат
    if (!list.SaveTextFile("dlist.txt")) {
        cout << "ERROR: cannot write dlist.txt" << '\n';
        return 1;
    }
    DList fromText;
    if (fromText.LoadTextFile("dlist.txt")) {
        cout << "DList from dlist.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load dlist.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("dlist.bin", ios::binary);
        list.SaveBinary(out);
    }
    DList fromBinary;
    ifstream in("dlist.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "DList from dlist.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load dlist.bin" << '\n';
    }
    return 0;
}
