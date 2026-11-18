// Текстовая сериализация в JSON. В каждом документе есть поле kind —
// по нему проверяется, что загружается структура того же типа
use serde::{Deserialize, Serialize};

#[derive(Serialize, Deserialize)]
pub struct ItemsData {
    pub kind: String,
    pub items: Vec<String>,
}

#[derive(Serialize, Deserialize)]
pub struct PairsData {
    pub kind: String,
    pub pairs: Vec<(String, String)>,
}

#[derive(Serialize, Deserialize)]
pub struct NumbersData {
    pub kind: String,
    pub values: Vec<i32>,
}
pub fn save_items(kind: &str, items: Vec<String>) -> String {
    let data = ItemsData {
        kind: kind.to_string(),
        items,
    };
    serde_json::to_string_pretty(&data).unwrap_or_default()
}
pub fn load_items(kind: &str, text: &str) -> Option<Vec<String>> {
    let data: ItemsData = serde_json::from_str(text).ok()?;
    if data.kind != kind {
        return None;
    }
    Some(data.items)
}
pub fn save_pairs(kind: &str, pairs: Vec<(String, String)>) -> String {
    let data = PairsData {
        kind: kind.to_string(),
        pairs,
    };
    serde_json::to_string_pretty(&data).unwrap_or_default()
}
pub fn load_pairs(kind: &str, text: &str) -> Option<Vec<(String, String)>> {
    let data: PairsData = serde_json::from_str(text).ok()?;
    if data.kind != kind {
        return None;
    }
    Some(data.pairs)
}
pub fn save_numbers(kind: &str, values: Vec<i32>) -> String {
    let data = NumbersData {
        kind: kind.to_string(),
        values,
    };
    serde_json::to_string_pretty(&data).unwrap_or_default()
}
pub fn load_numbers(kind: &str, text: &str) -> Option<Vec<i32>> {
    let data: NumbersData = serde_json::from_str(text).ok()?;
    if data.kind != kind {
        return None;
    }
    Some(data.values)
}

// ---------- Бинарный формат (как в C++ части) ----------
// Числа занимают 4 байта, младший байт первым (little-endian).
// Строки пишутся как "длина (4 байта) + байты строки".
// В начале документа — название типа и количество элементов

fn write_u32(out: &mut Vec<u8>, value: u32) {
    out.extend_from_slice(&value.to_le_bytes());
}

fn write_string(out: &mut Vec<u8>, value: &str) {
    write_u32(out, value.len() as u32);
    out.extend_from_slice(value.as_bytes());
}

fn write_header(out: &mut Vec<u8>, kind: &str, count: usize) {
    write_string(out, kind);
    write_u32(out, count as u32);
}

// Чтение идёт по позиции pos; если байтов не хватает, возвращается None
fn read_u32(bytes: &[u8], pos: &mut usize) -> Option<u32> {
    let chunk = bytes.get(*pos..*pos + 4)?;
    *pos += 4;
    Some(u32::from_le_bytes([chunk[0], chunk[1], chunk[2], chunk[3]]))
}

fn read_string(bytes: &[u8], pos: &mut usize) -> Option<String> {
    let length = read_u32(bytes, pos)? as usize;
    let chunk = bytes.get(*pos..*pos + length)?;
    *pos += length;
    String::from_utf8(chunk.to_vec()).ok()
}

// Проверяет название типа и возвращает количество элементов
fn read_header(bytes: &[u8], pos: &mut usize, kind: &str) -> Option<usize> {
    if read_string(bytes, pos)? != kind {
        return None;
    }
    Some(read_u32(bytes, pos)? as usize)
}

pub fn save_items_binary(kind: &str, items: Vec<String>) -> Vec<u8> {
    let mut out = Vec::new();
    write_header(&mut out, kind, items.len());
    for item in &items {
        write_string(&mut out, item);
    }
    out
}

pub fn load_items_binary(kind: &str, bytes: &[u8]) -> Option<Vec<String>> {
    let mut pos = 0;
    let count = read_header(bytes, &mut pos, kind)?;
    let mut items = Vec::new();
    for _ in 0..count {
        items.push(read_string(bytes, &mut pos)?);
    }
    Some(items)
}

pub fn save_pairs_binary(kind: &str, pairs: Vec<(String, String)>) -> Vec<u8> {
    let mut out = Vec::new();
    write_header(&mut out, kind, pairs.len());
    for (key, value) in &pairs {
        write_string(&mut out, key);
        write_string(&mut out, value);
    }
    out
}

pub fn load_pairs_binary(kind: &str, bytes: &[u8]) -> Option<Vec<(String, String)>> {
    let mut pos = 0;
    let count = read_header(bytes, &mut pos, kind)?;
    let mut pairs = Vec::new();
    for _ in 0..count {
        let key = read_string(bytes, &mut pos)?;
        let value = read_string(bytes, &mut pos)?;
        pairs.push((key, value));
    }
    Some(pairs)
}

pub fn save_numbers_binary(kind: &str, values: Vec<i32>) -> Vec<u8> {
    let mut out = Vec::new();
    write_header(&mut out, kind, values.len());
    for value in &values {
        out.extend_from_slice(&value.to_le_bytes());
    }
    out
}

pub fn load_numbers_binary(kind: &str, bytes: &[u8]) -> Option<Vec<i32>> {
    let mut pos = 0;
    let count = read_header(bytes, &mut pos, kind)?;
    let mut values = Vec::new();
    for _ in 0..count {
        values.push(read_u32(bytes, &mut pos)? as i32);
    }
    Some(values)
}
