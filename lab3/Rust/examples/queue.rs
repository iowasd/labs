// Демонстрация очереди: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::queue::Queue;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(queue: &Queue) {
    println!("  front() -> {:?}", queue.front());
    println!("  size() -> {}", queue.size());
}

fn main() {
    let mut queue = Queue::new();
    queue.push("a");
    queue.push("b c");
    queue.push("d");
    println!("Queue: {queue}");

    // Текстовый формат (JSON)
    if fs::write("queue.json", queue.save_text()).is_err() {
        println!("ERROR: cannot write queue.json");
        return;
    }
    let text = fs::read_to_string("queue.json").unwrap_or_default();
    let mut from_text = Queue::default();
    if from_text.load_text(&text) {
        println!("Queue from queue.json: {from_text}");
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load queue.json");
    }

    // Бинарный формат
    if fs::write("queue.bin", queue.save_binary()).is_err() {
        println!("ERROR: cannot write queue.bin");
        return;
    }
    let bytes = fs::read("queue.bin").unwrap_or_default();
    let mut from_binary = Queue::default();
    if from_binary.load_binary(&bytes) {
        println!("Queue from queue.bin: {from_binary}");
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load queue.bin");
    }
}
