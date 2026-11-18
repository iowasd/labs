#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "avl_tree.h"

using namespace std;

void FillSample(AvlTree& tree) {
    for (int value : {7, 3, 2, 1, 9, 5, 4, 6, 8}) {
        tree.Insert(value);
    }
}

TEST(AvlTreeTest, InsertKeepsBalance) {
    AvlTree tree;
    for (int i = 1; i <= 1023; i++) {
        EXPECT_TRUE(tree.Insert(i));
    }
    EXPECT_EQ(tree.Size(), 1023);
    EXPECT_EQ(tree.Height(), 10);
    EXPECT_FALSE(tree.Insert(500));
}

TEST(AvlTreeTest, SingleAndDoubleRotations) {
    for (auto order : {"321", "123", "312", "132"}) {
        AvlTree tree;
        for (int i = 0; i < 3; i++) {
            tree.Insert(order[i] - '0');
        }
        EXPECT_EQ(tree.PreOrder(), "2 1 3");
    }
}

TEST(AvlTreeTest, Traversals) {
    AvlTree tree;
    FillSample(tree);
    EXPECT_EQ(tree.InOrder(), "1 2 3 4 5 6 7 8 9");
    EXPECT_EQ(tree.PreOrder().size(), tree.InOrder().size());
    EXPECT_EQ(tree.PostOrder().size(), tree.InOrder().size());
    EXPECT_EQ(tree.LevelOrder().substr(0, 1), tree.PreOrder().substr(0, 1));
    AvlTree empty;
    EXPECT_EQ(empty.InOrder(), "");
    EXPECT_EQ(empty.LevelOrder(), "");
    EXPECT_EQ(empty.Height(), 0);
    EXPECT_TRUE(empty.Empty());
}

TEST(AvlTreeTest, ContainsAndRemove) {
    AvlTree tree;
    FillSample(tree);
    EXPECT_TRUE(tree.Contains(5));
    EXPECT_FALSE(tree.Contains(42));
    EXPECT_TRUE(tree.Remove(1));
    EXPECT_TRUE(tree.Remove(7));
    EXPECT_TRUE(tree.Remove(3));
    EXPECT_FALSE(tree.Remove(42));
    EXPECT_EQ(tree.InOrder(), "2 4 5 6 8 9");
    EXPECT_EQ(tree.Size(), 6);
}

TEST(AvlTreeTest, RemoveEverythingStaysBalanced) {
    AvlTree tree;
    for (int i = 0; i < 200; i++) {
        tree.Insert((i * 37) % 200);
    }
    for (int i = 0; i < 200; i += 2) {
        EXPECT_TRUE(tree.Remove(i));
        EXPECT_TRUE(tree.Height() <= 12);
    }
    for (int i = 1; i < 200; i += 2) {
        EXPECT_TRUE(tree.Remove(i));
    }
    EXPECT_TRUE(tree.Empty());
}

TEST(AvlTreeTest, BinaryRoundTripAndErrors) {
    AvlTree tree;
    FillSample(tree);
    tree.Insert(-15);
    stringstream stream;
    tree.SaveBinary(stream);
    AvlTree loaded;
    EXPECT_TRUE(loaded.LoadBinary(stream));
    EXPECT_EQ(loaded.InOrder(), tree.InOrder());
    EXPECT_TRUE(loaded.Contains(-15));
    EXPECT_TRUE(loaded.Contains(5));
    EXPECT_FALSE(loaded.Contains(100));
    stringstream wrong("ZZZZ");
    EXPECT_FALSE(loaded.LoadBinary(wrong));
    stringstream source;
    tree.SaveBinary(source);
    string bytes = source.str();
    stringstream truncated(bytes.substr(0, bytes.size() - 2));
    EXPECT_FALSE(loaded.LoadBinary(truncated));
    loaded.Clear();
    EXPECT_TRUE(loaded.Empty());
}

TEST(AvlTreeTest, TextFileRoundTrip) {
    AvlTree tree;
    FillSample(tree);
    tree.Insert(-15);
    EXPECT_TRUE(tree.SaveTextFile("tree.txt"));
    AvlTree loaded;
    EXPECT_TRUE(loaded.LoadTextFile("tree.txt"));
    EXPECT_EQ(loaded.InOrder(), tree.InOrder());
    EXPECT_EQ(loaded.PreOrder(), tree.PreOrder());
    EXPECT_TRUE(loaded.Contains(-15));
    EXPECT_TRUE(loaded.Contains(5));
    EXPECT_FALSE(loaded.Contains(100));
    EXPECT_EQ(loaded.Height(), tree.Height());
    remove("tree.txt");
}

TEST(AvlTreeTest, TextFileContent) {
    AvlTree tree;
    for (int value : {2, 1, 3}) {
        tree.Insert(value);
    }
    EXPECT_TRUE(tree.SaveTextFile("tree.txt"));
    ifstream in("tree.txt");
    stringstream content;
    content << in.rdbuf();
    EXPECT_EQ(content.str(), "AvlTree 3 2 1 3\n");
    in.close();
    AvlTree empty;
    EXPECT_TRUE(empty.SaveTextFile("tree.txt"));
    AvlTree loaded;
    loaded.Insert(5);
    EXPECT_TRUE(loaded.LoadTextFile("tree.txt"));
    EXPECT_TRUE(loaded.Empty());
    remove("tree.txt");
}

TEST(AvlTreeTest, TextFileErrors) {
    AvlTree tree;
    EXPECT_FALSE(tree.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(tree.SaveTextFile("no_such_dir/tree.txt"));
    for (const char* content : {"", "Array 1 5", "AvlTree x", "AvlTree -1", "AvlTree 3 1 2"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(tree.LoadTextFile("broken.txt"));
    }
    remove("broken.txt");
}
