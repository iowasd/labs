// Демонстрация хеш-таблицы с хешированием кукушки: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::cuckoo_hash_table::CuckooHashTable;
use structures::hash_table::HashTable;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(table: &CuckooHashTable) {
    for key in ["two", "three words", "zzz"] {
        println!("  get(\"{key}\") -> {:?}", table.get(key));
    }
    println!("  contains(\"one\") -> {}", table.contains("one"));
}

fn main() {
    let mut table = CuckooHashTable::default();
    table.insert("one", "1");
    table.insert("two", "2");
    table.insert("three words", "3");
    println!("CuckooHashTable: {table}");

    // Текстовый формат (JSON)
    if fs::write("cuckoo.json", table.save_text()).is_err() {
        println!("ERROR: cannot write cuckoo.json");
        return;
    }
    let text = fs::read_to_string("cuckoo.json").unwrap_or_default();
    let mut from_text = CuckooHashTable::default();
    if from_text.load_text(&text) {
        println!("CuckooHashTable from cuckoo.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load cuckoo.json");
    }

    // Бинарный формат
    if fs::write("cuckoo.bin", table.save_binary()).is_err() {
        println!("ERROR: cannot write cuckoo.bin");
        return;
    }
    let bytes = fs::read("cuckoo.bin").unwrap_or_default();
    let mut from_binary = CuckooHashTable::default();
    if from_binary.load_binary(&bytes) {
        println!("CuckooHashTable from cuckoo.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load cuckoo.bin");
    }
}
