#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "heap_stats.hpp"

namespace drone_mst {

// Bieu dien nut cay nhi thuc theo quy tac "Left-Child, Right-Sibling"
// Bam sat Slides 15-17 cua Lecture 9-BinomHeaps.ppt
template <typename T>
struct BinomialNode {
    double key;
    T value;
    int degree;
    BinomialNode<T>* p;        // Con tro cha p[x]
    BinomialNode<T>* child;    // Con tro con trai nhat child[x]
    BinomialNode<T>* sibling;  // Con tro anh em ben phai sibling[x]

    BinomialNode(double k, const T& val)
        : key(k), value(val), degree(0), p(nullptr), child(nullptr), sibling(nullptr) {}
};

// Lop chinh sach cap nhat ban do vi tri nut cho thao tac DECREASE-KEY O(lg n)
// Khac phuc viec Binomial Heap khong ho tro SEARCH hieu qua (Slide 5 & Slide 33 dong 8)
template <typename T>
struct NoPosMap {
    void set(const T&, BinomialNode<T>*) {}
    void clear(const T&) {}
};

struct IntPosMap {
    std::vector<BinomialNode<int>*>* table = nullptr;

    explicit IntPosMap(std::vector<BinomialNode<int>*>* t = nullptr) : table(t) {}

    void set(int v, BinomialNode<int>* node) {
        if (table && v >= 0 && static_cast<size_t>(v) < table->size()) {
            (*table)[static_cast<size_t>(v)] = node;
        }
    }

    void clear(int v) {
        if (table && v >= 0 && static_cast<size_t>(v) < table->size()) {
            (*table)[static_cast<size_t>(v)] = nullptr;
        }
    }
};

// Dong nhi thuc (Binomial Heap) - Bam sat Slides 18-35 cua Lecture 9-BinomHeaps.ppt
// Tham so CacheMin = true kich hoat bien the cai tien Min-Cached Binomial Heap (MINIMUM O(1))
template <typename T, typename PosMap = NoPosMap<T>, bool CacheMin = false>
class BinomialHeap {
public:
    using Node = BinomialNode<T>;

    BinomialHeap() : head_(nullptr), min_cache_(nullptr), size_(0), pos_map_() {}

    explicit BinomialHeap(PosMap pm)
        : head_(nullptr), min_cache_(nullptr), size_(0), pos_map_(pm) {}

    ~BinomialHeap() {
        clear();
    }

    // Cam copy tranh double-free con tro; ho tro move
    BinomialHeap(const BinomialHeap&) = delete;
    BinomialHeap& operator=(const BinomialHeap&) = delete;

    BinomialHeap(BinomialHeap&& other) noexcept
        : head_(other.head_),
          min_cache_(other.min_cache_),
          size_(other.size_),
          pos_map_(other.pos_map_),
          stats_(other.stats_) {
        other.head_ = nullptr;
        other.min_cache_ = nullptr;
        other.size_ = 0;
    }

