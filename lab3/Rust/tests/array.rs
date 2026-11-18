// Тесты динамического массива
use structures::array::Array;
use structures::text_io;

fn filled(values: &[&str]) -> Array {
    let mut array = Array::new(1);
    for value in values {
        array.push_back(value);
    }
    array
}

#[test]
fn push_back_grows_capacity() {
    let array = filled(&["0", "1", "2", "3", "4"]);
    assert_eq!(array.size(), 5);
    assert!(array.capacity() >= 5);
    assert_eq!(array.to_string(), "[0 1 2 3 4]");
}

#[test]
fn zero_capacity_becomes_one() {
    let array = Array::new(0);
    assert_eq!(array.capacity(), 1);
    assert!(array.is_empty());
}

#[test]
fn insert_beginning_middle_end() {
    let mut array = filled(&["b"]);
    assert!(array.insert(0, "a"));
    assert!(array.insert(2, "d"));
    assert!(array.insert(2, "c"));
    assert!(!array.insert(10, "x"));
    assert_eq!(array.to_string(), "[a b c d]");
}

#[test]
fn get_set_remove() {
    let mut array = filled(&["a", "b", "c"]);
    assert_eq!(array.get(0), Some("a".to_string()));
    assert_eq!(array.get(3), None);
    assert!(array.set(0, "z"));
    assert!(!array.set(3, "z"));
    assert_eq!(array.remove(1), Some("b".to_string()));
    assert_eq!(array.remove(5), None);
    assert_eq!(array.to_string(), "[z c]");
}

#[test]
fn clear_and_default() {
    let mut array = filled(&["a"]);
    array.clear();
    assert!(array.is_empty());
    assert_eq!(array.to_string(), "[]");
    assert_eq!(Array::default().capacity(), 4);
}

#[test]
fn text_round_trip_and_errors() {
    let array = filled(&["one", "", "three words"]);
    let text = array.save_text();
    let mut loaded = Array::default();
    assert!(loaded.load_text(&text));
    assert_eq!(loaded.get(2), Some("three words".to_string()));
    assert_eq!(loaded.get(3), None);
    assert_eq!(loaded.to_string(), array.to_string());
    assert!(!loaded.load_text("{\"kind\":\"FList\",\"items\":[]}"));
    assert!(!loaded.load_text("broken"));
    assert_eq!(loaded.size(), 3);
}

#[test]
fn binary_file_round_trip_and_errors() {
    let original = filled(&["one", "", "three words"]);
    let path = std::env::temp_dir().join("lab3_array.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = Array::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.to_string(), original.to_string());
    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.get(1), Some(String::new()));
    assert_eq!(loaded.get(2), Some("three words".to_string()));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_items_binary("FList", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
