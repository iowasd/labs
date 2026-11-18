// Демонстрация хеш-таблицы с цепочками: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "chain_hash_table.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const ChainHashTable& table) {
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
    ChainHashTable table;
    table.Insert("one", "1");
    table.Insert("two", "2");
    table.Insert("three words", "3");
    cout << "ChainHashTable: " << table.ToString() << '\n';

    // Текстовый формат
    if (!table.SaveTextFile("chain.txt")) {
        cout << "ERROR: cannot write chain.txt" << '\n';
        return 1;
    }
    ChainHashTable fromText;
    if (fromText.LoadTextFile("chain.txt")) {
        cout << "ChainHashTable from chain.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load chain.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("chain.bin", ios::binary);
        table.SaveBinary(out);
    }
    ChainHashTable fromBinary;
    ifstream in("chain.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "ChainHashTable from chain.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load chain.bin" << '\n';
    }
    return 0;
}
