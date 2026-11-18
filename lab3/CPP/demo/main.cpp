// Демонстрация: работа структур, полиморфизм через HashTable& и бинарная сериализация
#include <fstream>
#include <iostream>
#include <string>

#include "array.h"
#include "avl_tree.h"
#include "chain_hash_table.h"
#include "cuckoo_hash_table.h"
#include "dlist.h"
#include "flist.h"
#include "queue.h"
#include "stack.h"

using namespace std;

namespace {

// Одна функция для любой реализации: вызовы идут через таблицу виртуальных функций
void FillTable(HashTable& table) {
    table.Insert("one", "1");
    table.Insert("two", "2");
    table.Insert("three", "3");
}

}  // namespace

int main() {
    Array array;
    FList flist;
    DList dlist;
    Stack stack;
    Queue queue;
    for (const char* value : {"a", "b", "c"}) {
        array.PushBack(value);
        flist.PushBack(value);
        dlist.PushBack(value);
        stack.Push(value);
        queue.Push(value);
    }
    cout << "Array: " << array.ToString() << '\n';
    cout << "FList: " << flist.ToString() << " reverse " << flist.ToStringReverse() << '\n';
    cout << "DList: " << dlist.ToString() << " reverse " << dlist.ToStringReverse() << '\n';
    cout << "Stack: " << stack.ToString() << '\n';
    cout << "Queue: " << queue.ToString() << '\n';

    ChainHashTable chain;
    CuckooHashTable cuckoo;
    FillTable(chain);
    FillTable(cuckoo);
    cout << "Chain: " << chain.ToString() << '\n';
    cout << "Cuckoo: " << cuckoo.ToString() << '\n';

    AvlTree tree;
    for (int value : {7, 3, 2, 1, 9, 5, 4, 6, 8}) {
        tree.Insert(value);
    }
    cout << "AVL in-order: " << tree.InOrder() << ", height " << tree.Height() << '\n';

    // Текстовая сериализация дерева в файл и загрузка в новый объект
    if (tree.SaveTextFile("tree.txt")) {
        AvlTree fromText;
        if (fromText.LoadTextFile("tree.txt")) {
            cout << "AVL from tree.txt: " << fromText.PreOrder() << '\n';
        }
    }

    // Сохранение в бинарный файл и загрузка в новый объект
    {
        ofstream out("stack.bin", ios::binary);
        stack.SaveBinary(out);
    }
    Stack restored;
    ifstream in("stack.bin", ios::binary);
    if (restored.LoadBinary(in)) {
        cout << "Stack from stack.bin: " << restored.ToString() << '\n';
    } else {
        cout << "ERROR: cannot load stack.bin" << '\n';
    }
    return 0;
}
