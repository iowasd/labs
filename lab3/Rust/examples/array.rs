// Демонстрация динамического массива: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::array::Array;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(array: &Array) {
    for index in [1, 10] {
        println!("  get({index}) -> {:?}", array.get(index));
    }
}

fn main() {
    let mut array = Array::new(4);
    array.push_back("a");
    array.push_back("b c");
    array.push_back("d");
    println!("Array: {array}");

    // Текстовый формат (JSON)
    if fs::write("array.json", array.save_text()).is_err() {
        println!("ERROR: cannot write array.json");
        return;
    }
    let text = fs::read_to_string("array.json").unwrap_or_default();
    let mut from_text = Array::default();
    if from_text.load_text(&text) {
        println!("Array from array.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load array.json");
    }

    // Бинарный формат
    if fs::write("array.bin", array.save_binary()).is_err() {
        println!("ERROR: cannot write array.bin");
        return;
    }
    let bytes = fs::read("array.bin").unwrap_or_default();
    let mut from_binary = Array::default();
    if from_binary.load_binary(&bytes) {
        println!("Array from array.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load array.bin");
    }
}
