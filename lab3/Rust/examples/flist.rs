// Демонстрация односвязного списка: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленном списке
use std::fs;

use structures::flist::FList;

// Поиск в восстановленном списке: проверяем, что он работает, а не только печатается
fn show_search(list: &FList) {
    for value in ["b", "c d", "zzz"] {
        println!("  contains(\"{value}\") -> {}", list.contains(value));
    }
    println!("  get(1) -> {:?}", list.get(1));
}

fn main() {
    let mut list = FList::new();
    list.push_back("b");
    list.push_back("c d");
    list.push_front("a");
    println!("FList: {list}");

    // Текстовый формат (JSON)
    if fs::write("flist.json", list.save_text()).is_err() {
        println!("ERROR: cannot write flist.json");
        return;
    }
    let text = fs::read_to_string("flist.json").unwrap_or_default();
    let mut from_text = FList::new();
    if from_text.load_text(&text) {
        println!("FList from flist.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load flist.json");
    }

    // Бинарный формат
    if fs::write("flist.bin", list.save_binary()).is_err() {
        println!("ERROR: cannot write flist.bin");
        return;
    }
    let bytes = fs::read("flist.bin").unwrap_or_default();
    let mut from_binary = FList::new();
    if from_binary.load_binary(&bytes) {
        println!("FList from flist.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load flist.bin");
    }
}
