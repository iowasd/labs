use std::cell::RefCell;
use std::fmt;
use std::rc::Rc;

use crate::text_io;

const KIND: &str = "FList";

// Ссылка на узел. Rc<RefCell<..>> нужен, потому что на последний узел
// указывают сразу двое: предыдущий узел и поле tail
type Link = Option<Rc<RefCell<Node>>>;

struct Node {
    data: String,
    next: Link,
}

fn new_node(data: &str, next: Link) -> Rc<RefCell<Node>> {
    Rc::new(RefCell::new(Node {
        data: data.to_string(),
        next,
    }))
}

fn same(link: &Link, node: &Rc<RefCell<Node>>) -> bool {
    link.as_ref().is_some_and(|other| Rc::ptr_eq(other, node))
}

// Односвязный список строк с указателями на голову и хвост
pub struct FList {
    head: Link,
    tail: Link,
    size: usize,
}

impl FList {
    pub fn new() -> Self {
        FList {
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

    // Предыдущий узел ищется проходом от головы: ссылки назад нет
    fn find_prev(&self, target: &Rc<RefCell<Node>>) -> Link {
        let mut current = self.head.clone();
        while let Some(node) = current {
            if same(&node.borrow().next, target) {
                return Some(node);
            }
            current = node.borrow().next.clone();
        }
        None
    }

    pub fn push_front(&mut self, value: &str) {
        let node = new_node(value, self.head.take());
        if self.tail.is_none() {
            self.tail = Some(node.clone());
        }
        self.head = Some(node);
        self.size += 1;
    }

    pub fn push_back(&mut self, value: &str) {
        let node = new_node(value, None);
        match self.tail.take() {
            Some(old) => old.borrow_mut().next = Some(node.clone()),
            None => self.head = Some(node.clone()),
        }
        self.tail = Some(node);
        self.size += 1;
    }

    pub fn insert_before(&mut self, target: &str, value: &str) -> bool {
        let Some(node) = self.find(target) else {
            return false;
        };
        if same(&self.head, &node) {
            self.push_front(value);
            return true;
        }
        if let Some(prev) = self.find_prev(&node) {
            prev.borrow_mut().next = Some(new_node(value, Some(node)));
            self.size += 1;
        }
        true
    }

    pub fn insert_after(&mut self, target: &str, value: &str) -> bool {
        let Some(node) = self.find(target) else {
            return false;
        };
        let next = node.borrow_mut().next.take();
        let inserted = new_node(value, next);
        node.borrow_mut().next = Some(inserted.clone());
        if same(&self.tail, &node) {
            self.tail = Some(inserted);
        }
        self.size += 1;
        true
    }

    pub fn pop_front(&mut self) -> Option<String> {
        let old = self.head.take()?;
        self.head = old.borrow_mut().next.take();
        if self.head.is_none() {
            self.tail = None;
        }
        self.size -= 1;
        let value = old.borrow().data.clone();
        Some(value)
    }

    // Удаление хвоста: O(n), так как нужен предпоследний узел
    pub fn pop_back(&mut self) -> Option<String> {
        let tail = self.tail.clone()?;
        if same(&self.head, &tail) {
            return self.pop_front();
        }
        let prev = self.find_prev(&tail)?;
        prev.borrow_mut().next = None;
        self.tail = Some(prev);
        self.size -= 1;
        let value = tail.borrow().data.clone();
        Some(value)
    }

    pub fn remove_before(&mut self, target: &str) -> Option<String> {
        let node = self.find(target)?;
        if same(&self.head, &node) {
            return None;
        }
        let victim = self.find_prev(&node)?;
        if same(&self.head, &victim) {
            return self.pop_front();
        }
        let before = self.find_prev(&victim)?;
        before.borrow_mut().next = Some(node);
        self.size -= 1;
        let value = victim.borrow().data.clone();
        Some(value)
    }

    pub fn remove_after(&mut self, target: &str) -> Option<String> {
        let node = self.find(target)?;
        let victim = node.borrow().next.clone()?;
        node.borrow_mut().next = victim.borrow_mut().next.take();
        if same(&self.tail, &victim) {
            self.tail = Some(node);
        }
        self.size -= 1;
        let value = victim.borrow().data.clone();
        Some(value)
    }

    pub fn remove_value(&mut self, value: &str) -> bool {
        let Some(node) = self.find(value) else {
            return false;
        };
        if same(&self.head, &node) {
            self.pop_front();
            return true;
        }
        if let Some(prev) = self.find_prev(&node) {
            prev.borrow_mut().next = node.borrow_mut().next.take();
            if same(&self.tail, &node) {
                self.tail = Some(prev);
            }
            self.size -= 1;
        }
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
    pub fn size(&self) -> usize {
        self.size
    }
    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    // Узлы освобождаются по одному, без рекурсии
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
    pub fn to_string_reverse(&self) -> String {
        let mut items = self.items();
        items.reverse();
        format!("[{}]", items.join(" "))
    }
    pub fn save_text(&self) -> String {
        text_io::save_items(KIND, self.items())
    }

    pub fn load_text(&mut self, text: &str) -> bool {
        let Some(items) = text_io::load_items(KIND, text) else {
            return false;
        };
        let mut loaded = FList::new();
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
        let mut loaded = FList::new();
        for item in &items {
            loaded.push_back(item);
        }
        *self = loaded;
        true
    }
}

impl Default for FList {
    fn default() -> Self {
        FList::new()
    }
}

impl Drop for FList {
    fn drop(&mut self) {
        self.clear();
    }
}

impl fmt::Display for FList {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "[{}]", self.items().join(" "))
    }
}
