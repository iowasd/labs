#pragma once

#include <istream>
#include <ostream>
#include <string>

using namespace std;

// Динамический массив строк: при заполнении ёмкость удваивается
class Array {
public:
    Array();
    ~Array();

    // Копирование запрещено: массив сам управляет памятью
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void PushBack(const string& value);
    bool Insert(int index, const string& value);
    bool Get(int index, string& value) const;
    bool Set(int index, const string& value);
    bool Remove(int index);

    int Size() const;
    int Capacity() const;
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
    string* data;
    int size;
    int capacity;

    void Grow();
};
