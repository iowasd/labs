#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "chain_hash_table.h"
#include "cuckoo_hash_table.h"

using namespace std;

TEST(ChainHashTableTest, InsertGetReplace) {
    ChainHashTable table;
    string value;
    EXPECT_TRUE(table.Insert("a", "1"));
    EXPECT_TRUE(table.Insert("b", "2"));
    EXPECT_FALSE(table.Insert("a", "10"));
    EXPECT_EQ(table.Size(), 2);
    EXPECT_TRUE(table.Get("a", value));
    EXPECT_EQ(value, "10");
    EXPECT_FALSE(table.Get("c", value));
    EXPECT_TRUE(table.Contains("b"));
    EXPECT_FALSE(table.Contains("c"));
}

TEST(ChainHashTableTest, RemoveExistingAndMissing) {
    ChainHashTable table;
    table.Insert("a", "1");
    table.Insert("b", "2");
    EXPECT_TRUE(table.Remove("a"));
    EXPECT_FALSE(table.Remove("a"));
    EXPECT_FALSE(table.Remove("zzz"));
    EXPECT_EQ(table.Size(), 1);
    EXPECT_EQ(table.ToString(), "{b: 2}");
}

TEST(ChainHashTableTest, ManyKeysTriggerGrowth) {
    ChainHashTable table;
    const int count = 2000;
    for (int i = 0; i < count; i++) {
        table.Insert("key" + to_string(i), to_string(i * i));
    }
    EXPECT_EQ(table.Size(), count);
    EXPECT_TRUE(table.Capacity() > 8);
    string value;
    for (int i = 0; i < count; i++) {
        EXPECT_TRUE(table.Get("key" + to_string(i), value));
        EXPECT_EQ(value, to_string(i * i));
    }
    for (int i = 0; i < count; i += 2) {
        EXPECT_TRUE(table.Remove("key" + to_string(i)));
    }
    EXPECT_EQ(table.Size(), count / 2);
    EXPECT_FALSE(table.Contains("key0"));
    EXPECT_TRUE(table.Contains("key1"));
}

TEST(ChainHashTableTest, WorksThroughBaseClass) {
    ChainHashTable concrete;
    HashTable& table = concrete;
    table.Insert("x", "1");
    EXPECT_TRUE(table.Contains("x"));
    EXPECT_EQ(table.Size(), 1);
}

TEST(ChainHashTableTest, ClearAndToString) {
    ChainHashTable table;
    EXPECT_EQ(table.ToString(), "{}");
    table.Insert("only", "one");
    EXPECT_EQ(table.ToString(), "{only: one}");
    table.Insert("second", "two");
    EXPECT_TRUE(table.ToString().find(", ") != string::npos);
    table.Clear();
    EXPECT_EQ(table.Size(), 0);
    EXPECT_FALSE(table.Contains("only"));
}

TEST(ChainHashTableTest, BinaryRoundTripAndErrors) {
    ChainHashTable table;
    for (int i = 0; i < 50; i++) {
        table.Insert("k" + to_string(i), "v" + to_string(i));
    }
    stringstream stream;
    table.SaveBinary(stream);
    ChainHashTable loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.Size(), 50);
    string value;
    EXPECT_TRUE(loaded.Get("k42", value));
    EXPECT_EQ(value, "v42");
    stringstream wrong("XXXX");
    EXPECT_FALSE(loaded.LoadBinary(wrong));
    stringstream source;
    table.SaveBinary(source);
    string bytes = source.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 1));
    EXPECT_FALSE(loaded.LoadBinary(truncated));
}

TEST(CuckooHashTableTest, InsertGetReplace) {
    CuckooHashTable table;
    string value;
    EXPECT_TRUE(table.Insert("a", "1"));
    EXPECT_TRUE(table.Insert("b", "2"));
    EXPECT_FALSE(table.Insert("a", "10"));
    EXPECT_EQ(table.Size(), 2);
    EXPECT_TRUE(table.Get("a", value));
    EXPECT_EQ(value, "10");
    EXPECT_FALSE(table.Get("c", value));
    EXPECT_TRUE(table.Contains("b"));
    EXPECT_FALSE(table.Contains("c"));
}

TEST(CuckooHashTableTest, RemoveExistingAndMissing) {
    CuckooHashTable table;
    table.Insert("a", "1");
    table.Insert("b", "2");
    EXPECT_TRUE(table.Remove("a"));
    EXPECT_FALSE(table.Remove("a"));
    EXPECT_FALSE(table.Remove("zzz"));
    EXPECT_EQ(table.Size(), 1);
    EXPECT_EQ(table.ToString(), "{b: 2}");
}

