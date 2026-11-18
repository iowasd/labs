use std::cmp::Ordering;
use std::collections::VecDeque;

use crate::text_io;

const KIND: &str = "AvlTree";

type Link = Option<Box<Node>>;

struct Node {
    data: i32,
    height: i32,
    left: Link,
    right: Link,
}

fn height_of(node: &Link) -> i32 {
    node.as_ref().map_or(0, |inner| inner.height)
}

fn update_height(node: &mut Node) {
    node.height = height_of(&node.left).max(height_of(&node.right)) + 1;
}

// Разность высот левого и правого поддеревьев; у пустого поддерева 0
fn balance_factor(node: &Link) -> i32 {
    node.as_ref()
        .map_or(0, |inner| height_of(&inner.left) - height_of(&inner.right))
}

// Повороты вызываются только при разнице высот 2, поэтому нужный сын всегда есть
fn rotate_left(mut node: Box<Node>) -> Box<Node> {
    let Some(mut pivot) = node.right.take() else {
        return node;
    };
    node.right = pivot.left.take();
    update_height(&mut node);
    pivot.left = Some(node);
    update_height(&mut pivot);
    pivot
}
fn rotate_right(mut node: Box<Node>) -> Box<Node> {
    let Some(mut pivot) = node.left.take() else {
        return node;
    };
    node.left = pivot.right.take();
    update_height(&mut node);
    pivot.right = Some(node);
    update_height(&mut pivot);
    pivot
}

// Восстановление баланса одним или двумя поворотами
fn balance(mut node: Box<Node>) -> Box<Node> {
    update_height(&mut node);
    let factor = height_of(&node.left) - height_of(&node.right);
    if factor > 1 {
        if balance_factor(&node.left) < 0 {
            node.left = node.left.take().map(rotate_left);
        }
        return rotate_right(node);
    }
    if factor < -1 {
        if balance_factor(&node.right) > 0 {
            node.right = node.right.take().map(rotate_right);
        }
        return rotate_left(node);
    }
    node
}
fn insert_node(link: Link, value: i32, inserted: &mut bool) -> Box<Node> {
    let Some(mut node) = link else {
        *inserted = true;
        return Box::new(Node {
            data: value,
            height: 1,
            left: None,
            right: None,
        });
    };
    match value.cmp(&node.data) {
        Ordering::Less => {
            node.left = Some(insert_node(node.left.take(), value, inserted));
        }
        Ordering::Greater => {
            node.right = Some(insert_node(node.right.take(), value, inserted));
        }
        Ordering::Equal => {
            return node;
        }
    }
    balance(node)
}

// Отделение минимального узла поддерева: возвращается (остаток, минимум)
fn remove_min(mut node: Box<Node>) -> (Link, Box<Node>) {
    match node.left.take() {
        None => {
            let rest = node.right.take();
            (rest, node)
        }
        Some(left) => {
            let (rest, minimum) = remove_min(left);
            node.left = rest;
            (Some(balance(node)), minimum)
        }
    }
}

fn remove_node(link: Link, value: i32, removed: &mut bool) -> Link {
    let mut node = link?;
    match value.cmp(&node.data) {
        Ordering::Less => {
            node.left = remove_node(node.left.take(), value, removed);
        }
        Ordering::Greater => {
            node.right = remove_node(node.right.take(), value, removed);
        }
        Ordering::Equal => {
            *removed = true;
            let left = node.left.take();
            let Some(right) = node.right.take() else {
                return left;
            };
            // Узел заменяется минимумом правого поддерева — преемником
            let (rest, mut successor) = remove_min(right);
            successor.right = rest;
            successor.left = left;
            return Some(balance(successor));
        }
    }
    Some(balance(node))
}

fn walk_in(node: &Link, result: &mut Vec<i32>) {
    if let Some(inner) = node {
        walk_in(&inner.left, result);
        result.push(inner.data);
        walk_in(&inner.right, result);
    }
}

