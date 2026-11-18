#pragma once

#include <istream>
#include <ostream>
#include <string>

using namespace std;

// Интерфейс хеш-таблицы «строка → строка».
// Абстрактный класс: методы с = 0 реализуют наследники, объект HashTable создать нельзя
class HashTable {
public:
    HashTable() = default;
    virtual ~HashTable() = default;

    // Копирование запрещено: наследники сами управляют памятью
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // true, если ключ новый; для существующего ключа значение заменяется
    virtual bool Insert(const string& key, const string& value) = 0;
    virtual bool Get(const string& key, string& value) const = 0;
    virtual bool Remove(const string& key) = 0;
    virtual int Size() const = 0;
    virtual string ToString() const = 0;

    virtual void SaveBinary(ostream& out) const = 0;
    virtual bool LoadBinary(istream& in) = 0;
    virtual void SaveText(ostream& out) const = 0;
    virtual bool LoadText(istream& in) = 0;

    // Общая для всех наследников реализация через виртуальный Get
    bool Contains(const string& key) const;

    // Сохранение и загрузка текстового файла по имени, одна реализация на все таблицы
    bool SaveTextFile(const string& path) const;
    bool LoadTextFile(const string& path);

protected:
    // Код строки по схеме Горнера и две функции сведения к номеру ячейки
    static unsigned long long KeyCode(const string& key);
    static int HashDivision(const string& key, int tableSize);
    static int HashMultiplication(const string& key, int tableSize);
};
