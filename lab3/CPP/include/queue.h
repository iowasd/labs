#pragma once

#include <istream>
#include <ostream>
#include <string>

#include "flist.h"

using namespace std;

// Очередь (FIFO) на односвязном списке: добавление в хвост, извлечение из головы
class Queue {
public:
    void Push(const string& value);
    bool Pop(string& value);
    bool Front(string& value) const;
    int Size() const;
    bool Empty() const;
    void Clear();
    string ToString() const;

    void SaveBinary(ostream& out) const;
    bool LoadBinary(istream& in);

    // Текстовый формат и работа с файлами по имени
    void SaveText(ostream& out) const;
    bool LoadText(istream& in);
    bool SaveTextFile(const string& path) const;
    bool LoadTextFile(const string& path);

private:
    FList items;
};
