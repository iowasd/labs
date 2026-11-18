#include "dlist.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string DLIST_MAGIC = "DLS1";

DList::DList() : head(nullptr), tail(nullptr), size(0) {}

DList::~DList() {
    Clear();
}

DList::Node* DList::Find(const string& value) const {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data == value) {
            return current;
        }
    }
    return nullptr;
}

// Отвязывание узла за O(1): соседи знают друг о друге через prev и next
void DList::Unlink(Node* node) {
    if (node->prev == nullptr) {
        head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next == nullptr) {
        tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    delete node;
    size--;
}

void DList::PushFront(const string& value) {
    Node* node = new Node{value, nullptr, head};
    if (head == nullptr) {
        tail = node;
    } else {
        head->prev = node;
    }
    head = node;
    size++;
}

void DList::PushBack(const string& value) {
    Node* node = new Node{value, tail, nullptr};
    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    size++;
}

bool DList::InsertBefore(const string& target, const string& value) {
    Node* node = Find(target);
    if (node == nullptr) {
        return false;
    }
    if (node == head) {
        PushFront(value);
        return true;
    }
    Node* inserted = new Node{value, node->prev, node};
    node->prev->next = inserted;
    node->prev = inserted;
    size++;
    return true;
}

bool DList::InsertAfter(const string& target, const string& value) {
    Node* node = Find(target);
    if (node == nullptr) {
        return false;
    }
    if (node == tail) {
        PushBack(value);
        return true;
    }
    Node* inserted = new Node{value, node, node->next};
    node->next->prev = inserted;
    node->next = inserted;
    size++;
    return true;
}

bool DList::PopFront(string& value) {
    if (head == nullptr) {
        return false;
    }
    value = head->data;
    Unlink(head);
    return true;
}

// В отличие от односвязного списка удаление хвоста — O(1)
bool DList::PopBack(string& value) {
    if (tail == nullptr) {
        return false;
    }
    value = tail->data;
    Unlink(tail);
    return true;
}

bool DList::RemoveBefore(const string& target) {
    Node* node = Find(target);
    if (node == nullptr || node->prev == nullptr) {
        return false;
    }
    Unlink(node->prev);
    return true;
}

bool DList::RemoveAfter(const string& target) {
    Node* node = Find(target);
    if (node == nullptr || node->next == nullptr) {
        return false;
    }
    Unlink(node->next);
    return true;
}

bool DList::RemoveValue(const string& value) {
    Node* node = Find(value);
    if (node == nullptr) {
        return false;
    }
    Unlink(node);
    return true;
}

bool DList::Contains(const string& value) const {
    return Find(value) != nullptr;
}

bool DList::Get(int index, string& value) const {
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

bool DList::Front(string& value) const {
    if (head == nullptr) {
        return false;
    }
    value = head->data;
    return true;
}

bool DList::Back(string& value) const {
    if (tail == nullptr) {
        return false;
    }
    value = tail->data;
    return true;
}

int DList::Size() const {
    return size;
}

bool DList::Empty() const {
    return size == 0;
}

void DList::Clear() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size = 0;
}

string DList::ToString() const {
    string result = "[";
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current != head) {
            result += " ";
        }
        result += current->data;
    }
    return result + "]";
}

// Обратный обход по ссылкам prev от хвоста
string DList::ToStringReverse() const {
    string result = "[";
    for (Node* current = tail; current != nullptr; current = current->prev) {
        if (current != tail) {
            result += " ";
        }
        result += current->data;
    }
    return result + "]";
}

void DList::SaveBinary(ostream& out) const {
    WriteMagic(out, DLIST_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    for (Node* current = head; current != nullptr; current = current->next) {
        WriteString(out, current->data);
    }
}

bool DList::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, DLIST_MAGIC) || !ReadU32(in, count)) {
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

// Текстовый формат: первая строка "DList количество", дальше по элементу на строку
void DList::SaveText(ostream& out) const {
    out << "DList " << size << '\n';
    for (Node* current = head; current != nullptr; current = current->next) {
        out << current->data << '\n';
    }
}

bool DList::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "DList" || count < 0) {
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

bool DList::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool DList::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
