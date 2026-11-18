#pragma once

#include <istream>
#include <ostream>
#include <string>

using namespace std;

// АВЛ-дерево целых чисел: высоты поддеревьев любого узла отличаются не более чем на 1
class AvlTree {
public:
    AvlTree();
    ~AvlTree();

    // Копирование запрещено: дерево само управляет памятью
    AvlTree(const AvlTree&) = delete;
    AvlTree& operator=(const AvlTree&) = delete;

    bool Insert(int value);
    bool Remove(int value);
    bool Contains(int value) const;
    int Size() const;
    int Height() const;
    bool Empty() const;
    void Clear();

    // Обходы возвращают значения через пробел
    string InOrder() const;
    string PreOrder() const;
    string PostOrder() const;
    string LevelOrder() const;

    void SaveBinary(ostream& out) const;
    bool LoadBinary(istream& in);

    // Текстовый формат (как в ЛР1): одна строка "AvlTree количество значения"
    void SaveText(ostream& out) const;
    bool LoadText(istream& in);
    bool SaveTextFile(const string& path) const;
    bool LoadTextFile(const string& path);

private:
    struct Node {
        int data;
        int height;
        Node* left;
        Node* right;

        explicit Node(int value) : data(value), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int size;

    static int HeightOf(const Node* node);
    static void UpdateHeight(Node* node);
    static int BalanceFactor(const Node* node);
    static Node* RotateLeft(Node* node);
    static Node* RotateRight(Node* node);
    static Node* Balance(Node* node);
    static Node* InsertNode(Node* node, int value, bool& inserted);
    static Node* RemoveNode(Node* node, int value, bool& removed);
    static Node* RemoveMin(Node* node, Node*& minimum);
    static void FreeNode(Node* node);
    static void WalkIn(const Node* node, string& result);
    static void WalkPre(const Node* node, string& result);
    static void WalkPost(const Node* node, string& result);
    static void Append(string& result, int value);
    static void WritePre(const Node* node, ostream& out);
};
