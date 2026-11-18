// Тесты хеш-функций
use structures::hash_table::*;

#[test]
fn hashes_stay_in_range() {
    for size in [1, 7, 64, 1000] {
        for key in ["", "a", "hello", "очень длинный ключ"] {
            assert!(hash_division(key, size) < size);
            assert!(hash_multiplication(key, size) < size);
        }
    }
}

#[test]
fn key_code_depends_on_order() {
    assert_ne!(key_code("ab"), key_code("ba"));
    assert_eq!(key_code(""), 0);
}
