#include "flist.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string FLIST_MAGIC = "FLS1";

FList::FList() : head(nullptr), tail(nullptr), size(0) {}

FList::~FList() {
    Clear();
}

FList::Node* FList::Find(const string& value) const {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data == value) {
            return current;
        }
    }
    return nullptr;
}

// Предыдущий узел ищется проходом от головы: ссылки назад нет
FList::Node* FList::FindPrev(const Node* node) const {
    if (node == head) {
        return nullptr;
    }
    Node* current = head;
    while (current != nullptr && current->next != node) {
        current = current->next;
    }
    return current;
}

void FList::PushFront(const string& value) {
    head = new Node{value, head};
    if (tail == nullptr) {
        tail = head;
    }
    size++;
}

void FList::PushBack(const string& value) {
    Node* node = new Node{value, nullptr};
    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    size++;
}

bool FList::InsertBefore(const string& target, const string& value) {
    Node* node = Find(target);
    if (node == nullptr) {
        return false;
    }
    if (node == head) {
        PushFront(value);
        return true;
    }
    Node* prev = FindPrev(node);
    prev->next = new Node{value, node};
    size++;
    return true;
}

bool FList::InsertAfter(const string& target, const string& value) {
    Node* node = Find(target);
    if (node == nullptr) {
        return false;
    }
    node->next = new Node{value, node->next};
    if (node == tail) {
        tail = node->next;
    }
    size++;
    return true;
}

bool FList::PopFront(string& value) {
    if (head == nullptr) {
        return false;
    }
    Node* old = head;
    value = old->data;
    head = old->next;
    if (head == nullptr) {
        tail = nullptr;
    }
    delete old;
    size--;
    return true;
}

// Удаление хвоста: O(n), так как нужен предпоследний узел
bool FList::PopBack(string& value) {
    if (tail == nullptr) {
        return false;
    }
    if (head == tail) {
        return PopFront(value);
    }
    Node* prev = FindPrev(tail);
    value = tail->data;
    delete tail;
    prev->next = nullptr;
    tail = prev;
    size--;
    return true;
}

bool FList::RemoveBefore(const string& target) {
    Node* node = Find(target);
    if (node == nullptr || node == head) {
        return false;
    }
    Node* victim = FindPrev(node);
    if (victim == head) {
        string removed;
        return PopFront(removed);
    }
    Node* before = FindPrev(victim);
    before->next = node;
    delete victim;
    size--;
    return true;
}

bool FList::RemoveAfter(const string& target) {
    Node* node = Find(target);
    if (node == nullptr || node->next == nullptr) {
        return false;
    }
    Node* victim = node->next;
    node->next = victim->next;
    if (victim == tail) {
        tail = node;
    }
    delete victim;
    size--;
    return true;
}

bool FList::RemoveValue(const string& value) {
    Node* node = Find(value);
    if (node == nullptr) {
        return false;
    }
    if (node == head) {
        string removed;
        return PopFront(removed);
    }
    Node* prev = FindPrev(node);
    prev->next = node->next;
    if (node == tail) {
        tail = prev;
    }
    delete node;
    size--;
    return true;
}

bool FList::Contains(const string& value) const {
    return Find(value) != nullptr;
}

bool FList::Get(int index, string& value) const {
    if (index < 0 || index >= size) {
        return false;
    }
    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    value = current->data;
    return true;
}

bool FList::Front(string& value) const {
    if (head == nullptr) {
        return false;
    }
    value = head->data;
    return true;
}

int FList::Size() const {
    return size;
}

bool FList::Empty() const {
    return size == 0;
}

void FList::Clear() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size = 0;
}

string FList::ToString() const {
    string result = "[";
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current != head) {
            result += " ";
        }
        result += current->data;
    }
    return result + "]";
}

// Обратный порядок: каждый следующий элемент вставляется в начало строки
string FList::ToStringReverse() const {
    string result;
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current != head) {
            result.insert(0, " ");
        }
        result.insert(0, current->data);
    }
    return "[" + result + "]";
}

void FList::SaveBinary(ostream& out) const {
    WriteMagic(out, FLIST_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    for (Node* current = head; current != nullptr; current = current->next) {
        WriteString(out, current->data);
    }
}

bool FList::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, FLIST_MAGIC) || !ReadU32(in, count)) {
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

// Текстовый формат: первая строка "FList количество", дальше по элементу на строку
void FList::SaveText(ostream& out) const {
    out << "FList " << size << '\n';
    for (Node* current = head; current != nullptr; current = current->next) {
        out << current->data << '\n';
    }
}

bool FList::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "FList" || count < 0) {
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

bool FList::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool FList::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
