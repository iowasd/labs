#include "array.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string ARRAY_MAGIC = "ARR1";

Array::Array() : data(new string[4]), size(0), capacity(4) {}

Array::~Array() {
    delete[] data;
}

// Удвоение ёмкости с переносом элементов
void Array::Grow() {
    int newCapacity = capacity * 2;
    auto* bigger = new string[newCapacity];
    for (int i = 0; i < size; i++) {
        bigger[i] = data[i];
    }
    delete[] data;
    data = bigger;
    capacity = newCapacity;
}

// Добавление в конец: O(1) амортизированно
void Array::PushBack(const string& value) {
    if (size == capacity) {
        Grow();
    }
    data[size] = value;
    size++;
}

// Вставка по индексу со сдвигом хвоста вправо: O(n); index == size — вставка в конец
bool Array::Insert(int index, const string& value) {
    if (index < 0 || index > size) {
        return false;
    }
    if (size == capacity) {
        Grow();
    }
    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    size++;
    return true;
}

bool Array::Get(int index, string& value) const {
    if (index < 0 || index >= size) {
        return false;
    }
    value = data[index];
    return true;
}

bool Array::Set(int index, const string& value) {
    if (index < 0 || index >= size) {
        return false;
    }
    data[index] = value;
    return true;
}

// Удаление по индексу со сдвигом хвоста влево: O(n)
bool Array::Remove(int index) {
    if (index < 0 || index >= size) {
        return false;
    }
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
    return true;
}

int Array::Size() const {
    return size;
}

int Array::Capacity() const {
    return capacity;
}

bool Array::Empty() const {
    return size == 0;
}

void Array::Clear() {
    size = 0;
}

// Элементы через пробел в квадратных скобках: [a b c]
string Array::ToString() const {
    string result = "[";
    for (int i = 0; i < size; i++) {
        if (i > 0) {
            result += " ";
        }
        result += data[i];
    }
    return result + "]";
}

// Формат: сигнатура ARR1, число элементов, строки
void Array::SaveBinary(ostream& out) const {
    WriteMagic(out, ARRAY_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    for (int i = 0; i < size; i++) {
        WriteString(out, data[i]);
    }
}

bool Array::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, ARRAY_MAGIC) || !ReadU32(in, count)) {
        return false;
    }
    Clear();
    for (uint32_t i = 0; i < count; i++) {
        string value;
        if (!ReadString(in, value)) {
            return false;
        }
        PushBack(value);
    }
    return true;
}

// Текстовый формат: первая строка "Array количество", дальше по элементу на строку
void Array::SaveText(ostream& out) const {
    out << "Array " << size << '\n';
    for (int i = 0; i < size; i++) {
        out << data[i] << '\n';
    }
}

bool Array::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "Array" || count < 0) {
        return false;
    }
    string rest;
    getline(in, rest);  // дочитываем конец строки с заголовком
    Clear();
    for (int i = 0; i < count; i++) {
        string value;
        if (!getline(in, value)) {
            return false;
        }
        PushBack(value);
    }
    return true;
}

bool Array::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool Array::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
