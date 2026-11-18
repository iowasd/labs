// Общие тесты для обеих хеш-таблиц через интерфейс HashTable
use structures::chain_hash_table::ChainHashTable;
use structures::cuckoo_hash_table::CuckooHashTable;
use structures::hash_table::HashTable;

fn insert_get_replace<T: HashTable + Default>() {
    let mut table = T::default();
    assert!(table.is_empty());
    assert!(table.insert("a", "1"));
    assert!(table.insert("b", "2"));
    assert!(!table.insert("a", "10"));
    assert_eq!(table.size(), 2);
    assert_eq!(table.get("a"), Some("10".to_string()));
    assert_eq!(table.get("c"), None);
    assert!(table.contains("b"));
    assert!(!table.contains("c"));
}

fn remove_existing_and_missing<T: HashTable + Default>() {
    let mut table = T::default();
    table.insert("a", "1");
    table.insert("b", "2");
    assert!(table.remove("a"));
    assert!(!table.remove("a"));
    assert!(!table.remove("zzz"));
    assert_eq!(table.size(), 1);
    assert_eq!(table.to_string(), "{b: 2}");
}

fn many_keys<T: HashTable + Default>() {
    let mut table = T::default();
    let count = 2000;
    for i in 0..count {
        table.insert(&format!("key{i}"), &(i * i).to_string());
    }
    assert_eq!(table.size(), count);
    for i in 0..count {
        assert_eq!(table.get(&format!("key{i}")), Some((i * i).to_string()));
    }
    for i in (0..count).step_by(2) {
        assert!(table.remove(&format!("key{i}")));
    }
    assert_eq!(table.size(), count / 2);
    assert!(!table.contains("key0"));
    assert!(table.contains("key1"));
}

fn text_round_trip<T: HashTable + Default>(foreign: &str) {
    let mut table = T::default();
    for i in 0..50 {
        table.insert(&format!("k{i}"), &format!("v{i}"));
    }
    let text = table.save_text();
    let mut loaded = T::default();
    assert!(loaded.load_text(&text));
    assert_eq!(loaded.size(), 50);
    assert_eq!(loaded.get("k42"), Some("v42".to_string()));
    assert!(!loaded.load_text(foreign));
    assert!(!loaded.load_text("broken"));
    assert_eq!(loaded.size(), 50);
}

fn binary_file_round_trip<T: HashTable + Default>(name: &str, foreign: &[u8]) {
    let mut table = T::default();
    for i in 0..50 {
        table.insert(&format!("k {i}"), &format!("v {i}"));
    }
    let path = std::env::temp_dir().join(format!("lab3_{name}.bin"));
    std::fs::write(&path, table.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = T::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.size(), 50);
    assert_eq!(loaded.get("k 42"), Some("v 42".to_string()));
    assert!(!loaded.load_binary(foreign));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert_eq!(loaded.size(), 50);
    std::fs::remove_file(&path).unwrap();
}

fn display_lists_pairs<T: HashTable + Default>() {
    let mut table = T::default();
    assert_eq!(table.to_string(), "{}");
    table.insert("only", "one");
    assert_eq!(table.to_string(), "{only: one}");
    table.insert("second", "two");
    assert!(table.to_string().contains(", "));
}

fn works_through_trait_object(table: &mut dyn HashTable) {
    table.insert("x", "1");
    assert!(table.contains("x"));
    assert!(!table.is_empty());
}

#[test]
fn chain_hash_table_suite() {
    insert_get_replace::<ChainHashTable>();
    remove_existing_and_missing::<ChainHashTable>();
    many_keys::<ChainHashTable>();
    text_round_trip::<ChainHashTable>("{\"kind\":\"CuckooHashTable\",\"pairs\":[]}");
    binary_file_round_trip::<ChainHashTable>("chain", &CuckooHashTable::default().save_binary());
    display_lists_pairs::<ChainHashTable>();
    works_through_trait_object(&mut ChainHashTable::new(1));
}

#[test]
fn cuckoo_hash_table_suite() {
    insert_get_replace::<CuckooHashTable>();
    remove_existing_and_missing::<CuckooHashTable>();
    many_keys::<CuckooHashTable>();
    text_round_trip::<CuckooHashTable>("{\"kind\":\"ChainHashTable\",\"pairs\":[]}");
    binary_file_round_trip::<CuckooHashTable>("cuckoo", &ChainHashTable::default().save_binary());
    display_lists_pairs::<CuckooHashTable>();
    works_through_trait_object(&mut CuckooHashTable::new(1));
}