TEST(CuckooHashTableTest, ManyKeysTriggerGrowth) {
    CuckooHashTable table;
    const int count = 2000;
    for (int i = 0; i < count; i++) {
        table.Insert("key" + to_string(i), to_string(i * i));
    }
    EXPECT_EQ(table.Size(), count);
    EXPECT_TRUE(table.Capacity() > 8);
    string value;
    for (int i = 0; i < count; i++) {
        EXPECT_TRUE(table.Get("key" + to_string(i), value));
        EXPECT_EQ(value, to_string(i * i));
    }
    for (int i = 0; i < count; i += 2) {
        EXPECT_TRUE(table.Remove("key" + to_string(i)));
    }
    EXPECT_EQ(table.Size(), count / 2);
    EXPECT_FALSE(table.Contains("key0"));
    EXPECT_TRUE(table.Contains("key1"));
}

TEST(CuckooHashTableTest, WorksThroughBaseClass) {
    CuckooHashTable concrete;
    HashTable& table = concrete;
    table.Insert("x", "1");
    EXPECT_TRUE(table.Contains("x"));
    EXPECT_EQ(table.Size(), 1);
}

TEST(CuckooHashTableTest, ClearAndToString) {
    CuckooHashTable table;
    EXPECT_EQ(table.ToString(), "{}");
    table.Insert("only", "one");
    EXPECT_EQ(table.ToString(), "{only: one}");
    table.Insert("second", "two");
    EXPECT_TRUE(table.ToString().find(", ") != string::npos);
    table.Clear();
    EXPECT_EQ(table.Size(), 0);
    EXPECT_FALSE(table.Contains("only"));
}

TEST(CuckooHashTableTest, BinaryRoundTripAndErrors) {
    CuckooHashTable table;
    for (int i = 0; i < 50; i++) {
        table.Insert("k" + to_string(i), "v" + to_string(i));
    }
    stringstream stream;
    table.SaveBinary(stream);
    CuckooHashTable loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.Size(), 50);
    string value;
    EXPECT_TRUE(loaded.Get("k42", value));
    EXPECT_EQ(value, "v42");
    stringstream wrong("XXXX");
    EXPECT_FALSE(loaded.LoadBinary(wrong));
    stringstream source;
    table.SaveBinary(source);
    string bytes = source.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 1));
    EXPECT_FALSE(loaded.LoadBinary(truncated));
}

// Полиморфизм: один указатель на базовый класс — разные реализации
TEST(HashTableTest, VirtualCallsThroughPointer) {
    ChainHashTable chain;
    CuckooHashTable cuckoo;
    HashTable* tables[] = {&chain, &cuckoo};
    for (HashTable* table : tables) {
        table->Insert("key", "value");
        EXPECT_TRUE(table->Contains("key"));
    }
}

TEST(CuckooHashTableTest, RehashCountGrows) {
    CuckooHashTable table;
    EXPECT_EQ(table.RehashCount(), 0);
    for (int i = 0; i < 100; i++) {
        table.Insert(to_string(i), "x");
    }
    EXPECT_TRUE(table.RehashCount() > 0);
}

// Заполняет таблицу, сохраняет в файл, загружает в другую и проверяет все пары
void CheckTextFile(HashTable& table, HashTable& loaded) {
    for (int i = 0; i < 100; i++) {
        table.Insert("key " + to_string(i), "value " + to_string(i));
    }
    table.Insert("empty", "");
    EXPECT_TRUE(table.SaveTextFile("table.txt"));
    EXPECT_TRUE(loaded.LoadTextFile("table.txt"));
    EXPECT_EQ(loaded.Size(), 101);
    string value;
    for (int i = 0; i < 100; i++) {
        EXPECT_TRUE(loaded.Get("key " + to_string(i), value));
        EXPECT_EQ(value, "value " + to_string(i));
    }
    EXPECT_TRUE(loaded.Get("empty", value));
    EXPECT_EQ(value, "");
    remove("table.txt");
}

TEST(ChainHashTableTest, TextFileRoundTrip) {
    ChainHashTable table;
    ChainHashTable loaded;
    CheckTextFile(table, loaded);
}

TEST(CuckooHashTableTest, TextFileRoundTrip) {
    CuckooHashTable table;
    CuckooHashTable loaded;
    CheckTextFile(table, loaded);
}

TEST(HashTableTest, TextFileErrors) {
    ChainHashTable chain;
    CuckooHashTable cuckoo;
    chain.Insert("a", "1");
    cuckoo.Insert("b", "2");
    EXPECT_TRUE(chain.SaveTextFile("chain.txt"));
    EXPECT_TRUE(cuckoo.SaveTextFile("cuckoo.txt"));
    EXPECT_FALSE(chain.LoadTextFile("cuckoo.txt"));
    EXPECT_FALSE(cuckoo.LoadTextFile("chain.txt"));
    EXPECT_FALSE(chain.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(chain.SaveTextFile("no_such_dir/chain.txt"));
    for (const char* content : {"", "ChainHashTable x\n", "ChainHashTable -1\n", "ChainHashTable 1\nkey\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(chain.LoadTextFile("broken.txt"));
    }
    for (const char* content : {"CuckooHashTable x\n", "CuckooHashTable -1\n", "CuckooHashTable 1\nkey\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(cuckoo.LoadTextFile("broken.txt"));
    }
    remove("chain.txt");
    remove("cuckoo.txt");
    remove("broken.txt");
}
