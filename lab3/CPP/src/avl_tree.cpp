#include "avl_tree.h"

#include <fstream>

#include "binary_io.h"

using namespace std;

const string AVL_MAGIC = "AVL1";

AvlTree::AvlTree() : root(nullptr), size(0) {}

AvlTree::~AvlTree() {
    FreeNode(root);
}

void AvlTree::FreeNode(Node* node) {
    if (node == nullptr) {
        return;
    }
    FreeNode(node->left);
    FreeNode(node->right);
    delete node;
}

int AvlTree::HeightOf(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

void AvlTree::UpdateHeight(Node* node) {
    int left = HeightOf(node->left);
    int right = HeightOf(node->right);
    node->height = (left > right ? left : right) + 1;
}

// Разность высот левого и правого поддеревьев; у пустого поддерева 0
int AvlTree::BalanceFactor(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    return HeightOf(node->left) - HeightOf(node->right);
}

// Повороты вызываются из Balance() только при разнице высот 2,
// поэтому нужный сын всегда существует (анализатор этого не выводит)
AvlTree::Node* AvlTree::RotateLeft(Node* node) {
    Node* pivot = node->right;
    node->right = pivot->left;  // NOLINT(clang-analyzer-core.NullDereference)
    pivot->left = node;
    UpdateHeight(node);
    UpdateHeight(pivot);
    return pivot;
}

AvlTree::Node* AvlTree::RotateRight(Node* node) {
    Node* pivot = node->left;
    node->left = pivot->right;  // NOLINT(clang-analyzer-core.NullDereference)
    pivot->right = node;
    UpdateHeight(node);
    UpdateHeight(pivot);
    return pivot;
}

// Восстановление баланса одним или двумя поворотами
AvlTree::Node* AvlTree::Balance(Node* node) {
    UpdateHeight(node);
    int factor = BalanceFactor(node);
    if (factor > 1) {
        if (BalanceFactor(node->left) < 0) {
            node->left = RotateLeft(node->left);
        }
        return RotateRight(node);
    }
    if (factor < -1) {
        if (BalanceFactor(node->right) > 0) {
            node->right = RotateRight(node->right);
        }
        return RotateLeft(node);
    }
    return node;
}

AvlTree::Node* AvlTree::InsertNode(Node* node, int value, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node(value);
    }
    if (value < node->data) {
        node->left = InsertNode(node->left, value, inserted);
    } else if (value > node->data) {
        node->right = InsertNode(node->right, value, inserted);
    } else {
        return node;
    }
    return Balance(node);
}

// Отделение минимального узла поддерева (для удаления узла с двумя детьми)
AvlTree::Node* AvlTree::RemoveMin(Node* node, Node*& minimum) {
    if (node->left == nullptr) {
        minimum = node;
        return node->right;
    }
    node->left = RemoveMin(node->left, minimum);
    return Balance(node);
}

AvlTree::Node* AvlTree::RemoveNode(Node* node, int value, bool& removed) {
    if (node == nullptr) {
        return nullptr;
    }
    if (value < node->data) {
        node->left = RemoveNode(node->left, value, removed);
    } else if (value > node->data) {
        node->right = RemoveNode(node->right, value, removed);
    } else {
        removed = true;
        Node* left = node->left;
        Node* right = node->right;
        delete node;
        if (right == nullptr) {
            return left;
        }
        // Узел заменяется минимумом правого поддерева — преемником
        Node* successor = nullptr;
        Node* rest = RemoveMin(right, successor);
        successor->right = rest;
        successor->left = left;
        return Balance(successor);
    }
    return Balance(node);
}

bool AvlTree::Insert(int value) {
    bool inserted = false;
    root = InsertNode(root, value, inserted);
    if (inserted) {
        size++;
    }
    return inserted;
}

bool AvlTree::Remove(int value) {
    bool removed = false;
    root = RemoveNode(root, value, removed);
    if (removed) {
        size--;
    }
    return removed;
}

