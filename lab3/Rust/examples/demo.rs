// Демонстрация: работа структур, полиморфизм через трейт HashTable и JSON-сериализация
use std::fs;

use structures::array::Array;
use structures::avl_tree::AvlTree;
use structures::chain_hash_table::ChainHashTable;
use structures::cuckoo_hash_table::CuckooHashTable;
use structures::dlist::DList;
use structures::flist::FList;
use structures::hash_table::HashTable;
use structures::queue::Queue;
use structures::stack::Stack;

// Одна функция для любой реализации трейта (динамическая диспетчеризация через dyn)
fn fill_table(table: &mut dyn HashTable) {
    table.insert("one", "1");
    table.insert("two", "2");
    table.insert("three", "3");
}

fn main() {
    let mut array = Array::default();
    let mut flist = FList::new();
    let mut dlist = DList::new();
    let mut stack = Stack::new();
    let mut queue = Queue::new();
    for value in ["a", "b", "c"] {
        array.push_back(value);
        flist.push_back(value);
        dlist.push_back(value);
        stack.push(value);
        queue.push(value);
    }
    println!("Array: {array}");
    println!("FList: {flist} reverse {}", flist.to_string_reverse());
    println!("DList: {dlist} reverse {}", dlist.to_string_reverse());
    println!("Stack: {stack}");
    println!("Queue: {queue}");

    let mut chain = ChainHashTable::default();
    let mut cuckoo = CuckooHashTable::default();
    fill_table(&mut chain);
    fill_table(&mut cuckoo);
    println!("Chain: {chain}");
    println!("Cuckoo: {cuckoo}");

    let mut tree = AvlTree::new();
    for value in [7, 3, 2, 1, 9, 5, 4, 6, 8] {
        tree.insert(value);
    }
    println!(
        "AVL in-order: {}, height {}",
        tree.in_order(),
        tree.height()
    );

    // Сохранение в JSON-файл и загрузка в новый объект
    if fs::write("stack.json", stack.save_text()).is_err() {
        println!("ERROR: cannot write stack.json");
        return;
    }
    let text = fs::read_to_string("stack.json").unwrap_or_default();
    let mut restored = Stack::new();
    if restored.load_text(&text) {
        println!("Stack from stack.json: {restored}");
    } else {
        println!("ERROR: cannot load stack.json");
    }

    // Сохранение в бинарный файл и загрузка в новый объект
    if fs::write("stack.bin", stack.save_binary()).is_err() {
        println!("ERROR: cannot write stack.bin");
        return;
    }
    let bytes = fs::read("stack.bin").unwrap_or_default();
    let mut from_binary = Stack::new();
    if from_binary.load_binary(&bytes) {
        println!("Stack from stack.bin: {from_binary}");
    } else {
        println!("ERROR: cannot load stack.bin");
    }
}
