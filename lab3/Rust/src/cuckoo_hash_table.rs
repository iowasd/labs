use std::fmt;

use crate::hash_table::{hash_division, hash_multiplication, HashTable};
use crate::text_io;

const KIND: &str = "CuckooHashTable";

type Slot = Option<(String, String)>;

// Хеш-таблица кукушки: два массива ячеек, ключ лежит в одной из двух своих ячеек
pub struct CuckooHashTable {
    tables: [Vec<Slot>; 2],
    size: usize,
    rehashes: usize,
}

impl CuckooHashTable {
    pub fn new(capacity: usize) -> Self {
        let capacity = capacity.max(2);
        CuckooHashTable {
            tables: [vec![None; capacity], vec![None; capacity]],
            size: 0,
            rehashes: 0,
        }
    }

    // Размер каждого из двух массивов
    pub fn capacity(&self) -> usize {
        self.tables[0].len()
    }
    pub fn rehash_count(&self) -> usize {
        self.rehashes
    }

    // Первый массив адресуется методом деления, второй — методом умножения
    fn index_of(&self, key: &str, table: usize) -> usize {
        if table == 0 {
            hash_division(key, self.capacity())
        } else {
            hash_multiplication(key, self.capacity())
        }
    }

    // Проверяются ровно две ячейки, поэтому поиск — O(1) в худшем случае
    fn find(&self, key: &str) -> Option<(usize, usize)> {
        (0..2)
            .map(|table| (table, self.index_of(key, table)))
            .find(|&(table, index)| {
                self.tables[table][index]
                    .as_ref()
                    .is_some_and(|(stored, _)| stored == key)
            })
    }

    // Предел вытеснений: при превышении считается, что образовался цикл
    fn max_kicks(&self) -> usize {
        8 + 2 * (usize::BITS - self.capacity().leading_zeros()) as usize
    }

    // Вставка с вытеснениями; при цикле возвращается пара, оставшаяся без места
    fn place(&mut self, mut pair: (String, String)) -> Result<(), (String, String)> {
        let mut table = 0;
        for _ in 0..self.max_kicks() {
            let index = self.index_of(&pair.0, table);
            match self.tables[table][index].replace(pair) {
                None => return Ok(()),
                Some(evicted) => pair = evicted,
            }
            table = 1 - table;
        }
        Err(pair)
    }

    // Перестроение в таблицы вдвое большего размера с повторной вставкой всех ключей
    fn grow(&mut self) {
        let bigger = self.capacity() * 2;
        let old = std::mem::replace(&mut self.tables, [vec![None; bigger], vec![None; bigger]]);
        self.size = 0;
        self.rehashes += 1;
        for (key, value) in old.into_iter().flatten().flatten() {
            self.insert(&key, &value);
        }
    }
    pub fn pairs(&self) -> Vec<(String, String)> {
        self.tables.iter().flatten().flatten().cloned().collect()
    }
}

impl Default for CuckooHashTable {
    fn default() -> Self {
        CuckooHashTable::new(8)
    }
}

impl HashTable for CuckooHashTable {
    fn insert(&mut self, key: &str, value: &str) -> bool {
        if let Some((table, index)) = self.find(key) {
            if let Some(slot) = self.tables[table][index].as_mut() {
                slot.1 = value.to_string();
            }
            return false;
        }
        // Заполнение двух массивов держится не выше 40 %
        if (self.size + 1) * 5 > self.capacity() * 4 {
            self.grow();
        }
        let mut pair = (key.to_string(), value.to_string());
        while let Err(homeless) = self.place(pair) {
            self.grow();
            pair = homeless;
        }
        self.size += 1;
        true
    }

    fn get(&self, key: &str) -> Option<String> {
        let (table, index) = self.find(key)?;
        self.tables[table][index]
            .as_ref()
            .map(|(_, value)| value.clone())
    }

    fn remove(&mut self, key: &str) -> bool {
        let Some((table, index)) = self.find(key) else {
            return false;
        };
        self.tables[table][index] = None;
        self.size -= 1;
        true
    }

    fn size(&self) -> usize {
        self.size
    }

    fn save_text(&self) -> String {
        text_io::save_pairs(KIND, self.pairs())
    }

    fn load_text(&mut self, text: &str) -> bool {
        let Some(pairs) = text_io::load_pairs(KIND, text) else {
            return false;
        };
        let mut loaded = CuckooHashTable::default();
        for (key, value) in &pairs {
            loaded.insert(key, value);
        }
        *self = loaded;
        true
    }

    // Бинарный формат: при ошибке разбора структура остаётся прежней
    fn save_binary(&self) -> Vec<u8> {
        text_io::save_pairs_binary(KIND, self.pairs())
    }

    fn load_binary(&mut self, bytes: &[u8]) -> bool {
        let Some(pairs) = text_io::load_pairs_binary(KIND, bytes) else {
            return false;
        };
        let mut loaded = CuckooHashTable::default();
        for (key, value) in &pairs {
            loaded.insert(key, value);
        }
        *self = loaded;
        true
    }
}

impl fmt::Display for CuckooHashTable {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let parts: Vec<String> = self
            .pairs()
            .iter()
            .map(|(key, value)| format!("{key}: {value}"))
            .collect();
        write!(f, "{{{}}}", parts.join(", "))
    }
}
