#include "stack.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string STACK_MAGIC = "STK1";

void Stack::Push(const string& value) {
    items.PushFront(value);
}

bool Stack::Pop(string& value) {
    return items.PopFront(value);
}

bool Stack::Top(string& value) const {
    return items.Front(value);
}

int Stack::Size() const {
    return items.Size();
}

bool Stack::Empty() const {
    return items.Empty();
}

void Stack::Clear() {
    items.Clear();
}

// Сверху вниз: (top) [c b a]
string Stack::ToString() const {
    return "(top) " + items.ToString();
}

void Stack::SaveBinary(ostream& out) const {
    WriteMagic(out, STACK_MAGIC);
    items.SaveBinary(out);
}

bool Stack::LoadBinary(istream& in) {
    if (!ReadMagic(in, STACK_MAGIC)) {
        return false;
    }
    return items.LoadBinary(in);
}

// Текстовый формат: строка "Stack", дальше внутренний список в своём формате
void Stack::SaveText(ostream& out) const {
    out << "Stack" << '\n';
    items.SaveText(out);
}

bool Stack::LoadText(istream& in) {
    string kind;
    if (!getline(in, kind) || kind != "Stack") {
        return false;
    }
    return items.LoadText(in);
}

bool Stack::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool Stack::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