    BinomialHeap& operator=(BinomialHeap&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            min_cache_ = other.min_cache_;
            size_ = other.size_;
            pos_map_ = other.pos_map_;
            stats_ = other.stats_;
            other.head_ = nullptr;
            other.min_cache_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    // MAKE-BINOMIAL-HEAP() - Theta(1) (Slide 18)
    static BinomialHeap make_heap(PosMap pm = PosMap()) {
        return BinomialHeap(pm);
    }

    bool empty() const { return head_ == nullptr; }
    size_t size() const { return size_; }
    Node* head() const { return head_; }
    const HeapStats& stats() const { return stats_; }
    HeapStats& mutable_stats() { return stats_; }

    void set_pos_map(PosMap pm) { pos_map_ = pm; }

    void clear() {
        free_subtree(head_);
        head_ = nullptr;
        min_cache_ = nullptr;
        size_ = 0;
    }

    // BINOMIAL-HEAP-MINIMUM(H) - O(lg n) (Slide 19), hoac O(1) neu CacheMin = true
    Node* minimum() const {
        if (CacheMin) {
            return min_cache_;
        }
        Node* y = nullptr;
        Node* x = head_;
        double min_key = std::numeric_limits<double>::infinity();
        while (x != nullptr) {
            if (x->key < min_key || y == nullptr) {
                min_key = x->key;
                y = x;
            }
            x = x->sibling;
        }
        return y;
    }

    // BINOMIAL-HEAP-UNION(H1, H2) - O(lg n) (Slides 22-27)
    // Hop nhat 'other' vao 'this'; 'other' tro thanh rong (theo dung dinh nghia Slide 1)
    void union_with(BinomialHeap& other) {
        stats_.num_unions++;
        if (other.head_ == nullptr) {
            return;
        }
        if (head_ == nullptr) {
            head_ = other.head_;
            size_ = other.size_;
            min_cache_ = other.min_cache_;
            other.head_ = nullptr;
            other.min_cache_ = nullptr;
            other.size_ = 0;
            if (CacheMin && min_cache_ == nullptr && head_ != nullptr) {
                recompute_min_cache();
            }
            update_peak_and_root_stats();
            return;
        }

        // Buoc 1: BINOMIAL-HEAP-MERGE(H1, H2) (Slide 21)
        head_ = merge_root_lists(head_, other.head_);
        size_ += other.size_;
        other.head_ = nullptr;
        other.min_cache_ = nullptr;
        other.size_ = 0;

        if (head_ == nullptr) {
            min_cache_ = nullptr;
            return;
        }

        // Buoc 2: Duyet danh sach goc va xu ly 4 truong hop (Slides 22-24)
        Node* prev_x = nullptr;
        Node* x = head_;
        Node* next_x = x->sibling;

        while (next_x != nullptr) {
            stats_.num_union_steps++;  // so sanh bac, khong phai so sanh khoa
            // Truong hop 1 va 2 (Slide 22a, 22b):
            // degree[x] != degree[next-x] hoac co 3 cay lien tiep cung bac
            if ((x->degree != next_x->degree) ||
                (next_x->sibling != nullptr && next_x->sibling->degree == x->degree)) {
                prev_x = x;
                x = next_x;
            } else {
                stats_.num_comparisons++;
                if (x->key <= next_x->key) {
                    // Truong hop 3 (Slide 22c): key[x] <= key[next-x]
                    x->sibling = next_x->sibling;
                    binomial_link(next_x, x);
                } else {
                    // Truong hop 4 (Slide 22d): key[x] > key[next-x]
                    if (prev_x == nullptr) {
                        head_ = next_x;
                    } else {
                        prev_x->sibling = next_x;
                    }
                    binomial_link(x, next_x);
                    x = next_x;
                }
            }
            next_x = x->sibling;
        }

        update_peak_and_root_stats();
        if (CacheMin) {
            recompute_min_cache();
        }
    }

    // BINOMIAL-HEAP-INSERT(H, x) - O(lg n) (Slide 28)
    // So phep LINK khau hao la O(1), nhung UNION van duyet het danh sach goc nen tong chi phi la O(lg n)
    Node* insert(double key, const T& value) {
        stats_.num_inserts++;
        Node* x = new Node(key, value);
        pos_map_.set(value, x);

        BinomialHeap single(pos_map_);
        single.head_ = x;
        single.min_cache_ = x;
        single.size_ = 1;

        union_with(single);
        return x;
    }

    // BINOMIAL-HEAP-EXTRACT-MIN(H) - O(lg n) (Slides 29-31)
    std::pair<double, T> extract_min() {
        if (head_ == nullptr) {
            throw std::runtime_error("BinomialHeap::extract_min called on empty heap");
        }
        stats_.num_extract_mins++;

        // 1. Tim goc x co khoa nho nhat va nut dung truoc no trong danh sach goc
        Node* min_prev = nullptr;
        Node* min_node = head_;
        Node* prev = head_;
        Node* curr = head_->sibling;

        while (curr != nullptr) {
            stats_.num_comparisons++;
            if (curr->key < min_node->key) {
                min_node = curr;
                min_prev = prev;
            }
            prev = curr;
            curr = curr->sibling;
        }

        // 2. Loai bo min_node khoi danh sach cac goc cua H
        if (min_prev == nullptr) {
            head_ = min_node->sibling;
        } else {
            min_prev->sibling = min_node->sibling;
        }

        // 3. Dao nguoc danh sach con cua min_node tao thanh H' (Slide 29)
        // Dong thoi xoa con tro cha p[c] = NIL de tranh dangling pointer!
        Node* rev_head = nullptr;
        Node* child = min_node->child;
        size_t child_tree_nodes = 0;
        if (min_node->degree > 0) {
            child_tree_nodes = (static_cast<size_t>(1) << min_node->degree) - 1;
        }
        while (child != nullptr) {
            Node* next_child = child->sibling;
            child->p = nullptr;
            child->sibling = rev_head;
            rev_head = child;
            child = next_child;
        }

        std::pair<double, T> result(min_node->key, min_node->value);
        pos_map_.clear(min_node->value);

        // Tru so nut thuoc cay bi tach khoi size_ truoc khi union lai H'
        size_ -= (child_tree_nodes + 1);
        delete min_node;

        // 4. H <- BINOMIAL-HEAP-UNION(H, H')
        if (rev_head != nullptr) {
            BinomialHeap h_prime(pos_map_);
            h_prime.head_ = rev_head;
            h_prime.size_ = child_tree_nodes;
            union_with(h_prime);
        } else {
            update_peak_and_root_stats();
            if (CacheMin) {
                recompute_min_cache();
            }
        }

        return result;
    }

    // BINOMIAL-HEAP-DECREASE-KEY(H, x, k) - O(lg n) (Slides 32-34)
    void decrease_key(Node* x, double new_key) {
        if (x == nullptr) {
            throw std::invalid_argument("BinomialHeap::decrease_key called with nullptr");
        }
        if (new_key > x->key) {
            throw std::invalid_argument("New key is greater than current key");
        }
        stats_.num_decrease_keys++;
        x->key = new_key;
        Node* y = x;
        Node* z = y->p;

        while (z != nullptr && y->key < z->key) {
            stats_.num_comparisons++;
            stats_.num_key_swaps++;
            std::swap(y->key, z->key);
            std::swap(y->value, z->value);
            // Cap nhat dong bo bang anh xa con tro (Slide 33 dong 8)
            pos_map_.set(y->value, y);
            pos_map_.set(z->value, z);

            y = z;
            z = y->p;
        }
        if (z != nullptr) {
            stats_.num_comparisons++;
        }

        if (CacheMin && y->p == nullptr) {
            if (min_cache_ != nullptr) stats_.num_comparisons++;
            if (min_cache_ == nullptr || y->key < min_cache_->key) {
                min_cache_ = y;
            }
        }
    }

    // BINOMIAL-HEAP-DELETE(H, x) - O(lg n) (Slide 35)
    void remove(Node* x) {
        if (x == nullptr) return;
        stats_.num_deletes++;
        decrease_key(x, -std::numeric_limits<double>::infinity());
        extract_min();
    }

    // Kiem tra toan bo bat bien cua Binomial Heap (dung cho Unit Tests)
    bool verify_invariants(std::string* err_msg = nullptr) const {
        size_t counted = 0;
        int prev_deg = -1;
        int root_count = 0;
        Node* r = head_;
        while (r != nullptr) {
            if (r->p != nullptr) {
                if (err_msg) *err_msg = "Root node has non-null parent";
                return false;
            }
            if (r->degree <= prev_deg) {
                if (err_msg) *err_msg = "Root degrees are not strictly increasing";
                return false;
            }
            prev_deg = r->degree;
            root_count++;

            size_t sub_nodes = 0;
            if (!verify_binomial_tree(r, r->degree, sub_nodes, err_msg)) {
                return false;
            }
            size_t expected_nodes = static_cast<size_t>(1) << r->degree;
            if (sub_nodes != expected_nodes) {
                if (err_msg) *err_msg = "Binomial tree B_k does not have 2^k nodes";
                return false;
            }
            counted += sub_nodes;
            r = r->sibling;
        }
        if (counted != size_) {
            if (err_msg) *err_msg = "Counted nodes != tracked size_";
            return false;
        }
        if (size_ > 0) {
            int max_allowed = static_cast<int>(std::floor(std::log2(static_cast<double>(size_)))) + 1;
            if (root_count > max_allowed) {
                if (err_msg) *err_msg = "Root list exceeds floor(lg n) + 1";
                return false;
            }
        }
        if (CacheMin) {
            Node* true_min = nullptr;
            Node* cur = head_;
            while (cur != nullptr) {
                if (!true_min || cur->key < true_min->key) true_min = cur;
                cur = cur->sibling;
            }
            if ((true_min == nullptr) != (min_cache_ == nullptr)) {
                if (err_msg) *err_msg = "Min cache null mismatch";
                return false;
            }
            if (true_min && min_cache_->key != true_min->key) {
                if (err_msg) *err_msg = "Min cache key does not match true minimum";
                return false;
            }
        }
        return true;
    }

    // Xuat cau truc rung cay nhi thuc ra JSON de hien thi truc quan tren Tab 2
    std::string export_forest_json() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(4);
        oss << "[";
        Node* r = head_;
        bool first = true;
        while (r != nullptr) {
            if (!first) oss << ",";
            first = false;
            export_node_json(r, oss);
            r = r->sibling;
        }
        oss << "]";
        return oss.str();
    }

private:
    Node* head_;
    Node* min_cache_;
    size_t size_;
    PosMap pos_map_;
    HeapStats stats_;

