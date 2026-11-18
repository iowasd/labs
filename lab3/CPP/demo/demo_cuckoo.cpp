// Демонстрация хеш-таблицы с хешированием кукушки: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "cuckoo_hash_table.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const CuckooHashTable& table) {
    string value;
    for (const char* key : {"two", "three words", "zzz"}) {
        if (table.Get(key, value)) {
            cout << "  Get(\"" << key << "\") -> " << value << '\n';
        } else {
            cout << "  Get(\"" << key << "\") -> not found" << '\n';
        }
    }
    cout << "  Contains(\"one\") -> " << (table.Contains("one") ? "true" : "false") << '\n';
}

}  // namespace

int main() {
    CuckooHashTable table;
    table.Insert("one", "1");
    table.Insert("two", "2");
    table.Insert("three words", "3");
    cout << "CuckooHashTable: " << table.ToString() << '\n';

    // Текстовый формат
    if (!table.SaveTextFile("cuckoo.txt")) {
        cout << "ERROR: cannot write cuckoo.txt" << '\n';
        return 1;
    }
    CuckooHashTable fromText;
    if (fromText.LoadTextFile("cuckoo.txt")) {
        cout << "CuckooHashTable from cuckoo.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load cuckoo.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("cuckoo.bin", ios::binary);
        table.SaveBinary(out);
    }
    CuckooHashTable fromBinary;
    ifstream in("cuckoo.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "CuckooHashTable from cuckoo.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load cuckoo.bin" << '\n';
    }
    return 0;
}
