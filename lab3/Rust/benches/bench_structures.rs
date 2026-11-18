// Бенчмарки основных операций: время на N операций для разных N
use criterion::{black_box, criterion_group, criterion_main, BenchmarkId, Criterion};
use structures::array::Array;
use structures::avl_tree::AvlTree;
use structures::chain_hash_table::ChainHashTable;
use structures::cuckoo_hash_table::CuckooHashTable;
use structures::dlist::DList;
use structures::flist::FList;
use structures::hash_table::HashTable;
use structures::queue::Queue;
use structures::stack::Stack;

const SIZES: [usize; 3] = [100, 1_000, 10_000];

fn bench_array(c: &mut Criterion) {
    let mut group = c.benchmark_group("Array");
    for size in SIZES {
        group.bench_with_input(BenchmarkId::new("push_back", size), &size, |b, &size| {
            b.iter(|| {
                let mut array = Array::default();
                for _ in 0..size {
                    array.push_back("x");
                }
                black_box(array.size())
            });
        });
        group.bench_with_input(BenchmarkId::new("insert_front", size), &size, |b, &size| {
            b.iter(|| {
                let mut array = Array::default();
                for _ in 0..size {
                    array.insert(0, "x");
                }
                black_box(array.size())
            });
        });
    }
    group.finish();
}

fn bench_lists(c: &mut Criterion) {
    let mut group = c.benchmark_group("Lists");
    for size in SIZES {
        // Удаление хвоста: у FList O(n) на операцию, у DList O(1)
        group.bench_with_input(
            BenchmarkId::new("flist_pop_back", size),
            &size,
            |b, &size| {
                b.iter(|| {
                    let mut list = FList::new();
                    for _ in 0..size {
                        list.push_back("x");
                    }
                    for _ in 0..size {
                        black_box(list.pop_back());
                    }
                });
            },
        );
        group.bench_with_input(
            BenchmarkId::new("dlist_pop_back", size),
            &size,
            |b, &size| {
                b.iter(|| {
                    let mut list = DList::new();
                    for _ in 0..size {
                        list.push_back("x");
                    }
                    for _ in 0..size {
                        black_box(list.pop_back());
                    }
                });
            },
        );
    }
    group.finish();
}

fn bench_stack_queue(c: &mut Criterion) {
    let mut group = c.benchmark_group("StackQueue");
    for size in SIZES {
        group.bench_with_input(
            BenchmarkId::new("stack_push_pop", size),
            &size,
            |b, &size| {
                b.iter(|| {
                    let mut stack = Stack::new();
                    for _ in 0..size {
                        stack.push("x");
                    }
                    for _ in 0..size {
                        black_box(stack.pop());
                    }
                });
            },
        );
        group.bench_with_input(
            BenchmarkId::new("queue_push_pop", size),
            &size,
            |b, &size| {
                b.iter(|| {
                    let mut queue = Queue::new();
                    for _ in 0..size {
                        queue.push("x");
                    }
                    for _ in 0..size {
                        black_box(queue.pop());
                    }
                });
            },
        );
    }
    group.finish();
}

fn fill<T: HashTable>(table: &mut T, size: usize) {
    for i in 0..size {
        table.insert(&format!("key{i}"), "v");
    }
}

fn bench_hash_tables(c: &mut Criterion) {
    let mut group = c.benchmark_group("HashTables");
    for size in SIZES {
        group.bench_with_input(BenchmarkId::new("chain_insert", size), &size, |b, &size| {
            b.iter(|| {
                let mut table = ChainHashTable::default();
                fill(&mut table, size);
                black_box(table.size())
            });
        });
        group.bench_with_input(
            BenchmarkId::new("cuckoo_insert", size),
            &size,
            |b, &size| {
                b.iter(|| {
                    let mut table = CuckooHashTable::default();
                    fill(&mut table, size);
                    black_box(table.size())
                });
            },
        );
        let mut chain = ChainHashTable::default();
        fill(&mut chain, size);
        group.bench_with_input(BenchmarkId::new("chain_get", size), &size, |b, &size| {
            b.iter(|| {
                for i in 0..size {
                    black_box(chain.get(&format!("key{i}")));
                }
            });
        });
        let mut cuckoo = CuckooHashTable::default();
        fill(&mut cuckoo, size);
        group.bench_with_input(BenchmarkId::new("cuckoo_get", size), &size, |b, &size| {
            b.iter(|| {
                for i in 0..size {
                    black_box(cuckoo.get(&format!("key{i}")));
                }
            });
        });
    }
    group.finish();
}

fn bench_avl(c: &mut Criterion) {
    let mut group = c.benchmark_group("AvlTree");
    for size in SIZES {
        let count = i32::try_from(size).unwrap_or(i32::MAX);
        group.bench_with_input(BenchmarkId::new("insert", size), &count, |b, &count| {
            b.iter(|| {
                let mut tree = AvlTree::new();
                for i in 0..count {
                    tree.insert(i);
                }
                black_box(tree.height())
            });
        });
    }
    group.finish();
}

criterion_group!(
    benches,
    bench_array,
    bench_lists,
    bench_stack_queue,
    bench_hash_tables,
    bench_avl
);
criterion_main!(benches);
