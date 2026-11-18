// Тесты АВЛ-дерева
use structures::avl_tree::AvlTree;
use structures::text_io;

fn sample_tree() -> AvlTree {
    let mut tree = AvlTree::new();
    for value in [7, 3, 2, 1, 9, 5, 4, 6, 8] {
        tree.insert(value);
    }
    tree
}

#[test]
fn insert_keeps_balance() {
    let mut tree = AvlTree::new();
    for i in 1..=1023 {
        assert!(tree.insert(i));
    }
    assert_eq!(tree.size(), 1023);
    assert_eq!(tree.height(), 10);
    assert!(!tree.insert(500));
}

#[test]
fn single_and_double_rotations() {
    for order in [[3, 2, 1], [1, 2, 3], [3, 1, 2], [1, 3, 2]] {
        let mut tree = AvlTree::new();
        for value in order {
            tree.insert(value);
        }
        assert_eq!(tree.pre_order(), "2 1 3");
    }
}

#[test]
fn traversals() {
    let tree = sample_tree();
    assert_eq!(tree.in_order(), "1 2 3 4 5 6 7 8 9");
    assert_eq!(tree.pre_order().len(), tree.in_order().len());
    assert_eq!(tree.post_order().len(), tree.in_order().len());
    assert_eq!(&tree.level_order()[..1], &tree.pre_order()[..1]);
    let empty = AvlTree::default();
    assert_eq!(empty.in_order(), "");
    assert_eq!(empty.level_order(), "");
    assert_eq!(empty.height(), 0);
}

#[test]
fn contains_and_remove() {
    let mut tree = sample_tree();
    assert!(tree.contains(5));
    assert!(!tree.contains(42));
    assert!(tree.remove(1));
    assert!(tree.remove(7));
    assert!(tree.remove(3));
    assert!(!tree.remove(42));
    assert_eq!(tree.in_order(), "2 4 5 6 8 9");
    assert_eq!(tree.size(), 6);
}

#[test]
fn remove_everything_stays_balanced() {
    let mut tree = AvlTree::new();
    for i in 0..200 {
        tree.insert((i * 37) % 200);
    }
    for i in (0..200).step_by(2) {
        assert!(tree.remove(i));
        assert!(tree.height() <= 12);
    }
    for i in (1..200).step_by(2) {
        assert!(tree.remove(i));
    }
    assert!(tree.is_empty());
}

#[test]
fn clear_empties_tree() {
    let mut tree = sample_tree();
    tree.clear();
    assert!(tree.is_empty());
    assert_eq!(tree.size(), 0);
}

#[test]
fn text_round_trip_and_errors() {
    let mut tree = sample_tree();
    tree.insert(-15);
    let text = tree.save_text();
    let mut loaded = AvlTree::new();
    assert!(loaded.load_text(&text));
    assert!(loaded.contains(-15));
    assert!(loaded.contains(5));
    assert!(!loaded.contains(100));
    assert_eq!(loaded.in_order(), tree.in_order());
    assert!(!loaded.load_text("{\"kind\":\"Array\",\"values\":[]}"));
    assert!(!loaded.load_text("nope"));
    assert_eq!(loaded.size(), 10);
}

#[test]
fn binary_file_round_trip_and_errors() {
    let mut original = sample_tree();
    original.insert(-15);
    let path = std::env::temp_dir().join("lab3_avl_tree.bin");
    std::fs::write(&path, original.save_binary()).unwrap();
    let bytes = std::fs::read(&path).unwrap();
    let mut loaded = AvlTree::default();
    assert!(loaded.load_binary(&bytes));
    assert_eq!(loaded.in_order(), original.in_order());
    assert_eq!(loaded.size(), 10);
    assert!(loaded.contains(-15));
    assert!(loaded.contains(5));
    assert!(!loaded.contains(100));
    assert!(!loaded.load_binary(&bytes[..bytes.len() - 1]));
    assert!(!loaded.load_binary(&text_io::save_numbers_binary("Array", Vec::new())));
    assert!(!loaded.load_binary(&[]));
    std::fs::remove_file(&path).unwrap();
}
