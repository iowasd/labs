#pragma once

#include "hash_table.h"

using namespace std;

// Хеш-таблица с разрешением коллизий методом цепочек
class ChainHashTable : public HashTable {
public:
    ChainHashTable();
    ~ChainHashTable() override;

    // Копирование запрещено: таблица сама управляет памятью
    ChainHashTable(const ChainHashTable&) = delete;
    ChainHashTable& operator=(const ChainHashTable&) = delete;

    bool Insert(const string& key, const string& value) override;
    bool Get(const string& key, string& value) const override;
    bool Remove(const string& key) override;
    int Size() const override;
    string ToString() const override;

    void SaveBinary(ostream& out) const override;
    bool LoadBinary(istream& in) override;
    void SaveText(ostream& out) const override;
    bool LoadText(istream& in) override;

    int Capacity() const;
    void Clear();

private:
    struct Node {
        string key;
        string value;
        Node* next;
    };

    Node** buckets;
    int capacity;
    int size;

    Node* Find(const string& key) const;
    void Grow();
};
