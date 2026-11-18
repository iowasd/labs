#include "hash_table.h"

#include <fstream>

using namespace std;

bool HashTable::Contains(const string& key) const {
    string value;
    return Get(key, value);
}

unsigned long long HashTable::KeyCode(const string& key) {
    unsigned long long code = 0;
    for (char symbol : key) {
        code = code * 131 + static_cast<unsigned char>(symbol);
    }
    return code;
}

// Метод деления: остаток от деления кода на размер таблицы
int HashTable::HashDivision(const string& key, int tableSize) {
    return static_cast<int>(KeyCode(key) % static_cast<unsigned long long>(tableSize));
}

// Метод умножения: дробная часть произведения кода на (sqrt(5) - 1) / 2
int HashTable::HashMultiplication(const string& key, int tableSize) {
    const long double golden = 0.6180339887498948482L;
    long double product = static_cast<long double>(KeyCode(key) % 1000000007ULL) * golden;
    long double fraction = product - static_cast<long double>(static_cast<unsigned long long>(product));
    int index = static_cast<int>(fraction * tableSize);
    if (index >= tableSize) {
        index = tableSize - 1;
    }
    return index;
}

// Работа с файлами написана один раз для всех таблиц:
// открываем файл и вызываем виртуальный SaveText / LoadText нужной таблицы
bool HashTable::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool HashTable::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
