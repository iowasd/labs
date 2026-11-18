// Демонстрация АВЛ-дерева: сериализация в JSON и бинарный файл,
// загрузка в новый объект и поиск элементов в восстановленной структуре
use std::fs;

use structures::avl_tree::AvlTree;

// Поиск в восстановленной структуре: проверяем, что она работает, а не только печатается
fn show_search(tree: &AvlTree) {
    for value in [5, 9, 100] {
        println!("  contains({value}) -> {}", tree.contains(value));
    }
}

fn main() {
    let mut tree = AvlTree::new();
    for value in [7, 3, 2, 1, 9, 5, 4, 6, 8] {
        tree.insert(value);
    }
    println!(
        "AvlTree: in-order {}, height {}",
        tree.in_order(),
        tree.height()
    );

    // Текстовый формат (JSON)
    if fs::write("avl.json", tree.save_text()).is_err() {
        println!("ERROR: cannot write avl.json");
        return;
    }
    let text = fs::read_to_string("avl.json").unwrap_or_default();
    let mut from_text = AvlTree::default();
    if from_text.load_text(&text) {
        println!(
            "AvlTree from avl.json: in-order {}, height {}",
            from_text.in_order(),
            from_text.height()
        );
        show_search(&from_text);
    } else {
        println!("ERROR: cannot load avl.json");
    }

    // Бинарный формат
    if fs::write("avl.bin", tree.save_binary()).is_err() {
        println!("ERROR: cannot write avl.bin");
        return;
    }
    let bytes = fs::read("avl.bin").unwrap_or_default();
    let mut from_binary = AvlTree::default();
    if from_binary.load_binary(&bytes) {
        println!(
            "AvlTree from avl.bin: in-order {}, height {}",
            from_binary.in_order(),
            from_binary.height()
        );
        show_search(&from_binary);
    } else {
        println!("ERROR: cannot load avl.bin");
    }
}
