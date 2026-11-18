// Демонстрация двусвязного списка: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::dlist::DList;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(list: &DList) {
    for value in ["b", "c d", "zzz"] {
        println!("  contains(\"{value}\") -> {}", list.contains(value));
    }
    println!("  get(1) -> {:?}", list.get(1));
    println!("  back() -> {:?}", list.back());
}

fn main() {
    let mut list = DList::new();
    list.push_back("b");
    list.push_back("c d");
    list.push_front("a");
    println!("DList: {list}");

    // Текстовый формат (JSON)
    if fs::write("dlist.json", list.save_text()).is_err() {
        println!("ERROR: cannot write dlist.json");
        return;
    }
    let text = fs::read_to_string("dlist.json").unwrap_or_default();
    let mut from_text = DList::default();
    if from_text.load_text(&text) {
        println!("DList from dlist.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load dlist.json");
    }

    // Бинарный формат
    if fs::write("dlist.bin", list.save_binary()).is_err() {
        println!("ERROR: cannot write dlist.bin");
        return;
    }
    let bytes = fs::read("dlist.bin").unwrap_or_default();
    let mut from_binary = DList::default();
    if from_binary.load_binary(&bytes) {
        println!("DList from dlist.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load dlist.bin");
    }
}
