#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "dlist.h"
#include "flist.h"

using namespace std;

TEST(FListTest, PushFrontAndBack) {
    FList list;
    list.PushBack("b");
    list.PushFront("a");
    list.PushBack("c");
    EXPECT_EQ(list.ToString(), "[a b c]");
    EXPECT_EQ(list.ToStringReverse(), "[c b a]");
    EXPECT_EQ(list.Size(), 3);
    string value;
    EXPECT_TRUE(list.Front(value));
    EXPECT_EQ(value, "a");
}

TEST(FListTest, EmptyListOperations) {
    FList list;
    string value;
    EXPECT_TRUE(list.Empty());
    EXPECT_FALSE(list.PopFront(value));
    EXPECT_FALSE(list.PopBack(value));
    EXPECT_FALSE(list.Front(value));
    EXPECT_FALSE(list.Get(0, value));
    EXPECT_FALSE(list.RemoveValue("x"));
    EXPECT_FALSE(list.InsertBefore("x", "y"));
    EXPECT_FALSE(list.InsertAfter("x", "y"));
    EXPECT_FALSE(list.RemoveBefore("x"));
    EXPECT_FALSE(list.RemoveAfter("x"));
    EXPECT_EQ(list.ToString(), "[]");
    EXPECT_EQ(list.ToStringReverse(), "[]");
}

TEST(FListTest, InsertBeforeAndAfter) {
    FList list;
    list.PushBack("b");
    EXPECT_TRUE(list.InsertBefore("b", "a"));
    EXPECT_TRUE(list.InsertAfter("b", "d"));
    EXPECT_TRUE(list.InsertBefore("d", "c"));
    EXPECT_TRUE(list.InsertAfter("a", "ab"));
    EXPECT_EQ(list.ToString(), "[a ab b c d]");
    list.PushBack("e");
    EXPECT_EQ(list.ToStringReverse(), "[e d c b ab a]");
}

TEST(FListTest, PopFrontAndBack) {
    FList list;
    list.PushBack("a");
    list.PushBack("b");
    list.PushBack("c");
    string value;
    EXPECT_TRUE(list.PopBack(value));
    EXPECT_EQ(value, "c");
    EXPECT_TRUE(list.PopFront(value));
    EXPECT_EQ(value, "a");
    EXPECT_TRUE(list.PopBack(value));
    EXPECT_EQ(value, "b");
    EXPECT_TRUE(list.Empty());
    list.PushBack("again");
    EXPECT_EQ(list.ToString(), "[again]");
}

TEST(FListTest, RemoveBeforeAndAfter) {
    FList list;
    for (const char* value : {"a", "b", "c", "d", "e"}) {
        list.PushBack(value);
    }
    EXPECT_FALSE(list.RemoveBefore("a"));
    EXPECT_FALSE(list.RemoveAfter("e"));
    EXPECT_TRUE(list.RemoveBefore("b"));
    EXPECT_TRUE(list.RemoveBefore("e"));
    EXPECT_TRUE(list.RemoveAfter("c"));
    EXPECT_TRUE(list.RemoveAfter("b"));
    EXPECT_EQ(list.ToString(), "[b]");
    list.PushBack("z");
    EXPECT_EQ(list.ToStringReverse(), "[z b]");
}

TEST(FListTest, RemoveValueHeadMiddleTail) {
    FList list;
    for (const char* value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }
    EXPECT_TRUE(list.RemoveValue("b"));
    EXPECT_TRUE(list.RemoveValue("a"));
    EXPECT_TRUE(list.RemoveValue("d"));
    EXPECT_FALSE(list.RemoveValue("missing"));
    EXPECT_EQ(list.ToString(), "[c]");
    list.PushBack("e");
    EXPECT_EQ(list.ToStringReverse(), "[e c]");
}

TEST(FListTest, ContainsGetClear) {
    FList list;
    list.PushBack("a");
    list.PushBack("b");
    string value;
    EXPECT_TRUE(list.Contains("b"));
    EXPECT_FALSE(list.Contains("c"));
    EXPECT_TRUE(list.Get(1, value));
    EXPECT_EQ(value, "b");
    EXPECT_FALSE(list.Get(2, value));
    EXPECT_FALSE(list.Get(-1, value));
    list.Clear();
    EXPECT_TRUE(list.Empty());
}

