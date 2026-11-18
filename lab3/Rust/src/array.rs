use std::fmt;

use crate::text_io;

const KIND: &str = "Array";

// Динамический массив строк: при заполнении ёмкость удваивается
pub struct Array {
    data: Box<[String]>,
    size: usize,
}

fn allocate(capacity: usize) -> Box<[String]> {
    (0..capacity).map(|_| String::new()).collect()
}

impl Array {
    pub fn new(capacity: usize) -> Self {
        let capacity = capacity.max(1);
        Array {
            data: allocate(capacity),
            size: 0,
        }
    }

    // Удвоение ёмкости с переносом элементов
    fn grow(&mut self) {
        let mut bigger = allocate(self.data.len() * 2);
        for (target, source) in bigger.iter_mut().zip(self.data[..self.size].iter_mut()) {
            std::mem::swap(target, source);
        }
        self.data = bigger;
    }

    // Добавление в конец: O(1) амортизированно
    pub fn push_back(&mut self, value: &str) {
        if self.size == self.data.len() {
            self.grow();
        }
        self.data[self.size] = value.to_string();
        self.size += 1;
    }

    // Вставка по индексу со сдвигом хвоста: O(n); index == size — вставка в конец
    pub fn insert(&mut self, index: usize, value: &str) -> bool {
        if index > self.size {
            return false;
        }
        if self.size == self.data.len() {
            self.grow();
        }
        let mut i = self.size;
        while i > index {
            self.data.swap(i, i - 1);
            i -= 1;
        }
        self.data[index] = value.to_string();
        self.size += 1;
        true
    }
    pub fn get(&self, index: usize) -> Option<String> {
        if index >= self.size {
            return None;
        }
        Some(self.data[index].clone())
    }

    pub fn set(&mut self, index: usize, value: &str) -> bool {
        if index >= self.size {
            return false;
        }
        self.data[index] = value.to_string();
        true
    }

    // Удаление по индексу со сдвигом хвоста: O(n)
    pub fn remove(&mut self, index: usize) -> Option<String> {
        if index >= self.size {
            return None;
        }
        let removed = std::mem::take(&mut self.data[index]);
        for i in index..self.size - 1 {
            self.data.swap(i, i + 1);
        }
        self.size -= 1;
        Some(removed)
    }
    pub fn size(&self) -> usize {
        self.size
    }
    pub fn capacity(&self) -> usize {
        self.data.len()
    }
    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn clear(&mut self) {
        for item in &mut self.data[..self.size] {
            item.clear();
        }
        self.size = 0;
    }
    pub fn save_text(&self) -> String {
        text_io::save_items(KIND, self.data[..self.size].to_vec())
    }

    // При ошибке разбора массив остаётся прежним
    pub fn load_text(&mut self, text: &str) -> bool {
        let Some(items) = text_io::load_items(KIND, text) else {
            return false;
        };
        let mut loaded = Array::new(items.len());
        for item in &items {
            loaded.push_back(item);
        }
        *self = loaded;
        true
    }

    // Бинарный формат: при ошибке разбора структура остаётся прежней
    pub fn save_binary(&self) -> Vec<u8> {
        text_io::save_items_binary(KIND, self.data[..self.size].to_vec())
    }

    pub fn load_binary(&mut self, bytes: &[u8]) -> bool {
        let Some(items) = text_io::load_items_binary(KIND, bytes) else {
            return false;
        };
        let mut loaded = Array::new(items.len());
        for item in &items {
            loaded.push_back(item);
        }
        *self = loaded;
        true
    }
}

impl Default for Array {
    fn default() -> Self {
        Array::new(4)
    }
}

// Элементы через пробел в квадратных скобках: [a b c]
impl fmt::Display for Array {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "[{}]", self.data[..self.size].join(" "))
    }
}
