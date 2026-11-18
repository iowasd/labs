// Демонстрация хеш-таблицы с цепочками: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::chain_hash_table::ChainHashTable;
use structures::hash_table::HashTable;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(table: &ChainHashTable) {
    for key in ["two", "three words", "zzz"] {
        println!("  get(\"{key}\") -> {:?}", table.get(key));
    }
    println!("  contains(\"one\") -> {}", table.contains("one"));
}

fn main() {
    let mut table = ChainHashTable::default();
    table.insert("one", "1");
    table.insert("two", "2");
    table.insert("three words", "3");
    println!("ChainHashTable: {table}");

    // Текстовый формат (JSON)
    if fs::write("chain.json", table.save_text()).is_err() {
        println!("ERROR: cannot write chain.json");
        return;
    }
    let text = fs::read_to_string("chain.json").unwrap_or_default();
    let mut from_text = ChainHashTable::default();
    if from_text.load_text(&text) {
        println!("ChainHashTable from chain.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load chain.json");
    }

    // Бинарный формат
    if fs::write("chain.bin", table.save_binary()).is_err() {
        println!("ERROR: cannot write chain.bin");
        return;
    }
    let bytes = fs::read("chain.bin").unwrap_or_default();
    let mut from_binary = ChainHashTable::default();
    if from_binary.load_binary(&bytes) {
        println!("ChainHashTable from chain.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load chain.bin");
    }
}
