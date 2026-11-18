// Тесты очереди
use structures::queue::Queue;
use structures::text_io;

#[test]
fn first_in_first_out() {
    let mut queue = Queue::new();
    queue.push("a");
    queue.push("b");
    queue.push("c");
    assert_eq!(queue.size(), 3);
    assert_eq!(queue.front(), Some("a".to_string()));
    assert_eq!(queue.to_string(), "(front) [a b c]");
    assert_eq!(queue.pop(), Some("a".to_string()));
    assert_eq!(queue.pop(), Some("b".to_string()));
    assert_eq!(queue.pop(), Some("c".to_string()));
    assert_eq!(queue.pop(), None);
    assert_eq!(queue.front(), None);
    assert!(queue.is_empty());
}

#[test]
fn clear_and_text() {
    let mut queue = Queue::default();
    queue.push("x");
    queue.push("y");
    let text = queue.save_text();
    queue.clear();
    assert!(queue.is_empty());
    assert!(queue.load_text(&text));
    assert!(!queue.load_text("{\"kind\":\"Stack\",\"items\":[]}"));
    assert_eq!(queue.to_string(), "(front) [x y]");
    assert_eq!(queue.front(), Some("x".to_string()));
}

#[test]
fn binary_file_round_trip_and_errors() {
    let mut original = Queue::new();
    original.push("a");
    original.push("b c");
    let path = std::env::temp_dir().join("lab3_queue.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = Queue::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.front(), Some("a".to_string()));
    assert_eq!(loaded.to_string(), original.to_string());
    assert_eq!(loaded.pop(), Some("a".to_string()));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_items_binary("Stack", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
