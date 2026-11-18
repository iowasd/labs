#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "queue.h"
#include "stack.h"

using namespace std;

TEST(StackTest, Order) {
    Stack s;
    s.Push("a");
    s.Push("b");
    s.Push("c");
    string value;
    EXPECT_EQ(s.Size(), 3);
    EXPECT_TRUE(s.Top(value));
    EXPECT_EQ(value, "c");
    EXPECT_EQ(s.ToString(), "(top) [c b a]");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "c");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "b");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "a");
    EXPECT_FALSE(s.Pop(value));
    EXPECT_FALSE(s.Top(value));
    EXPECT_TRUE(s.Empty());
}

TEST(StackTest, ClearAndBinary) {
    Stack s;
    s.Push("x");
    s.Push("y");
    stringstream stream;
    s.SaveBinary(stream);
    s.Clear();
    EXPECT_TRUE(s.Empty());
    EXPECT_TRUE(s.LoadBinary(stream));
    EXPECT_EQ(s.ToString(), "(top) [y x]");
    string top;
    EXPECT_TRUE(s.Top(top));
    EXPECT_EQ(top, "y");
    stringstream wrong("ABCD");
    EXPECT_FALSE(s.LoadBinary(wrong));
}

TEST(QueueTest, Order) {
    Queue s;
    s.Push("a");
    s.Push("b");
    s.Push("c");
    string value;
    EXPECT_EQ(s.Size(), 3);
    EXPECT_TRUE(s.Front(value));
    EXPECT_EQ(value, "a");
    EXPECT_EQ(s.ToString(), "(front) [a b c]");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "a");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "b");
    EXPECT_TRUE(s.Pop(value));
    EXPECT_EQ(value, "c");
    EXPECT_FALSE(s.Pop(value));
    EXPECT_FALSE(s.Front(value));
    EXPECT_TRUE(s.Empty());
}

TEST(QueueTest, ClearAndBinary) {
    Queue s;
    s.Push("x");
    s.Push("y");
    stringstream stream;
    s.SaveBinary(stream);
    s.Clear();
    EXPECT_TRUE(s.Empty());
    EXPECT_TRUE(s.LoadBinary(stream));
    EXPECT_EQ(s.ToString(), "(front) [x y]");
    string front;
    EXPECT_TRUE(s.Front(front));
    EXPECT_EQ(front, "x");
    stringstream wrong("ABCD");
    EXPECT_FALSE(s.LoadBinary(wrong));
}

TEST(StackTest, TextFileKeepsOrder) {
    Stack stack;
    for (const char* value : {"a", "b c", "d"}) {
        stack.Push(value);
    }
    EXPECT_TRUE(stack.SaveTextFile("stack.txt"));
    Stack loaded;
    EXPECT_TRUE(loaded.LoadTextFile("stack.txt"));
    EXPECT_EQ(loaded.ToString(), stack.ToString());
    string value;
    EXPECT_TRUE(loaded.Top(value));
    EXPECT_EQ(value, "d");
    EXPECT_TRUE(loaded.Pop(value));
    EXPECT_EQ(value, "d");
    EXPECT_FALSE(loaded.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(stack.SaveTextFile("no_such_dir/stack.txt"));
    for (const char* content : {"", "Queue\nFList 0\n", "Stack\nFList x\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(loaded.LoadTextFile("broken.txt"));
    }
    remove("stack.txt");
    remove("broken.txt");
}

TEST(QueueTest, TextFileKeepsOrder) {
    Queue queue;
    for (const char* value : {"a", "b c", "d"}) {
        queue.Push(value);
    }
    EXPECT_TRUE(queue.SaveTextFile("queue.txt"));
    Queue loaded;
    EXPECT_TRUE(loaded.LoadTextFile("queue.txt"));
    EXPECT_EQ(loaded.ToString(), queue.ToString());
    string value;
    EXPECT_TRUE(loaded.Front(value));
    EXPECT_EQ(value, "a");
    EXPECT_TRUE(loaded.Pop(value));
    EXPECT_EQ(value, "a");
    EXPECT_FALSE(loaded.LoadTextFile("no_such_file.txt"));
    EXPECT_FALSE(queue.SaveTextFile("no_such_dir/queue.txt"));
    for (const char* content : {"", "Stack\nFList 0\n", "Queue\nFList x\n"}) {
        ofstream out("broken.txt");
        out << content;
        out.close();
        EXPECT_FALSE(loaded.LoadTextFile("broken.txt"));
    }
    remove("queue.txt");
    remove("broken.txt");
}
