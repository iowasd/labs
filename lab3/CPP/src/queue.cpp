#include "queue.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string QUEUE_MAGIC = "QUE1";

void Queue::Push(const string& value) {
    items.PushBack(value);
}

bool Queue::Pop(string& value) {
    return items.PopFront(value);
}

bool Queue::Front(string& value) const {
    return items.Front(value);
}

int Queue::Size() const {
    return items.Size();
}

bool Queue::Empty() const {
    return items.Empty();
}

void Queue::Clear() {
    items.Clear();
}

// От начала к концу: (front) [a b c]
string Queue::ToString() const {
    return "(front) " + items.ToString();
}

void Queue::SaveBinary(ostream& out) const {
    WriteMagic(out, QUEUE_MAGIC);
    items.SaveBinary(out);
}

bool Queue::LoadBinary(istream& in) {
    if (!ReadMagic(in, QUEUE_MAGIC)) {
        return false;
    }
    return items.LoadBinary(in);
}

// Текстовый формат: строка "Queue", дальше внутренний список в своём формате
void Queue::SaveText(ostream& out) const {
    out << "Queue" << '\n';
    items.SaveText(out);
}

bool Queue::LoadText(istream& in) {
    string kind;
    if (!getline(in, kind) || kind != "Queue") {
        return false;
    }
    return items.LoadText(in);
}

bool Queue::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool Queue::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
