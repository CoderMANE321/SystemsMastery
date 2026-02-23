#pragma once

#include <memory>
#include <vector>

class BTree {
public:
    explicit BTree(int min_degree = 2);

    void insert(int key);
    bool contains(int key) const;

private:
    struct Node {
        bool leaf{true};
        std::vector<int> keys;
        std::vector<std::unique_ptr<Node>> children;
    };

    int t_;
    std::unique_ptr<Node> root_;

    bool contains(const Node* node, int key) const;
    void split_child(Node* parent, int index);
    void insert_non_full(Node* node, int key);
};
