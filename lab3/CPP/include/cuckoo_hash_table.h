#pragma once

#include "hash_table.h"

using namespace std;

// Хеш-таблица кукушки: два массива ячеек, ключ лежит в одной из двух своих ячеек
class CuckooHashTable : public HashTable {
public:
    CuckooHashTable();
    ~CuckooHashTable() override;

    // Копирование запрещено: таблица сама управляет памятью
    CuckooHashTable(const CuckooHashTable&) = delete;
    CuckooHashTable& operator=(const CuckooHashTable&) = delete;

    bool Insert(const string& key, const string& value) override;
    bool Get(const string& key, string& value) const override;
    bool Remove(const string& key) override;
    int Size() const override;
    string ToString() const override;

    void SaveBinary(ostream& out) const override;
    bool LoadBinary(istream& in) override;
    void SaveText(ostream& out) const override;
    bool LoadText(istream& in) override;

    // Размер каждого из двух массивов и число перестроений таблицы
    int Capacity() const;
    int RehashCount() const;
    void Clear();

private:
    struct Slot {
        bool used = false;
        string key;
        string value;
    };

    Slot* first;
    Slot* second;
    int capacity;
    int size;
    int rehashes;

    Slot* Find(const string& key) const;
    bool Place(string& key, string& value);
    void Grow();
};
