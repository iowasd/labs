use std::fmt;

use crate::hash_table::{hash_division, HashTable};
use crate::text_io;

const KIND: &str = "ChainHashTable";

// Узел цепочки: ключ, значение и следующий узел
struct Node {
    key: String,
    value: String,
    next: Option<Box<Node>>,
}

// Ряд из count пустых корзин
fn empty_buckets(count: usize) -> Vec<Option<Box<Node>>> {
    let mut buckets = Vec::with_capacity(count);
    buckets.resize_with(count, || None);
    buckets
}

// Хеш-таблица с разрешением коллизий методом цепочек
pub struct ChainHashTable {
    buckets: Vec<Option<Box<Node>>>,
    size: usize,
}

impl ChainHashTable {
    pub fn new(capacity: usize) -> Self {
        ChainHashTable {
            buckets: empty_buckets(capacity.max(1)),
            size: 0,
        }
    }
    pub fn capacity(&self) -> usize {
        self.buckets.len()
    }
    pub fn load_factor(&self) -> f64 {
        self.size as f64 / self.capacity() as f64
    }

    fn find(&self, key: &str) -> Option<&Node> {
        let mut current = self.buckets[hash_division(key, self.capacity())].as_deref();
        while let Some(node) = current {
            if node.key == key {
                return Some(node);
            }
            current = node.next.as_deref();
        }
        None
    }

    fn find_mut(&mut self, key: &str) -> Option<&mut Node> {
        let index = hash_division(key, self.capacity());
        let mut current = self.buckets[index].as_deref_mut();
        while let Some(node) = current {
            if node.key == key {
                return Some(node);
            }
            current = node.next.as_deref_mut();
        }
        None
    }

    // Удвоение числа корзин; узлы переносятся без копирования строк
    fn grow(&mut self) {
        let bigger = self.capacity() * 2;
        let old = std::mem::replace(&mut self.buckets, empty_buckets(bigger));
        for mut chain in old {
            while let Some(mut node) = chain {
                chain = node.next.take();
                let index = hash_division(&node.key, bigger);
                node.next = self.buckets[index].take();
                self.buckets[index] = Some(node);
            }
        }
    }
    pub fn pairs(&self) -> Vec<(String, String)> {
        let mut result = Vec::with_capacity(self.size);
        for chain in &self.buckets {
            let mut current = chain.as_deref();
            while let Some(node) = current {
                result.push((node.key.clone(), node.value.clone()));
                current = node.next.as_deref();
            }
        }
        result
    }
}

impl Default for ChainHashTable {
    fn default() -> Self {
        ChainHashTable::new(8)
    }
}

impl HashTable for ChainHashTable {
    fn insert(&mut self, key: &str, value: &str) -> bool {
        if let Some(node) = self.find_mut(key) {
            node.value = value.to_string();
            return false;
        }
        // Коэффициент заполнения не превышает 1
        if self.size + 1 > self.capacity() {
            self.grow();
        }
        let index = hash_division(key, self.capacity());
        let next = self.buckets[index].take();
        self.buckets[index] = Some(Box::new(Node {
            key: key.to_string(),
            value: value.to_string(),
            next,
        }));
        self.size += 1;
        true
    }

    fn get(&self, key: &str) -> Option<String> {
        self.find(key).map(|node| node.value.clone())
    }

    fn remove(&mut self, key: &str) -> bool {
        let index = hash_division(key, self.capacity());
        let mut link = &mut self.buckets[index];
        loop {
            match link {
                None => return false,
                Some(node) if node.key == key => {
                    *link = node.next.take();
                    self.size -= 1;
                    return true;
                }
                Some(node) => link = &mut node.next,
            }
        }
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
        let mut loaded = ChainHashTable::default();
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
        let mut loaded = ChainHashTable::default();
        for (key, value) in &pairs {
            loaded.insert(key, value);
        }
        *self = loaded;
        true
    }
}

// Пары в порядке обхода корзин: {k1: v1, k2: v2}
impl fmt::Display for ChainHashTable {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let parts: Vec<String> = self
            .pairs()
            .iter()
            .map(|(key, value)| format!("{key}: {value}"))
            .collect();
        write!(f, "{{{}}}", parts.join(", "))
    }
}
