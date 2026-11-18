// Тесты двусвязного списка
use structures::dlist::DList;
use structures::text_io;

fn filled(values: &[&str]) -> DList {
    let mut list = DList::new();
    for value in values {
        list.push_back(value);
    }
    list
}

#[test]
fn push_front_and_back() {
    let mut list = DList::new();
    list.push_back("b");
    list.push_front("a");
    list.push_back("c");
    assert_eq!(list.to_string(), "[a b c]");
    assert_eq!(list.to_string_reverse(), "[c b a]");
    assert_eq!(list.front(), Some("a".to_string()));
    assert_eq!(list.back(), Some("c".to_string()));
}

#[test]
fn empty_list_operations() {
    let mut list = DList::default();
    assert!(list.is_empty());
    assert_eq!(list.pop_front(), None);
    assert_eq!(list.pop_back(), None);
    assert_eq!(list.front(), None);
    assert_eq!(list.back(), None);
    assert_eq!(list.get(0), None);
    assert!(!list.remove_value("x"));
    assert!(!list.insert_before("x", "y"));
    assert!(!list.insert_after("x", "y"));
    assert_eq!(list.remove_before("x"), None);
    assert_eq!(list.remove_after("x"), None);
    assert_eq!(list.to_string_reverse(), "[]");
}

#[test]
fn insert_before_and_after() {
    let mut list = filled(&["b"]);
    assert!(list.insert_before("b", "a"));
    assert!(list.insert_after("b", "d"));
    assert!(list.insert_before("d", "c"));
    assert!(list.insert_after("a", "ab"));
    assert_eq!(list.to_string(), "[a ab b c d]");
    assert_eq!(list.to_string_reverse(), "[d c b ab a]");
}

#[test]
fn pop_front_and_back() {
    let mut list = filled(&["a", "b", "c"]);
    assert_eq!(list.pop_back(), Some("c".to_string()));
    assert_eq!(list.pop_front(), Some("a".to_string()));
    assert_eq!(list.pop_back(), Some("b".to_string()));
    assert!(list.is_empty());
    list.push_front("again");
    assert_eq!(list.to_string_reverse(), "[again]");
}

#[test]
fn remove_before_after_and_value() {
    let mut list = filled(&["a", "b", "c", "d", "e"]);
    assert_eq!(list.remove_before("a"), None);
    assert_eq!(list.remove_after("e"), None);
    assert_eq!(list.remove_before("b"), Some("a".to_string()));
    assert_eq!(list.remove_after("d"), Some("e".to_string()));
    assert!(list.remove_value("c"));
    assert!(!list.remove_value("missing"));
    assert_eq!(list.to_string(), "[b d]");
    assert_eq!(list.to_string_reverse(), "[d b]");
}

#[test]
fn contains_get_clear() {
    let mut list = filled(&["a", "b"]);
    assert!(list.contains("b"));
    assert!(!list.contains("c"));
    assert_eq!(list.get(1), Some("b".to_string()));
    list.clear();
    assert!(list.is_empty());
}

#[test]
fn long_list_drops_without_overflow() {
    let mut list = DList::new();
    for i in 0..200_000 {
        list.push_back(&i.to_string());
    }
    assert_eq!(list.size(), 200_000);
}

#[test]
fn text_round_trip_and_errors() {
    let list = filled(&["first", "second"]);
    let text = list.save_text();
    let mut loaded = DList::new();
    assert!(loaded.load_text(&text));
    assert!(loaded.contains("second"));
    assert!(!loaded.contains("third"));
    assert_eq!(loaded.back(), Some("second".to_string()));
    assert_eq!(loaded.to_string(), list.to_string());
    assert!(!loaded.load_text("{\"kind\":\"FList\",\"items\":[]}"));
    assert!(!loaded.load_text("oops"));
    assert_eq!(loaded.size(), 2);
}

#[test]
fn binary_file_round_trip_and_errors() {
    let original = filled(&["first", "", "second words"]);
    let path = std::env::temp_dir().join("lab3_dlist.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = DList::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.to_string(), original.to_string());
    assert_eq!(loaded.size(), 3);
    assert!(loaded.contains("second words"));
    assert!(loaded.contains(""));
    assert!(!loaded.contains("third"));
    assert_eq!(loaded.get(2), Some("second words".to_string()));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_items_binary("FList", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