bool AvlTree::Contains(int value) const {
    const Node* current = root;
    while (current != nullptr) {
        if (value == current->data) {
            return true;
        }
        current = value < current->data ? current->left : current->right;
    }
    return false;
}

int AvlTree::Size() const {
    return size;
}

int AvlTree::Height() const {
    return HeightOf(root);
}

bool AvlTree::Empty() const {
    return size == 0;
}

void AvlTree::Clear() {
    FreeNode(root);
    root = nullptr;
    size = 0;
}

void AvlTree::Append(string& result, int value) {
    if (!result.empty()) {
        result += " ";
    }
    result += std::to_string(value);
}

void AvlTree::WalkIn(const Node* node, string& result) {
    if (node == nullptr) {
        return;
    }
    WalkIn(node->left, result);
    Append(result, node->data);
    WalkIn(node->right, result);
}

void AvlTree::WalkPre(const Node* node, string& result) {
    if (node == nullptr) {
        return;
    }
    Append(result, node->data);
    WalkPre(node->left, result);
    WalkPre(node->right, result);
}

void AvlTree::WalkPost(const Node* node, string& result) {
    if (node == nullptr) {
        return;
    }
    WalkPost(node->left, result);
    WalkPost(node->right, result);
    Append(result, node->data);
}

string AvlTree::InOrder() const {
    string result;
    WalkIn(root, result);
    return result;
}

string AvlTree::PreOrder() const {
    string result;
    WalkPre(root, result);
    return result;
}

string AvlTree::PostOrder() const {
    string result;
    WalkPost(root, result);
    return result;
}

// Обход в ширину: очередь узлов на массиве размера size
string AvlTree::LevelOrder() const {
    string result;
    if (root == nullptr) {
        return result;
    }
    const Node** queue = new const Node*[size];
    int head = 0;
    int tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        const Node* node = queue[head++];
        Append(result, node->data);
        if (node->left != nullptr) {
            queue[tail++] = node->left;
        }
        if (node->right != nullptr) {
            queue[tail++] = node->right;
        }
    }
    delete[] queue;
    return result;
}

// Значения пишутся в прямом порядке обхода, при загрузке вставляются заново
void AvlTree::WritePre(const Node* node, ostream& out) {
    if (node == nullptr) {
        return;
    }
    WriteI32(out, node->data);
    WritePre(node->left, out);
    WritePre(node->right, out);
}

void AvlTree::SaveBinary(ostream& out) const {
    WriteMagic(out, AVL_MAGIC);
    WriteU32(out, static_cast<uint32_t>(size));
    WritePre(root, out);
}

bool AvlTree::LoadBinary(istream& in) {
    uint32_t count = 0;
    if (!ReadMagic(in, AVL_MAGIC) || !ReadU32(in, count)) {
        return false;
    }
    Clear();
    for (uint32_t i = 0; i < count; i++) {
        int32_t value = 0;
        if (!ReadI32(in, value)) {
            return false;
        }
        Insert(value);
    }
    return true;
}

// Значения пишутся в порядке обхода в ширину: при вставке в таком порядке
// дерево не делает поворотов и восстанавливается с той же формой
void AvlTree::SaveText(ostream& out) const {
    out << "AvlTree " << size;
    if (size > 0) {
        out << ' ' << LevelOrder();
    }
    out << '\n';
}

bool AvlTree::LoadText(istream& in) {
    string kind;
    int count = 0;
    if (!(in >> kind >> count) || kind != "AvlTree" || count < 0) {
        return false;
    }
    Clear();
    for (int i = 0; i < count; i++) {
        int value = 0;
        if (!(in >> value)) {
            return false;
        }
        Insert(value);
    }
    return true;
}

bool AvlTree::SaveTextFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        return false;
    }
    SaveText(out);
    return static_cast<bool>(out);
}

bool AvlTree::LoadTextFile(const string& path) {
    ifstream in(path);
    if (!in) {
        return false;
    }
    return LoadText(in);
}
