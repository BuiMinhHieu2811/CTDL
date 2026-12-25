#pragma once

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "heap_stats.hpp"

namespace drone_mst {

// Fibonacci Heap doi chung theo Slide 2, Slide 4 va Slide 39:
// INSERT Theta(1), DECREASE-KEY Theta(1) amortized, EXTRACT-MIN O(lg n) amortized
template <typename T>
struct FibNode {
    double key;
    T value;
    int degree;
    bool mark;
    FibNode<T>* parent;
    FibNode<T>* child;
    FibNode<T>* left;
    FibNode<T>* right;

    FibNode(double k, const T& val)
        : key(k),
          value(val),
          degree(0),
          mark(false),
          parent(nullptr),
          child(nullptr),
          left(this),
          right(this) {}
};

template <typename T>
class FibonacciHeap {
public:
    using Node = FibNode<T>;

    FibonacciHeap() : min_node_(nullptr), size_(0) {}

    ~FibonacciHeap() { clear(); }

    FibonacciHeap(const FibonacciHeap&) = delete;
    FibonacciHeap& operator=(const FibonacciHeap&) = delete;

    bool empty() const { return min_node_ == nullptr; }
    size_t size() const { return size_; }
    const HeapStats& stats() const { return stats_; }

    void clear() {
        if (min_node_ != nullptr) {
            free_circular_list(min_node_);
            min_node_ = nullptr;
            size_ = 0;
        }
    }

    Node* insert(double key, const T& value) {
        stats_.num_inserts++;
        Node* x = new Node(key, value);
        if (min_node_ == nullptr) {
            min_node_ = x;
        } else {
            insert_into_list(min_node_, x);
            stats_.num_comparisons++;
            if (x->key < min_node_->key) {
                min_node_ = x;
            }
        }
        size_++;
        if (size_ > stats_.peak_nodes) {
            stats_.peak_nodes = size_;
        }
        return x;
    }

    std::pair<double, T> extract_min() {
        if (min_node_ == nullptr) {
            throw std::runtime_error("FibonacciHeap::extract_min called on empty heap");
        }
        stats_.num_extract_mins++;
        Node* z = min_node_;

        // Dua tat ca con cua z len danh sach goc
        if (z->child != nullptr) {
            std::vector<Node*> children;
            Node* c = z->child;
            do {
                children.push_back(c);
                c = c->right;
            } while (c != z->child);

            for (Node* ch : children) {
                remove_from_list(ch);
                ch->parent = nullptr;
                ch->mark = false;
                insert_into_list(min_node_, ch);
            }
            z->child = nullptr;
        }

        std::pair<double, T> result(z->key, z->value);

        if (z == z->right) {
            min_node_ = nullptr;
        } else {
            min_node_ = z->right;
            remove_from_list(z);
            consolidate();
        }
        size_--;
        delete z;
        return result;
    }

    void decrease_key(Node* x, double new_key) {
        if (x == nullptr) {
            throw std::invalid_argument("FibonacciHeap::decrease_key called with nullptr");
        }
        if (new_key > x->key) {
            throw std::invalid_argument("New key is greater than current key");
        }
        stats_.num_decrease_keys++;
        x->key = new_key;
        Node* y = x->parent;
        if (y != nullptr) stats_.num_comparisons++;
        if (y != nullptr && x->key < y->key) {
            cut(x, y);
            cascading_cut(y);
        }
        if (min_node_ != nullptr) stats_.num_comparisons++;
        if (min_node_ == nullptr || x->key < min_node_->key) {
            min_node_ = x;
        }
    }

private:
    Node* min_node_;
    size_t size_;
    HeapStats stats_;

    static void insert_into_list(Node* target, Node* node) {
        node->left = target;
        node->right = target->right;
        target->right->left = node;
        target->right = node;
    }

    static void remove_from_list(Node* node) {
        node->left->right = node->right;
        node->right->left = node->left;
        node->left = node;
        node->right = node;
    }

    void fib_link(Node* y, Node* x) {
        remove_from_list(y);
        y->parent = x;
        y->mark = false;
        if (x->child == nullptr) {
            x->child = y;
        } else {
            insert_into_list(x->child, y);
        }
        x->degree++;
        stats_.num_links++;
    }

    void consolidate() {
        size_t max_deg = static_cast<size_t>(std::floor(std::log2(static_cast<double>(size_ + 1)) * 2.0)) + 4;
        std::vector<Node*> A(max_deg, nullptr);

        std::vector<Node*> roots;
        Node* curr = min_node_;
        do {
            roots.push_back(curr);
            curr = curr->right;
        } while (curr != min_node_);

        if (static_cast<int>(roots.size()) > stats_.max_root_list_len) {
            stats_.max_root_list_len = static_cast<int>(roots.size());
        }

        for (Node* w : roots) {
            Node* x = w;
            size_t d = static_cast<size_t>(x->degree);
            while (d >= A.size()) {
                A.resize(d + 4, nullptr);
            }
            while (A[d] != nullptr) {
                Node* y = A[d];
                stats_.num_comparisons++;
                if (x->key > y->key) {
                    std::swap(x, y);
                }
                fib_link(y, x);
                A[d] = nullptr;
                d++;
                if (d >= A.size()) {
                    A.resize(d + 4, nullptr);
                }
            }
            A[d] = x;
        }

        min_node_ = nullptr;
        for (Node* a : A) {
            if (a != nullptr) {
                a->left = a;
                a->right = a;
                if (min_node_ == nullptr) {
                    min_node_ = a;
                } else {
                    insert_into_list(min_node_, a);
                    stats_.num_comparisons++;
                    if (a->key < min_node_->key) {
                        min_node_ = a;
                    }
                }
            }
        }
    }

    void cut(Node* x, Node* y) {
        if (x->right == x) {
            y->child = nullptr;
        } else {
            if (y->child == x) {
                y->child = x->right;
            }
            remove_from_list(x);
        }
        y->degree--;
        x->parent = nullptr;
        x->mark = false;
        insert_into_list(min_node_, x);
    }

    void cascading_cut(Node* y) {
        Node* z = y->parent;
        if (z != nullptr) {
            if (!y->mark) {
                y->mark = true;
            } else {
                cut(y, z);
                cascading_cut(z);
            }
        }
    }

    void free_circular_list(Node* start) {
        if (!start) return;
        std::vector<Node*> nodes;
        Node* cur = start;
        do {
            nodes.push_back(cur);
            cur = cur->right;
        } while (cur != start);

        for (Node* n : nodes) {
            if (n->child != nullptr) {
                free_circular_list(n->child);
            }
            delete n;
        }
    }
};

}  // namespace drone_mst
