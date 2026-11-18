#pragma once

#include <istream>
#include <ostream>
#include <string>

using namespace std;

// Односвязный список строк с указателями на голову и хвост
class FList {
public:
    FList();
    ~FList();

    // Копирование запрещено: список сам управляет памятью
    FList(const FList&) = delete;
    FList& operator=(const FList&) = delete;

    void PushFront(const string& value);
    void PushBack(const string& value);
    bool InsertBefore(const string& target, const string& value);
    bool InsertAfter(const string& target, const string& value);

    bool PopFront(string& value);
    bool PopBack(string& value);
    bool RemoveBefore(const string& target);
    bool RemoveAfter(const string& target);
    bool RemoveValue(const string& value);

    bool Contains(const string& value) const;
    bool Get(int index, string& value) const;
    bool Front(string& value) const;
    int Size() const;
    bool Empty() const;
    void Clear();

    string ToString() const;
    string ToStringReverse() const;

    void SaveBinary(ostream& out) const;
    bool LoadBinary(istream& in);

    // Текстовый формат и работа с файлами по имени
    void SaveText(ostream& out) const;
    bool LoadText(istream& in);
    bool SaveTextFile(const string& path) const;
    bool LoadTextFile(const string& path);

private:
    struct Node {
        string data;
        Node* next;
    };

    Node* head;
    Node* tail;
    int size;

    Node* Find(const string& value) const;
    Node* FindPrev(const Node* node) const;
};
