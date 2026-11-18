#include "cuckoo_hash_table.h"

#include "binary_io.h"

using namespace std;

const string CUCKOO_MAGIC = "CKT1";

CuckooHashTable::CuckooHashTable()
    : first(new Slot[8]()), second(new Slot[8]()), capacity(8), size(0), rehashes(0) {}

CuckooHashTable::~CuckooHashTable() {
    delete[] first;
    delete[] second;
}

void CuckooHashTable::Clear() {
    for (int i = 0; i < capacity; i++) {
        first[i].used = false;
        second[i].used = false;
    }
    size = 0;
}

// Первый массив адресуется методом деления, второй — методом умножения.
// Проверяются ровно две ячейки, поэтому поиск — O(1) в худшем случае
CuckooHashTable::Slot* CuckooHashTable::Find(const string& key) const {
    Slot* slot = &first[HashDivision(key, capacity)];
    if (slot->used && slot->key == key) {
        return slot;
    }
    slot = &second[HashMultiplication(key, capacity)];
    if (slot->used && slot->key == key) {
        return slot;
    }
    return nullptr;
}

// Вставка с вытеснениями: занятую ячейку освобождает её жилец, переходя в другой массив.
// Если за 32 шага место не нашлось — цикл, ключ без места остаётся в key/value
bool CuckooHashTable::Place(string& key, string& value) {
    bool inFirst = true;
    for (int step = 0; step < 32; step++) {
        Slot& slot = inFirst ? first[HashDivision(key, capacity)] : second[HashMultiplication(key, capacity)];
        if (!slot.used) {
            slot.used = true;
            slot.key = key;
            slot.value = value;
            return true;
        }
        swap(slot.key, key);
        swap(slot.value, value);
        inFirst = !inFirst;
    }
    return false;
}

// Перестроение: массивы вдвое больше, все ключи вставляются заново
void CuckooHashTable::Grow() {
    Slot* oldFirst = first;
    Slot* oldSecond = second;
    int oldCapacity = capacity;
    capacity *= 2;
    first = new Slot[capacity]();
    second = new Slot[capacity]();
    size = 0;
    rehashes++;
    for (int i = 0; i < oldCapacity; i++) {
        if (oldFirst[i].used) {
            Insert(oldFirst[i].key, oldFirst[i].value);
        }
        if (oldSecond[i].used) {
            Insert(oldSecond[i].key, oldSecond[i].value);
        }
    }
    delete[] oldFirst;
    delete[] oldSecond;
}

bool CuckooHashTable::Insert(const string& key, const string& value) {
    Slot* found = Find(key);
    if (found != nullptr) {
        found->value = value;
        return false;
    }
    // Заполнение двух массивов держится не выше 40 %
    if ((size + 1) * 5 > capacity * 4) {
        Grow();
    }
    string currentKey = key;
    string currentValue = value;
    while (!Place(currentKey, currentValue)) {
        Grow();
    }
    size++;
    return true;
}

bool CuckooHashTable::Get(const string& key, string& value) const {
    Slot* found = Find(key);
    if (found == nullptr) {
        return false;
    }
    value = found->value;
    return true;
}

bool CuckooHashTable::Remove(const string& key) {
    Slot* found = Find(key);
    if (found == nullptr) {
        return false;
    }
    found->used = false;
    size--;
    return true;
}

int CuckooHashTable::Size() const {
    return size;
}

int CuckooHashTable::Capacity() const {
    return capacity;
}

int CuckooHashTable::RehashCount() const {
    return rehashes;
}

string CuckooHashTable::ToString() const {
    string result = "{";
    for (int i = 0; i < capacity; i++) {
        if (first[i].used) {
            if (result.size() > 1) {
                result += ", ";
            }
            result += first[i].key + ": " + first[i].value;
        }
    }
    for (int i = 0; i < capacity; i++) {
        if (second[i].used) {
            if (result.size() > 1) {
                result += ", ";
            }
            result += second[i].key + ": " + second[i].value;
        }
    }
    return result + "}";
}

void CuckooHashTable::SaveBinary(ostream& out) const {
    WriteMagic(out, CUCKOO_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    for (int i = 0; i < capacity; i++) {
        if (first[i].used) {
            WriteString(out, first[i].key);
            WriteString(out, first[i].value);
        }
        if (second[i].used) {
            WriteString(out, second[i].key);
            WriteString(out, second[i].value);
        }
    }
}

bool CuckooHashTable::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, CUCKOO_MAGIC) || !ReadU32(in, count)) {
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

// Текстовый формат: первая строка "CuckooHashTable количество",
// дальше на каждую пару две строки: ключ и значение
void CuckooHashTable::SaveText(ostream& out) const {
    out << "CuckooHashTable " << size << '\n';
    for (int i = 0; i < capacity; i++) {
        if (first[i].used) {
            out << first[i].key << '\n' << first[i].value << '\n';
        }
        if (second[i].used) {
            out << second[i].key << '\n' << second[i].value << '\n';
        }
    }
}

bool CuckooHashTable::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "CuckooHashTable" || count < 0) {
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
