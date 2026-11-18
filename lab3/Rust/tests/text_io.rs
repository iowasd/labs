// Тесты текстового и бинарного форматов
use structures::text_io::*;

#[test]
fn items_round_trip() {
    let text = save_items("Test", vec!["a".to_string(), "b c".to_string()]);
    assert_eq!(
        load_items("Test", &text),
        Some(vec!["a".to_string(), "b c".to_string()])
    );
}

#[test]
fn wrong_kind_or_broken_json() {
    let text = save_items("Test", vec![]);
    assert_eq!(load_items("Other", &text), None);
    assert_eq!(load_items("Test", "{not json"), None);
    let pairs = save_pairs("P", vec![("k".to_string(), "v".to_string())]);
    assert_eq!(load_pairs("Q", &pairs), None);
    assert_eq!(load_pairs("P", "[]"), None);
    let numbers = save_numbers("N", vec![1, -2]);
    assert_eq!(load_numbers("N", &numbers), Some(vec![1, -2]));
    assert_eq!(load_numbers("M", &numbers), None);
    assert_eq!(load_numbers("N", "1"), None);
}

#[test]
fn binary_round_trip_and_errors() {
    let items = vec!["a".to_string(), String::new(), "b c".to_string()];
    let bytes = save_items_binary("Test", items.clone());
    assert_eq!(load_items_binary("Test", &bytes), Some(items));
    assert_eq!(load_items_binary("Other", &bytes), None);
    assert_eq!(load_items_binary("Test", &bytes[..bytes.len() - 1]), None);
    assert_eq!(load_items_binary("Test", &[]), None);
    assert_eq!(load_items_binary("Test", &[255, 255, 255, 255]), None);
    let pairs = vec![("k".to_string(), "v".to_string())];
    let bytes = save_pairs_binary("P", pairs.clone());
    assert_eq!(load_pairs_binary("P", &bytes), Some(pairs));
    assert_eq!(load_pairs_binary("Q", &bytes), None);
    assert_eq!(load_pairs_binary("P", &bytes[..bytes.len() - 1]), None);
    let bytes = save_numbers_binary("N", vec![1, -2]);
    assert_eq!(load_numbers_binary("N", &bytes), Some(vec![1, -2]));
    assert_eq!(load_numbers_binary("M", &bytes), None);
    assert_eq!(load_numbers_binary("N", &bytes[..bytes.len() - 1]), None);
}
