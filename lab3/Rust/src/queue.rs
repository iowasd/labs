use std::fmt;

use crate::flist::FList;
use crate::text_io;

const KIND: &str = "Queue";

// Стек (FIFO) на односвязном списке: добавление в хвост, извлечение из головы
#[derive(Default)]
pub struct Queue {
    items: FList,
}

impl Queue {
    pub fn new() -> Self {
        Queue {
            items: FList::new(),
        }
    }

    pub fn push(&mut self, value: &str) {
        self.items.push_back(value);
    }

    pub fn pop(&mut self) -> Option<String> {
        self.items.pop_front()
    }
    pub fn front(&self) -> Option<String> {
        self.items.front()
    }
    pub fn size(&self) -> usize {
        self.items.size()
    }
    pub fn is_empty(&self) -> bool {
        self.items.is_empty()
    }

    pub fn clear(&mut self) {
        self.items.clear();
    }
    pub fn save_text(&self) -> String {
        text_io::save_items(KIND, self.items.items())
    }

    pub fn load_text(&mut self, text: &str) -> bool {
        let Some(items) = text_io::load_items(KIND, text) else {
            return false;
        };
        let mut loaded = FList::new();
        for item in &items {
            loaded.push_back(item);
        }
        self.items = loaded;
        true
    }

    // Бинарный формат: при ошибке разбора структура остаётся прежней
    pub fn save_binary(&self) -> Vec<u8> {
        text_io::save_items_binary(KIND, self.items.items())
    }

    pub fn load_binary(&mut self, bytes: &[u8]) -> bool {
        let Some(items) = text_io::load_items_binary(KIND, bytes) else {
            return false;
        };
        let mut loaded = FList::new();
        for item in &items {
            loaded.push_back(item);
        }
        self.items = loaded;
        true
    }
}

// От начала к концу: (front) [a b c]
impl fmt::Display for Queue {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "(front) {}", self.items)
    }
}
