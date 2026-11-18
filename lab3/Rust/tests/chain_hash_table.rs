// Тесты таблицы с цепочками
use structures::chain_hash_table::ChainHashTable;
use structures::hash_table::HashTable;

#[test]
fn load_factor_stays_at_most_one() {
    let mut table = ChainHashTable::new(4);
    for i in 0..100 {
        table.insert(&i.to_string(), "x");
        assert!(table.load_factor() <= 1.0);
    }
    assert!(table.capacity() >= 100);
}
