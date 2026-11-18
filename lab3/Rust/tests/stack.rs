// Тесты стека
use structures::stack::Stack;
use structures::text_io;

#[test]
fn last_in_first_out() {
    let mut stack = Stack::new();
    stack.push("a");
    stack.push("b");
    stack.push("c");
    assert_eq!(stack.size(), 3);
    assert_eq!(stack.top(), Some("c".to_string()));
    assert_eq!(stack.to_string(), "(top) [c b a]");
    assert_eq!(stack.pop(), Some("c".to_string()));
    assert_eq!(stack.pop(), Some("b".to_string()));
    assert_eq!(stack.pop(), Some("a".to_string()));
    assert_eq!(stack.pop(), None);
    assert_eq!(stack.top(), None);
    assert!(stack.is_empty());
}

#[test]
fn clear_and_text() {
    let mut stack = Stack::default();
    stack.push("x");
    stack.push("y");
    let text = stack.save_text();
    stack.clear();
    assert!(stack.is_empty());
    assert!(stack.load_text(&text));
    assert!(!stack.load_text("{\"kind\":\"Queue\",\"items\":[]}"));
    assert_eq!(stack.to_string(), "(top) [y x]");
    assert_eq!(stack.top(), Some("y".to_string()));
}

#[test]
fn binary_file_round_trip_and_errors() {
    let mut original = Stack::new();
    original.push("a");
    original.push("b c");
    let path = std::env::temp_dir().join("lab3_stack.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = Stack::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.top(), Some("b c".to_string()));
    assert_eq!(loaded.to_string(), original.to_string());
    assert_eq!(loaded.pop(), Some("b c".to_string()));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_items_binary("Queue", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
