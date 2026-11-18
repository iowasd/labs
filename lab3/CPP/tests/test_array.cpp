#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "array.h"
#include "binary_io.h"

using namespace std;

TEST(ArrayTest, PushBackAndGrow) {
    Array array;
    for (int i = 0; i < 10; i++) {
        array.PushBack(to_string(i));
    }
    EXPECT_EQ(array.Size(), 10);
    EXPECT_TRUE(array.Capacity() >= 10);
    EXPECT_EQ(array.ToString(), "[0 1 2 3 4 5 6 7 8 9]");
}

TEST(ArrayTest, InsertBeginningMiddleEnd) {
    Array array;
    array.PushBack("b");
    EXPECT_TRUE(array.Insert(0, "a"));
    EXPECT_TRUE(array.Insert(2, "d"));
    EXPECT_TRUE(array.Insert(2, "c"));
    EXPECT_FALSE(array.Insert(-1, "x"));
    EXPECT_FALSE(array.Insert(10, "x"));
    EXPECT_EQ(array.ToString(), "[a b c d]");
    for (int i = 0; i < 10; i++) {
        array.Insert(0, "z");
    }
    EXPECT_EQ(array.Size(), 14);
}

TEST(ArrayTest, GetSetRemove) {
    Array array;
    array.PushBack("a");
    array.PushBack("b");
    array.PushBack("c");
    string value;
    EXPECT_TRUE(array.Get(0, value));
    EXPECT_EQ(value, "a");
    EXPECT_FALSE(array.Get(3, value));
    EXPECT_FALSE(array.Get(-1, value));
    EXPECT_TRUE(array.Set(0, "z"));
    EXPECT_FALSE(array.Set(3, "z"));
    EXPECT_FALSE(array.Set(-1, "z"));
    EXPECT_TRUE(array.Remove(1));
    EXPECT_FALSE(array.Remove(5));
    EXPECT_FALSE(array.Remove(-1));
    EXPECT_EQ(array.ToString(), "[z c]");
}

TEST(ArrayTest, ClearAndEmpty) {
    Array array;
    EXPECT_TRUE(array.Empty());
    array.PushBack("a");
    EXPECT_FALSE(array.Empty());
    array.Clear();
    EXPECT_TRUE(array.Empty());
    EXPECT_EQ(array.ToString(), "[]");
}

TEST(ArrayTest, BinaryRoundTrip) {
    Array array;
    array.PushBack("one");
    array.PushBack("");
    array.PushBack("three words");
    stringstream stream;
    array.SaveBinary(stream);
    Array loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.ToString(), array.ToString());
    string value;
    EXPECT_TRUE(loaded.Get(2, value));
    EXPECT_EQ(value, "three words");
    EXPECT_FALSE(loaded.Get(3, value));
}

TEST(ArrayTest, LoadRejectsBrokenData) {
    Array array;
    stringstream wrong("XXXX");
    EXPECT_FALSE(array.LoadBinary(wrong));
    Array source;
    source.PushBack("keep");
    stringstream stream;
    source.SaveBinary(stream);
    string bytes = stream.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 2));
    EXPECT_FALSE(array.LoadBinary(truncated));
    stringstream noCount("ARR1");
    EXPECT_FALSE(array.LoadBinary(noCount));
}

TEST(BinaryIOTest, NumbersRoundTrip) {
    stringstream stream;
    WriteU32(stream, 4000000000U);
    WriteI32(stream, -12345);
    uint32_t unsignedValue = 0;
    int32_t signedValue = 0;
    EXPECT_TRUE(ReadU32(stream, unsignedValue));
    EXPECT_TRUE(ReadI32(stream, signedValue));
    EXPECT_EQ(unsignedValue, 4000000000U);
    EXPECT_EQ(signedValue, -12345);
    EXPECT_FALSE(ReadI32(stream, signedValue));
}

TEST(BinaryIOTest, StringsAndMagic) {
    stringstream stream;
    WriteString(stream, "");
    WriteString(stream, "hello");
    string value = "x";
    EXPECT_TRUE(ReadString(stream, value));
    EXPECT_EQ(value, "");
    EXPECT_TRUE(ReadString(stream, value));
    EXPECT_EQ(value, "hello");
    EXPECT_FALSE(ReadString(stream, value));
    stringstream huge;
    WriteU32(huge, 0xFFFFFFFFU);
    EXPECT_FALSE(ReadString(huge, value));
    stringstream magic;
    WriteMagic(magic, "ABCD");
    EXPECT_FALSE(ReadMagic(magic, "ABCE"));
    stringstream shortMagic("AB");
    EXPECT_FALSE(ReadMagic(shortMagic, "ABCD"));
}

TEST(ArrayTest, TextFileRoundTrip) {
    Array array;
    array.PushBack("one");
    array.PushBack("");
    array.PushBack("three words");
    EXPECT_TRUE(array.SaveTextFile("array.txt"));
    Array loaded;
    EXPECT_TRUE(loaded.LoadTextFile("array.txt"));
    EXPECT_EQ(loaded.Size(), 3);
    EXPECT_EQ(loaded.ToString(), array.ToString());
    string value;
    EXPECT_TRUE(loaded.Get(1, value));
    EXPECT_EQ(value, "");
    EXPECT_TRUE(loaded.Get(2, value));
    EXPECT_EQ(value, "three words");
    ifstream in("array.txt");
    stringstream content;
    content << in.rdbuf();
    EXPECT_EQ(content.str(), "Array 3\none\n\nthree words\n");
    in.close();
    remove("array.txt");
}

TEST(ArrayTest, TextFileErrors) {
    Array array;
    EXPECT_FALSE(array.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(array.SaveTextFile("no_such_dir/array.txt"));
    for (const char* content : {"", "FList 0\n", "Array x\n", "Array -1\n", "Array 2\na\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(array.LoadTextFile("broken.txt"));
    }
    remove("broken.txt");
}