    // BINOMIAL-LINK(y, z) - O(1) (Slide 20): gan cay goc y lam con trai nhat cua z
    void binomial_link(Node* y, Node* z) {
        y->p = z;
        y->sibling = z->child;
        z->child = y;
        z->degree += 1;
        stats_.num_links++;
    }

    // BINOMIAL-HEAP-MERGE(H1, H2) - O(lg n) (Slide 21)
    Node* merge_root_lists(Node* h1, Node* h2) {
        if (h1 == nullptr) return h2;
        if (h2 == nullptr) return h1;

        Node* head = nullptr;
        Node* tail = nullptr;

        auto append = [&](Node*& src) {
            if (head == nullptr) {
                head = tail = src;
            } else {
                tail->sibling = src;
                tail = src;
            }
            src = src->sibling;
        };

        while (h1 != nullptr && h2 != nullptr) {
            if (h1->degree <= h2->degree) {
                append(h1);
            } else {
                append(h2);
            }
        }
        while (h1 != nullptr) append(h1);
        while (h2 != nullptr) append(h2);
        return head;
    }

    void update_peak_and_root_stats() {
        if (size_ > stats_.peak_nodes) {
            stats_.peak_nodes = size_;
        }
        int len = 0;
        Node* cur = head_;
        while (cur != nullptr) {
            len++;
            cur = cur->sibling;
        }
        if (len > stats_.max_root_list_len) {
            stats_.max_root_list_len = len;
        }
    }

