// Бенчмарки основных операций: время на N операций для разных N
#include <benchmark/benchmark.h>

#include <string>

#include "array.h"
#include "avl_tree.h"
#include "chain_hash_table.h"
#include "cuckoo_hash_table.h"
#include "dlist.h"
#include "flist.h"
#include "queue.h"
#include "stack.h"

using namespace std;

namespace {

void BM_ArrayPushBack(benchmark::State& state) {
    for (auto _ : state) {
        Array array;
        for (int i = 0; i < state.range(0); i++) {
            array.PushBack("x");
        }
        benchmark::DoNotOptimize(array.Size());
    }
    state.SetComplexityN(state.range(0));
}

void BM_ArrayInsertFront(benchmark::State& state) {
    for (auto _ : state) {
        Array array;
        for (int i = 0; i < state.range(0); i++) {
            array.Insert(0, "x");
        }
        benchmark::DoNotOptimize(array.Size());
    }
    state.SetComplexityN(state.range(0));
}

void BM_FListPushBack(benchmark::State& state) {
    for (auto _ : state) {
        FList list;
        for (int i = 0; i < state.range(0); i++) {
            list.PushBack("x");
        }
        benchmark::DoNotOptimize(list.Size());
    }
    state.SetComplexityN(state.range(0));
}

// Удаление хвоста односвязного списка — O(n) на операцию, всего O(n²)
void BM_FListPopBack(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        FList list;
        for (int i = 0; i < state.range(0); i++) {
            list.PushBack("x");
        }
        state.ResumeTiming();
        string value;
        while (list.PopBack(value)) {
            // извлекаем, пока структура не опустеет
        }
    }
    state.SetComplexityN(state.range(0));
}

// У двусвязного списка удаление хвоста — O(1)
void BM_DListPopBack(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        DList list;
        for (int i = 0; i < state.range(0); i++) {
            list.PushBack("x");
        }
        state.ResumeTiming();
        string value;
        while (list.PopBack(value)) {
            // извлекаем, пока структура не опустеет
        }
    }
    state.SetComplexityN(state.range(0));
}

void BM_StackPushPop(benchmark::State& state) {
    for (auto _ : state) {
        Stack stack;
        for (int i = 0; i < state.range(0); i++) {
            stack.Push("x");
        }
        string value;
        while (stack.Pop(value)) {
            // извлекаем, пока структура не опустеет
        }
    }
    state.SetComplexityN(state.range(0));
}

void BM_QueuePushPop(benchmark::State& state) {
    for (auto _ : state) {
        Queue queue;
        for (int i = 0; i < state.range(0); i++) {
            queue.Push("x");
        }
        string value;
        while (queue.Pop(value)) {
            // извлекаем, пока структура не опустеет
        }
    }
    state.SetComplexityN(state.range(0));
}

template <typename Table>
void BM_HashInsert(benchmark::State& state) {
    for (auto _ : state) {
        Table table;
        for (int i = 0; i < state.range(0); i++) {
            table.Insert("key" + to_string(i), "v");
        }
        benchmark::DoNotOptimize(table.Size());
    }
    state.SetComplexityN(state.range(0));
}

template <typename Table>
void BM_HashGet(benchmark::State& state) {
    Table table;
    for (int i = 0; i < state.range(0); i++) {
        table.Insert("key" + to_string(i), "v");
    }
    string value;
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); i++) {
            benchmark::DoNotOptimize(table.Get("key" + to_string(i), value));
        }
    }
    state.SetComplexityN(state.range(0));
}

void BM_AvlInsert(benchmark::State& state) {
    for (auto _ : state) {
        AvlTree tree;
        for (int i = 0; i < state.range(0); i++) {
            tree.Insert(i);
        }
        benchmark::DoNotOptimize(tree.Height());
    }
    state.SetComplexityN(state.range(0));
}

void BM_AvlContains(benchmark::State& state) {
    AvlTree tree;
    for (int i = 0; i < state.range(0); i++) {
        tree.Insert(i);
    }
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); i++) {
            benchmark::DoNotOptimize(tree.Contains(i));
        }
    }
    state.SetComplexityN(state.range(0));
}

}  // namespace

BENCHMARK(BM_ArrayPushBack)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_ArrayInsertFront)->RangeMultiplier(10)->Range(100, 10000)->Complexity();
BENCHMARK(BM_FListPushBack)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_FListPopBack)->RangeMultiplier(10)->Range(100, 10000)->Complexity();
BENCHMARK(BM_DListPopBack)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_StackPushPop)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_QueuePushPop)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK_TEMPLATE(BM_HashInsert, ChainHashTable)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK_TEMPLATE(BM_HashInsert, CuckooHashTable)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK_TEMPLATE(BM_HashGet, ChainHashTable)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK_TEMPLATE(BM_HashGet, CuckooHashTable)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_AvlInsert)->RangeMultiplier(10)->Range(100, 100000)->Complexity();
BENCHMARK(BM_AvlContains)->RangeMultiplier(10)->Range(100, 100000)->Complexity();

BENCHMARK_MAIN();
