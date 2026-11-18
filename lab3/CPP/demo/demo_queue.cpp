// Демонстрация очереди: сериализация в текстовый и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
#include <fstream>
#include <iostream>
#include <string>

#include "queue.h"

using namespace std;

namespace {

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
void ShowSearch(const Queue& queue) {
    string front;
    if (queue.Front(front)) {
        cout << "  Front() -> " << front << '\n';
    }
    cout << "  Size() -> " << queue.Size() << '\n';
}

}  // namespace

int main() {
    Queue queue;
    queue.Push("a");
    queue.Push("b c");
    queue.Push("d");
    cout << "Queue: " << queue.ToString() << '\n';

    // Текстовый формат
    if (!queue.SaveTextFile("queue.txt")) {
        cout << "ERROR: cannot write queue.txt" << '\n';
        return 1;
    }
    Queue fromText;
    if (fromText.LoadTextFile("queue.txt")) {
        cout << "Queue from queue.txt: " << fromText.ToString() << '\n';
        ShowSearch(fromText);
    } else {
        cout << "ERROR: cannot load queue.txt" << '\n';
    }

    // Бинарный формат
    {
        ofstream out("queue.bin", ios::binary);
        queue.SaveBinary(out);
    }
    Queue fromBinary;
    ifstream in("queue.bin", ios::binary);
    if (fromBinary.LoadBinary(in)) {
        cout << "Queue from queue.bin: " << fromBinary.ToString() << '\n';
        ShowSearch(fromBinary);
    } else {
        cout << "ERROR: cannot load queue.bin" << '\n';
    }
    return 0;
}