TEST(FListTest, BinaryRoundTripAndErrors) {
    FList list;
    list.PushBack("first");
    list.PushBack("second");
    stringstream stream;
    list.SaveBinary(stream);
    FList loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.ToString(), "[first second]");
    EXPECT_TRUE(loaded.Contains("second"));
    EXPECT_FALSE(loaded.Contains("third"));
    string found;
    EXPECT_TRUE(loaded.Get(0, found));
    EXPECT_EQ(found, "first");
    stringstream wrong("NOPE");
    EXPECT_FALSE(loaded.LoadBinary(wrong));
    stringstream source;
    list.SaveBinary(source);
    string bytes = source.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 3));
    EXPECT_FALSE(loaded.LoadBinary(truncated));
}

TEST(DListTest, PushFrontAndBack) {
    DList list;
    list.PushBack("b");
    list.PushFront("a");
    list.PushBack("c");
    EXPECT_EQ(list.ToString(), "[a b c]");
    EXPECT_EQ(list.ToStringReverse(), "[c b a]");
    EXPECT_EQ(list.Size(), 3);
    string value;
    EXPECT_TRUE(list.Front(value));
    EXPECT_EQ(value, "a");
}

TEST(DListTest, EmptyListOperations) {
    DList list;
    string value;
    EXPECT_TRUE(list.Empty());
    EXPECT_FALSE(list.PopFront(value));
    EXPECT_FALSE(list.PopBack(value));
    EXPECT_FALSE(list.Front(value));
    EXPECT_FALSE(list.Get(0, value));
    EXPECT_FALSE(list.RemoveValue("x"));
    EXPECT_FALSE(list.InsertBefore("x", "y"));
    EXPECT_FALSE(list.InsertAfter("x", "y"));
    EXPECT_FALSE(list.RemoveBefore("x"));
    EXPECT_FALSE(list.RemoveAfter("x"));
    EXPECT_EQ(list.ToString(), "[]");
    EXPECT_EQ(list.ToStringReverse(), "[]");
}

TEST(DListTest, InsertBeforeAndAfter) {
    DList list;
    list.PushBack("b");
    EXPECT_TRUE(list.InsertBefore("b", "a"));
    EXPECT_TRUE(list.InsertAfter("b", "d"));
    EXPECT_TRUE(list.InsertBefore("d", "c"));
    EXPECT_TRUE(list.InsertAfter("a", "ab"));
    EXPECT_EQ(list.ToString(), "[a ab b c d]");
    list.PushBack("e");
    EXPECT_EQ(list.ToStringReverse(), "[e d c b ab a]");
}

TEST(DListTest, PopFrontAndBack) {
    DList list;
    list.PushBack("a");
    list.PushBack("b");
    list.PushBack("c");
    string value;
    EXPECT_TRUE(list.PopBack(value));
    EXPECT_EQ(value, "c");
    EXPECT_TRUE(list.PopFront(value));
    EXPECT_EQ(value, "a");
    EXPECT_TRUE(list.PopBack(value));
    EXPECT_EQ(value, "b");
    EXPECT_TRUE(list.Empty());
    list.PushBack("again");
    EXPECT_EQ(list.ToString(), "[again]");
}

TEST(DListTest, RemoveBeforeAndAfter) {
    DList list;
    for (const char* value : {"a", "b", "c", "d", "e"}) {
        list.PushBack(value);
    }
    EXPECT_FALSE(list.RemoveBefore("a"));
    EXPECT_FALSE(list.RemoveAfter("e"));
    EXPECT_TRUE(list.RemoveBefore("b"));
    EXPECT_TRUE(list.RemoveBefore("e"));
    EXPECT_TRUE(list.RemoveAfter("c"));
    EXPECT_TRUE(list.RemoveAfter("b"));
    EXPECT_EQ(list.ToString(), "[b]");
    list.PushBack("z");
    EXPECT_EQ(list.ToStringReverse(), "[z b]");
}

TEST(DListTest, RemoveValueHeadMiddleTail) {
    DList list;
    for (const char* value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }
    EXPECT_TRUE(list.RemoveValue("b"));
    EXPECT_TRUE(list.RemoveValue("a"));
    EXPECT_TRUE(list.RemoveValue("d"));
    EXPECT_FALSE(list.RemoveValue("missing"));
    EXPECT_EQ(list.ToString(), "[c]");
    list.PushBack("e");
    EXPECT_EQ(list.ToStringReverse(), "[e c]");
}