fn walk_pre(node: &Link, result: &mut Vec<i32>) {
    if let Some(inner) = node {
        result.push(inner.data);
        walk_pre(&inner.left, result);
        walk_pre(&inner.right, result);
    }
}

fn walk_post(node: &Link, result: &mut Vec<i32>) {
    if let Some(inner) = node {
        walk_post(&inner.left, result);
        walk_post(&inner.right, result);
        result.push(inner.data);
    }
}

fn join(values: &[i32]) -> String {
    values
        .iter()
        .map(ToString::to_string)
        .collect::<Vec<_>>()
        .join(" ")
}

// АВЛ-дерево целых чисел: высоты поддеревьев любого узла отличаются не более чем на 1
#[derive(Default)]
pub struct AvlTree {
    root: Link,
    size: usize,
}

impl AvlTree {
    pub fn new() -> Self {
        AvlTree {
            root: None,
            size: 0,
        }
    }

    pub fn insert(&mut self, value: i32) -> bool {
        let mut inserted = false;
        self.root = Some(insert_node(self.root.take(), value, &mut inserted));
        if inserted {
            self.size += 1;
        }
        inserted
    }

    pub fn remove(&mut self, value: i32) -> bool {
        let mut removed = false;
        self.root = remove_node(self.root.take(), value, &mut removed);
        if removed {
            self.size -= 1;
        }
        removed
    }
    pub fn contains(&self, value: i32) -> bool {
        let mut current = &self.root;
        while let Some(node) = current {
            if value == node.data {
                return true;
            }
            current = if value < node.data {
                &node.left
            } else {
                &node.right
            };
        }
        false
    }
    pub fn size(&self) -> usize {
        self.size
    }
    pub fn height(&self) -> i32 {
        height_of(&self.root)
    }
    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn clear(&mut self) {
        self.root = None;
        self.size = 0;
    }
    pub fn in_order(&self) -> String {
        let mut result = Vec::with_capacity(self.size);
        walk_in(&self.root, &mut result);
        join(&result)
    }
    pub fn pre_order(&self) -> String {
        let mut result = Vec::with_capacity(self.size);
        walk_pre(&self.root, &mut result);
        join(&result)
    }
    pub fn post_order(&self) -> String {
        let mut result = Vec::with_capacity(self.size);
        walk_post(&self.root, &mut result);
        join(&result)
    }

    // Обход в ширину через очередь узлов
    pub fn level_order(&self) -> String {
        let mut result = Vec::with_capacity(self.size);
        let mut queue = VecDeque::new();
        if let Some(root) = &self.root {
            queue.push_back(root);
        }
        while let Some(node) = queue.pop_front() {
            result.push(node.data);
            if let Some(left) = &node.left {
                queue.push_back(left);
            }
            if let Some(right) = &node.right {
                queue.push_back(right);
            }
        }
        join(&result)
    }

    // Значения сохраняются в прямом порядке, при загрузке вставляются заново
    pub fn save_text(&self) -> String {
        let mut values = Vec::with_capacity(self.size);
        walk_pre(&self.root, &mut values);
        text_io::save_numbers(KIND, values)
    }

    pub fn load_text(&mut self, text: &str) -> bool {
        let Some(values) = text_io::load_numbers(KIND, text) else {
            return false;
        };
        let mut loaded = AvlTree::new();
        for value in values {
            loaded.insert(value);
        }
        *self = loaded;
        true
    }

    // Бинарный формат: при ошибке разбора структура остаётся прежней
    pub fn save_binary(&self) -> Vec<u8> {
        let mut values = Vec::with_capacity(self.size);
        walk_pre(&self.root, &mut values);
        text_io::save_numbers_binary(KIND, values)
    }

    pub fn load_binary(&mut self, bytes: &[u8]) -> bool {
        let Some(values) = text_io::load_numbers_binary(KIND, bytes) else {
            return false;
        };
        let mut loaded = AvlTree::new();
        for value in values {
            loaded.insert(value);
        }
        *self = loaded;
        true
    }
}
