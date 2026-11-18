#include "chain_hash_table.h"

#include "binary_io.h"

using namespace std;

const string CHAIN_MAGIC = "CHT1";

ChainHashTable::ChainHashTable() : buckets(new Node*[8]()), capacity(8), size(0) {}

ChainHashTable::~ChainHashTable() {
    Clear();
    delete[] buckets;
}

// Удаление всех узлов; массив корзин остаётся
void ChainHashTable::Clear() {
    for (int i = 0; i < capacity; i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}

ChainHashTable::Node* ChainHashTable::Find(const string& key) const {
    for (Node* current = buckets[HashDivision(key, capacity)]; current != nullptr; current = current->next) {
        if (current->key == key) {
            return current;
        }
    }
    return nullptr;
}

// Удвоение числа корзин; узлы перевешиваются в новые корзины без копирования строк
void ChainHashTable::Grow() {
    int bigger = capacity * 2;
    auto** moved = new Node*[bigger]();
    for (int i = 0; i < capacity; i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            int index = HashDivision(current->key, bigger);
            current->next = moved[index];
            moved[index] = current;
            current = next;
        }
    }
    delete[] buckets;
    buckets = moved;
    capacity = bigger;
}

bool ChainHashTable::Insert(const string& key, const string& value) {
    Node* found = Find(key);
    if (found != nullptr) {
        found->value = value;
        return false;
    }
    // Коэффициент заполнения не превышает 1
    if (size + 1 > capacity) {
        Grow();
    }
    int index = HashDivision(key, capacity);
    buckets[index] = new Node{key, value, buckets[index]};
    size++;
    return true;
}

bool ChainHashTable::Get(const string& key, string& value) const {
    Node* found = Find(key);
    if (found == nullptr) {
        return false;
    }
    value = found->value;
    return true;
}

bool ChainHashTable::Remove(const string& key) {
    int index = HashDivision(key, capacity);
    Node* prev = nullptr;
    for (Node* current = buckets[index]; current != nullptr; current = current->next) {
        if (current->key == key) {
            if (prev == nullptr) {
                buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
    }
    return false;
}

int ChainHashTable::Size() const {
    return size;
}

int ChainHashTable::Capacity() const {
    return capacity;
}

// Пары в порядке обхода корзин: {k1: v1, k2: v2}
string ChainHashTable::ToString() const {
    string result = "{";
    for (int i = 0; i < capacity; i++) {
        for (Node* current = buckets[i]; current != nullptr; current = current->next) {
            if (result.size() > 1) {
                result += ", ";
            }
            result += current->key + ": " + current->value;
        }
    }
    return result + "}";
}

void ChainHashTable::SaveBinary(ostream& out) const {
    WriteMagic(out, CHAIN_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    for (int i = 0; i < capacity; i++) {
        for (Node* current = buckets[i]; current != nullptr; current = current->next) {
            WriteString(out, current->key);
            WriteString(out, current->value);
        }
    }
}

bool ChainHashTable::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, CHAIN_MAGIC) || !ReadU32(in, count)) {
        return false;
    }
    Clear();
    for (uint32_t i = 0; i < count; i++) {
        string key;
        string value;
        if (!ReadString(in, key) || !ReadString(in, value)) {
            return false;
        }
        Insert(key, value);
    }
    return true;
}

// Текстовый формат: первая строка "ChainHashTable количество",
// дальше на каждую пару две строки: ключ и значение
void ChainHashTable::SaveText(ostream& out) const {
    out << "ChainHashTable " << size << '\n';
    for (int i = 0; i < capacity; i++) {
        for (Node* current = buckets[i]; current != nullptr; current = current->next) {
            out << current->key << '\n' << current->value << '\n';
        }
    }
}

bool ChainHashTable::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "ChainHashTable" || count < 0) {
        return false;
    }
    string rest;
    getline(in, rest);  // дочитываем конец строки с заголовком
    Clear();
    for (int i = 0; i < count; i++) {
        string key;
        string value;
        if (!getline(in, key) || !getline(in, value)) {
            return false;
        }
        Insert(key, value);
    }
    return true;
}
