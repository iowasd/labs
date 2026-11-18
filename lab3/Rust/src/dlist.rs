use std::cell::RefCell;
use std::fmt;
use std::rc::{Rc, Weak};

use crate::text_io;

const KIND: &str = "DList";

type Link = Option<Rc<RefCell<Node>>>;

// Узел двусвязного списка. prev хранится как Weak (слабая ссылка),
// чтобы соседние узлы не удерживали друг друга в памяти по кругу
struct Node {
    data: String,
    next: Link,
    prev: Option<Weak<RefCell<Node>>>,
}

fn new_node(data: &str) -> Rc<RefCell<Node>> {
    Rc::new(RefCell::new(Node {
        data: data.to_string(),
        next: None,
        prev: None,
    }))
}

fn prev_of(node: &Rc<RefCell<Node>>) -> Link {
    node.borrow().prev.as_ref().and_then(Weak::upgrade)
}

// Двусвязный список строк: у узла есть ссылки на следующий и предыдущий
pub struct DList {
    head: Link,
    tail: Link,
    size: usize,
}

impl DList {
    pub fn new() -> Self {
        DList {
            head: None,
            tail: None,
            size: 0,
        }
    }

    fn find(&self, value: &str) -> Link {
        let mut current = self.head.clone();
        while let Some(node) = current {
            if node.borrow().data == value {
                return Some(node);
            }
            current = node.borrow().next.clone();
        }
        None
    }

    // Отвязывание узла за O(1): соседи знают друг о друге через prev и next
    fn unlink(&mut self, node: &Rc<RefCell<Node>>) -> String {
        let prev = prev_of(node);
        let next = node.borrow_mut().next.take();
        match &next {
            Some(after) => after.borrow_mut().prev = prev.as_ref().map(Rc::downgrade),
            None => self.tail.clone_from(&prev),
        }
        match &prev {
            Some(before) => before.borrow_mut().next = next,
            None => self.head = next,
        }
        self.size -= 1;
        let value = node.borrow().data.clone();
        value
    }

    pub fn push_front(&mut self, value: &str) {
        let node = new_node(value);
        match self.head.take() {
            Some(old) => {
                old.borrow_mut().prev = Some(Rc::downgrade(&node));
                node.borrow_mut().next = Some(old);
            }
            None => self.tail = Some(node.clone()),
        }
        self.head = Some(node);
        self.size += 1;
    }

    pub fn push_back(&mut self, value: &str) {
        let node = new_node(value);
        match self.tail.take() {
            Some(old) => {
                node.borrow_mut().prev = Some(Rc::downgrade(&old));
                old.borrow_mut().next = Some(node.clone());
            }
            None => self.head = Some(node.clone()),
        }
        self.tail = Some(node);
        self.size += 1;
    }

    pub fn insert_before(&mut self, target: &str, value: &str) -> bool {
        let Some(node) = self.find(target) else {
            return false;
        };
        let Some(prev) = prev_of(&node) else {
            self.push_front(value);
            return true;
        };
        let inserted = new_node(value);
        inserted.borrow_mut().prev = Some(Rc::downgrade(&prev));
        inserted.borrow_mut().next = Some(node.clone());
        node.borrow_mut().prev = Some(Rc::downgrade(&inserted));
        prev.borrow_mut().next = Some(inserted);
        self.size += 1;
        true
    }

    pub fn insert_after(&mut self, target: &str, value: &str) -> bool {
        let Some(node) = self.find(target) else {
            return false;
        };
        let Some(next) = node.borrow().next.clone() else {
            self.push_back(value);
            return true;
        };
        let inserted = new_node(value);
        inserted.borrow_mut().prev = Some(Rc::downgrade(&node));
        inserted.borrow_mut().next = Some(next.clone());
        next.borrow_mut().prev = Some(Rc::downgrade(&inserted));
        node.borrow_mut().next = Some(inserted);
        self.size += 1;
        true
    }

    pub fn pop_front(&mut self) -> Option<String> {
        let head = self.head.clone()?;
        Some(self.unlink(&head))
    }

    // В отличие от односвязного списка удаление хвоста — O(1)
    pub fn pop_back(&mut self) -> Option<String> {
        let tail = self.tail.clone()?;
        Some(self.unlink(&tail))
    }

    pub fn remove_before(&mut self, target: &str) -> Option<String> {
        let node = self.find(target)?;
        let prev = prev_of(&node)?;
        Some(self.unlink(&prev))
    }

    pub fn remove_after(&mut self, target: &str) -> Option<String> {
        let node = self.find(target)?;
        let next = node.borrow().next.clone()?;
        Some(self.unlink(&next))
    }

    pub fn remove_value(&mut self, value: &str) -> bool {
        let Some(node) = self.find(value) else {
            return false;
        };
        self.unlink(&node);
        true
    }
    pub fn contains(&self, value: &str) -> bool {
        self.find(value).is_some()
    }
    pub fn get(&self, index: usize) -> Option<String> {
        self.items().into_iter().nth(index)
    }
    pub fn front(&self) -> Option<String> {
        self.head.as_ref().map(|node| node.borrow().data.clone())
    }
    pub fn back(&self) -> Option<String> {
        self.tail.as_ref().map(|node| node.borrow().data.clone())
    }
    pub fn size(&self) -> usize {
        self.size
    }
    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn clear(&mut self) {
        self.tail = None;
        let mut current = self.head.take();
        while let Some(node) = current {
            current = node.borrow_mut().next.take();
        }
        self.size = 0;
    }
    pub fn items(&self) -> Vec<String> {
        let mut result = Vec::with_capacity(self.size);
        let mut current = self.head.clone();
        while let Some(node) = current {
            result.push(node.borrow().data.clone());
            current = node.borrow().next.clone();
        }
        result
    }

    // Обратный обход по ссылкам prev от хвоста
    pub fn to_string_reverse(&self) -> String {
        let mut result = Vec::with_capacity(self.size);
        let mut current = self.tail.clone();
        while let Some(node) = current {
            result.push(node.borrow().data.clone());
            current = prev_of(&node);
        }
        format!("[{}]", result.join(" "))
    }
    pub fn save_text(&self) -> String {
        text_io::save_items(KIND, self.items())
    }

    pub fn load_text(&mut self, text: &str) -> bool {
        let Some(items) = text_io::load_items(KIND, text) else {
            return false;
        };
        let mut loaded = DList::new();
        for item in &items {
            loaded.push_back(item);
        }
        *self = loaded;
        true
    }

    // Бинарный формат: при ошибке разбора структура остаётся прежней
    pub fn save_binary(&self) -> Vec<u8> {
        text_io::save_items_binary(KIND, self.items())
    }

    pub fn load_binary(&mut self, bytes: &[u8]) -> bool {
        let Some(items) = text_io::load_items_binary(KIND, bytes) else {
            return false;
        };
        let mut loaded = DList::new();
        for item in &items {
            loaded.push_back(item);
        }
        *self = loaded;
        true
    }
}

impl Default for DList {
    fn default() -> Self {
        DList::new()
    }
}

impl Drop for DList {
    fn drop(&mut self) {
        self.clear();
    }
}

impl fmt::Display for DList {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "[{}]", self.items().join(" "))
    }
}
