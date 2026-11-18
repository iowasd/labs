// Тесты таблицы с хешированием кукушки
use structures::cuckoo_hash_table::CuckooHashTable;
use structures::hash_table::HashTable;

#[test]
fn rehash_count_grows() {
    let mut table = CuckooHashTable::new(2);
    assert_eq!(table.rehash_count(), 0);
    for i in 0..100 {
        table.insert(&i.to_string(), "x");
    }
    assert!(table.rehash_count() > 0);
    assert!(table.capacity() >= 100);
}
