// Демонстрация стека: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::stack::Stack;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(stack: &Stack) {
    println!("  top() -> {:?}", stack.top());
    println!("  size() -> {}", stack.size());
}

fn main() {
    let mut stack = Stack::new();
    stack.push("a");
    stack.push("b c");
    stack.push("d");
    println!("Stack: {stack}");

    // Текстовый формат (JSON)
    if fs::write("stack.json", stack.save_text()).is_err() {
        println!("ERROR: cannot write stack.json");
        return;
    }
    let text = fs::read_to_string("stack.json").unwrap_or_default();
    let mut from_text = Stack::default();
    if from_text.load_text(&text) {
        println!("Stack from stack.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load stack.json");
    }

    // Бинарный формат
    if fs::write("stack.bin", stack.save_binary()).is_err() {
        println!("ERROR: cannot write stack.bin");
        return;
    }
    let bytes = fs::read("stack.bin").unwrap_or_default();
    let mut from_binary = Stack::default();
    if from_binary.load_binary(&bytes) {
        println!("Stack from stack.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load stack.bin");
    }
}
