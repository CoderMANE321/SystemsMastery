#include "b_tree.hpp"

#include <algorithm>

BTree::BTree(int min_degree) : t_(min_degree), root_(std::make_unique<Node>()) {}

bool BTree::contains(int key) const {
    return contains(root_.get(), key);
}

bool BTree::contains(const Node* node, int key) const {
    int i = 0;
    while (i < static_cast<int>(node->keys.size()) && key > node->keys[i]) ++i;
    if (i < static_cast<int>(node->keys.size()) && key == node->keys[i]) return true;
    if (node->leaf) return false;
    return contains(node->children[i].get(), key);
}

void BTree::split_child(Node* parent, int index) {
    auto& full_child = parent->children[index];
    auto new_node = std::make_unique<Node>();
    new_node->leaf = full_child->leaf;

    const int mid = t_ - 1;
    const int up_key = full_child->keys[mid];

    for (int j = 0; j < t_ - 1; ++j) {
        new_node->keys.push_back(full_child->keys[j + t_]);
    }
    full_child->keys.resize(mid);

    if (!full_child->leaf) {
        for (int j = 0; j < t_; ++j) {
            new_node->children.push_back(std::move(full_child->children[j + t_]));
        }
        full_child->children.resize(t_);
    }

    parent->children.insert(parent->children.begin() + index + 1, std::move(new_node));
    parent->keys.insert(parent->keys.begin() + index, up_key);
}

void BTree::insert_non_full(Node* node, int key) {
    int i = static_cast<int>(node->keys.size()) - 1;

    if (node->leaf) {
        node->keys.push_back(0);
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            --i;
        }
        node->keys[i + 1] = key;
    } else {
        while (i >= 0 && key < node->keys[i]) --i;
        ++i;

        if (static_cast<int>(node->children[i]->keys.size()) == 2 * t_ - 1) {
            split_child(node, i);
            if (key > node->keys[i]) ++i;
        }
        insert_non_full(node->children[i].get(), key);
    }
}

void BTree::insert(int key) {
    if (static_cast<int>(root_->keys.size()) == 2 * t_ - 1) {
        auto new_root = std::make_unique<Node>();
        new_root->leaf = false;
        new_root->children.push_back(std::move(root_));
        split_child(new_root.get(), 0);
        root_ = std::move(new_root);
    }
    insert_non_full(root_.get(), key);
}