TEST(DListTest, ContainsGetClear) {
    DList list;
    list.PushBack("a");
    list.PushBack("b");
    string value;
    EXPECT_TRUE(list.Contains("b"));
    EXPECT_FALSE(list.Contains("c"));
    EXPECT_TRUE(list.Get(1, value));
    EXPECT_EQ(value, "b");
    EXPECT_FALSE(list.Get(2, value));
    EXPECT_FALSE(list.Get(-1, value));
    list.Clear();
    EXPECT_TRUE(list.Empty());
}

TEST(DListTest, BinaryRoundTripAndErrors) {
    DList list;
    list.PushBack("first");
    list.PushBack("second");
    stringstream stream;
    list.SaveBinary(stream);
    DList loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.ToString(), "[first second]");
    EXPECT_TRUE(loaded.Contains("second"));
    EXPECT_FALSE(loaded.Contains("third"));
    string found;
    EXPECT_TRUE(loaded.Get(0, found));
    EXPECT_EQ(found, "first");
    stringstream wrong("NOPE");
    EXPECT_FALSE(loaded.LoadBinary(wrong));
    stringstream source;
    list.SaveBinary(source);
    string bytes = source.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 3));
    EXPECT_FALSE(loaded.LoadBinary(truncated));
}

TEST(DListTest, BackReturnsTail) {
    DList list;
    string value;
    EXPECT_FALSE(list.Back(value));
    list.PushFront("b");
    list.PushFront("a");
    EXPECT_TRUE(list.Back(value));
    EXPECT_EQ(value, "b");
}

TEST(FListTest, TextFileRoundTripAndErrors) {
    FList list;
    for (const char* value : {"a", "b c", ""}) {
        list.PushBack(value);
    }
    EXPECT_TRUE(list.SaveTextFile("flist.txt"));
    FList loaded;
    EXPECT_TRUE(loaded.LoadTextFile("flist.txt"));
    EXPECT_EQ(loaded.Size(), 3);
    EXPECT_EQ(loaded.ToString(), list.ToString());
    EXPECT_TRUE(loaded.Contains("b c"));
    EXPECT_TRUE(loaded.Contains(""));
    EXPECT_FALSE(loaded.Contains("zzz"));
    string found;
    EXPECT_TRUE(loaded.Get(1, found));
    EXPECT_EQ(found, "b c");
    EXPECT_FALSE(loaded.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(list.SaveTextFile("no_such_dir/flist.txt"));
    DList other;
    EXPECT_TRUE(other.SaveTextFile("other.txt"));
    EXPECT_FALSE(loaded.LoadTextFile("other.txt"));
    for (const char* content : {"", "FList x\n", "FList -1\n", "FList 2\na\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(loaded.LoadTextFile("broken.txt"));
    }
    remove("flist.txt");
    remove("other.txt");
    remove("broken.txt");
}

TEST(DListTest, TextFileRoundTripAndErrors) {
    DList list;
    for (const char* value : {"a", "b c", ""}) {
        list.PushBack(value);
    }
    EXPECT_TRUE(list.SaveTextFile("dlist.txt"));
    DList loaded;
    EXPECT_TRUE(loaded.LoadTextFile("dlist.txt"));
    EXPECT_EQ(loaded.Size(), 3);
    EXPECT_EQ(loaded.ToString(), list.ToString());
    EXPECT_TRUE(loaded.Contains("b c"));
    EXPECT_TRUE(loaded.Contains(""));
    EXPECT_FALSE(loaded.Contains("zzz"));
    string found;
    EXPECT_TRUE(loaded.Get(1, found));
    EXPECT_EQ(found, "b c");
    EXPECT_EQ(loaded.ToStringReverse(), list.ToStringReverse());
    EXPECT_FALSE(loaded.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(list.SaveTextFile("no_such_dir/dlist.txt"));
    FList other;
    EXPECT_TRUE(other.SaveTextFile("other.txt"));
    EXPECT_FALSE(loaded.LoadTextFile("other.txt"));
    for (const char* content : {"", "DList x\n", "DList -1\n", "DList 2\na\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(loaded.LoadTextFile("broken.txt"));
    }
    remove("dlist.txt");
    remove("other.txt");
    remove("broken.txt");
}
