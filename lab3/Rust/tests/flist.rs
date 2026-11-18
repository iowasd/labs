// Тесты односвязного списка
use structures::flist::FList;
use structures::text_io;

fn filled(values: &[&str]) -> FList {
    let mut list = FList::new();
    for value in values {
        list.push_back(value);
    }
    list
}

#[test]
fn push_front_and_back() {
    let mut list = FList::new();
    list.push_back("b");
    list.push_front("a");
    list.push_back("c");
    assert_eq!(list.to_string(), "[a b c]");
    assert_eq!(list.to_string_reverse(), "[c b a]");
    assert_eq!(list.size(), 3);
    assert_eq!(list.front(), Some("a".to_string()));
}

#[test]
fn empty_list_operations() {
    let mut list = FList::default();
    assert!(list.is_empty());
    assert_eq!(list.pop_front(), None);
    assert_eq!(list.pop_back(), None);
    assert_eq!(list.front(), None);
    assert_eq!(list.get(0), None);
    assert!(!list.remove_value("x"));
    assert!(!list.insert_before("x", "y"));
    assert!(!list.insert_after("x", "y"));
    assert_eq!(list.remove_before("x"), None);
    assert_eq!(list.remove_after("x"), None);
    assert_eq!(list.to_string(), "[]");
}

#[test]
fn insert_before_and_after() {
    let mut list = filled(&["b"]);
    assert!(list.insert_before("b", "a"));
    assert!(list.insert_after("b", "d"));
    assert!(list.insert_before("d", "c"));
    assert!(list.insert_after("a", "ab"));
    assert_eq!(list.to_string(), "[a ab b c d]");
    list.push_back("e");
    assert_eq!(list.to_string_reverse(), "[e d c b ab a]");
}

#[test]
fn pop_front_and_back() {
    let mut list = filled(&["a", "b", "c"]);
    assert_eq!(list.pop_back(), Some("c".to_string()));
    assert_eq!(list.pop_front(), Some("a".to_string()));
    assert_eq!(list.pop_back(), Some("b".to_string()));
    assert!(list.is_empty());
    list.push_back("again");
    assert_eq!(list.to_string(), "[again]");
}

#[test]
fn remove_before_and_after() {
    let mut list = filled(&["a", "b", "c", "d", "e"]);
    assert_eq!(list.remove_before("a"), None);
    assert_eq!(list.remove_after("e"), None);
    assert_eq!(list.remove_before("b"), Some("a".to_string()));
    assert_eq!(list.remove_before("e"), Some("d".to_string()));
    assert_eq!(list.remove_after("c"), Some("e".to_string()));
    assert_eq!(list.remove_after("b"), Some("c".to_string()));
    assert_eq!(list.to_string(), "[b]");
    list.push_back("z");
    assert_eq!(list.to_string_reverse(), "[z b]");
}

#[test]
fn remove_value_head_middle_tail() {
    let mut list = filled(&["a", "b", "c", "d"]);
    assert!(list.remove_value("b"));
    assert!(list.remove_value("a"));
    assert!(list.remove_value("d"));
    assert!(!list.remove_value("missing"));
    assert_eq!(list.to_string(), "[c]");
    list.push_back("e");
    assert_eq!(list.to_string_reverse(), "[e c]");
}

#[test]
fn contains_get_clear() {
    let mut list = filled(&["a", "b"]);
    assert!(list.contains("b"));
    assert!(!list.contains("c"));
    assert_eq!(list.get(1), Some("b".to_string()));
    assert_eq!(list.get(2), None);
    list.clear();
    assert!(list.is_empty());
}

#[test]
fn long_list_drops_without_overflow() {
    let mut list = FList::new();
    for i in 0..200_000 {
        list.push_front(&i.to_string());
    }
    assert_eq!(list.size(), 200_000);
}

#[test]
fn text_round_trip_and_errors() {
    let list = filled(&["first", "second"]);
    let text = list.save_text();
    let mut loaded = FList::new();
    assert!(loaded.load_text(&text));
    assert_eq!(loaded.to_string(), list.to_string());
    assert!(loaded.contains("second"));
    assert!(!loaded.contains("third"));
    assert_eq!(loaded.get(0), Some("first".to_string()));
    assert!(!loaded.load_text("{\"kind\":\"Array\",\"items\":[]}"));
    assert!(!loaded.load_text("oops"));
    assert_eq!(loaded.to_string(), "[first second]");
}

#[test]
fn binary_file_round_trip_and_errors() {
    let original = filled(&["first", "", "second words"]);
    let path = std::env::temp_dir().join("lab3_flist.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = FList::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.to_string(), original.to_string());
    assert_eq!(loaded.size(), 3);
    assert!(loaded.contains("second words"));
    assert!(loaded.contains(""));
    assert!(!loaded.contains("third"));
    assert_eq!(loaded.get(2), Some("second words".to_string()));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_items_binary("Array", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
