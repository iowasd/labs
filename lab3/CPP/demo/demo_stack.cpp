// Демонстрация стека: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "stack.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const Stack& stack) {
    string top;
    if (stack.Top(top)) {
        cout << "  Top() -> " << top << '\n';
    }
    cout << "  Size() -> " << stack.Size() << '\n';
}

}  // namespace

int main() {
    Stack stack;
    stack.Push("a");
    stack.Push("b c");
    stack.Push("d");
    cout << "Stack: " << stack.ToString() << '\n';

    // Текстовый формат
    if (!stack.SaveTextFile("stack.txt")) {
        cout << "ERROR: cannot write stack.txt" << '\n';
        return 1;
    }
    Stack fromText;
    if (fromText.LoadTextFile("stack.txt")) {
        cout << "Stack from stack.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load stack.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("stack.bin", ios::binary);
        stack.SaveBinary(out);
    }
    Stack fromBinary;
    ifstream in("stack.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "Stack from stack.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load stack.bin" << '\n';
    }
    return 0;
}
