// Демонстрация АВЛ-дерева: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "avl_tree.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const AvlTree& tree) {
    for (int value : {5, 9, 100}) {
        cout << "  Contains(" << value << ") -> " << (tree.Contains(value) ? "true" : "false") << '\n';
    }
}

}  // namespace

int main() {
    AvlTree tree;
    for (int value : {7, 3, 2, 1, 9, 5, 4, 6, 8}) {
        tree.Insert(value);
    }
    cout << "AvlTree: in-order " << tree.InOrder() << ", height " << tree.Height() << '\n';

    // Текстовый формат
    if (!tree.SaveTextFile("avl.txt")) {
        cout << "ERROR: cannot write avl.txt" << '\n';
        return 1;
    }
    AvlTree fromText;
    if (fromText.LoadTextFile("avl.txt")) {
        cout << "AvlTree from avl.txt: in-order " << fromText.InOrder() << ", height " << fromText.Height() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load avl.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("avl.bin", ios::binary);
        tree.SaveBinary(out);
    }
    AvlTree fromBinary;
    ifstream in("avl.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "AvlTree from avl.bin: in-order " << fromBinary.InOrder() << ", height " << fromBinary.Height() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load avl.bin" << '\n';
    }
    return 0;
}