    void recompute_min_cache() {
        min_cache_ = nullptr;
        Node* cur = head_;
        while (cur != nullptr) {
            if (min_cache_ != nullptr) stats_.num_comparisons++;
            if (min_cache_ == nullptr || cur->key < min_cache_->key) {
                min_cache_ = cur;
            }
            cur = cur->sibling;
        }
    }

    void free_subtree(Node* node) {
        while (node != nullptr) {
            Node* next = node->sibling;
            if (node->child != nullptr) {
                free_subtree(node->child);
            }
            delete node;
            node = next;
        }
    }

    bool verify_binomial_tree(Node* node, int expected_degree, size_t& count,
                              std::string* err_msg) const {
        if (node->degree != expected_degree) {
            if (err_msg) *err_msg = "Node degree mismatch in B_k";
            return false;
        }
        count += 1;
        int child_deg = expected_degree - 1;
        Node* c = node->child;
        while (c != nullptr) {
            if (c->p != node) {
                if (err_msg) *err_msg = "Child parent pointer mismatch";
                return false;
            }
            if (c->key < node->key) {
                if (err_msg) *err_msg = "Min-heap-ordered property violated";
                return false;
            }
            if (child_deg < 0) {
                if (err_msg) *err_msg = "Too many children for degree";
                return false;
            }
            if (!verify_binomial_tree(c, child_deg, count, err_msg)) {
                return false;
            }
            child_deg--;
            c = c->sibling;
        }
        if (child_deg != -1) {
            if (err_msg) *err_msg = "Missing children in B_k";
            return false;
        }
        return true;
    }

    void export_node_json(Node* node, std::ostringstream& oss) const {
        oss << "{\"id\":" << node->value
            << ",\"key\":";
        if (std::isinf(node->key)) {
            oss << "\"inf\"";
        } else {
            oss << node->key;
        }
        oss << ",\"degree\":" << node->degree << ",\"children\":[";
        Node* c = node->child;
        bool first = true;
        while (c != nullptr) {
            if (!first) oss << ",";
            first = false;
            export_node_json(c, oss);
            c = c->sibling;
        }
        oss << "]}";
    }
};

}  // namespace drone_mst
