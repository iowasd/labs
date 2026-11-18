use std::fmt::Display;

// Интерфейс хеш-таблицы «строка → строка» (аналог абстрактного класса HashTable в C++)
pub trait HashTable: Display {
    // true, если ключ новый; для существующего ключа значение заменяется
    fn insert(&mut self, key: &str, value: &str) -> bool;
    fn get(&self, key: &str) -> Option<String>;
    fn remove(&mut self, key: &str) -> bool;
    fn size(&self) -> usize;
    fn save_text(&self) -> String;
    fn load_text(&mut self, text: &str) -> bool;
    fn save_binary(&self) -> Vec<u8>;
    fn load_binary(&mut self, bytes: &[u8]) -> bool;

    // Общая для всех реализаций логика через обязательные методы
    fn contains(&self, key: &str) -> bool {
        self.get(key).is_some()
    }

    fn is_empty(&self) -> bool {
        self.size() == 0
    }
}

// Код строки по схеме Горнера
pub fn key_code(key: &str) -> u64 {
    key.bytes().fold(0_u64, |code, byte| {
        code.wrapping_mul(131).wrapping_add(u64::from(byte))
    })
}

// Метод деления: остаток от деления кода на размер таблицы
pub fn hash_division(key: &str, table_size: usize) -> usize {
    let size = table_size as u64;
    usize::try_from(key_code(key) % size).unwrap_or(0)
}

// Метод умножения: дробная часть произведения кода на (sqrt(5) - 1) / 2
pub fn hash_multiplication(key: &str, table_size: usize) -> usize {
    let golden = 0.618_033_988_749_894_9_f64;
    let product = (key_code(key) % 1_000_000_007) as f64 * golden;
    let index = (product.fract() * table_size as f64) as usize;
    index.min(table_size - 1)
}
