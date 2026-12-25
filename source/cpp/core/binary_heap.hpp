#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "heap_stats.hpp"

namespace drone_mst {

// Binary Min-Heap co chi muc (Indexed Binary Heap)
// Ho tro DECREASE-KEY trong O(lg n) de so sanh cong bang voi Binomial Heap trong Prim,
// va ho tro UNION trong Theta(n) (xay lai dong) de doi chung Slide 2 & Slide 38.
template <typename T, bool IndexedInt = false>
class BinaryHeap {
public:
    struct Entry {
        double key;
        T value;
    };

    BinaryHeap() = default;

    explicit BinaryHeap(size_t max_id) {
        if (IndexedInt) {
            pos_.assign(max_id, -1);
        }
    }

    bool empty() const { return data_.empty(); }
    size_t size() const { return data_.size(); }
    const HeapStats& stats() const { return stats_; }
    HeapStats& mutable_stats() { return stats_; }

    void reserve(size_t n) { data_.reserve(n); }

    void insert(double key, const T& value) {
        stats_.num_inserts++;
        data_.push_back({key, value});
        size_t idx = data_.size() - 1;
        set_pos(value, static_cast<int>(idx));
        sift_up(idx);
        if (data_.size() > stats_.peak_nodes) {
            stats_.peak_nodes = data_.size();
        }
    }

    const Entry& minimum() const {
        if (data_.empty()) {
            throw std::runtime_error("BinaryHeap::minimum called on empty heap");
        }
        return data_[0];
    }

    std::pair<double, T> extract_min() {
        if (data_.empty()) {
            throw std::runtime_error("BinaryHeap::extract_min called on empty heap");
        }
        stats_.num_extract_mins++;
        Entry root = data_[0];
        clear_pos(root.value);

        if (data_.size() == 1) {
            data_.pop_back();
            return {root.key, root.value};
        }

        data_[0] = data_.back();
        data_.pop_back();
        set_pos(data_[0].value, 0);
        sift_down(0);
        return {root.key, root.value};
    }

    // Chi dung khi IndexedInt = true (T = int)
    void decrease_key_by_id(int id, double new_key) {
        if (!IndexedInt) {
            throw std::logic_error("decrease_key_by_id requires IndexedInt=true");
        }
        int idx = pos_[static_cast<size_t>(id)];
        if (idx < 0) {
            throw std::invalid_argument("Element not in BinaryHeap");
        }
        if (new_key > data_[static_cast<size_t>(idx)].key) {
            throw std::invalid_argument("New key is greater than current key");
        }
        stats_.num_decrease_keys++;
        data_[static_cast<size_t>(idx)].key = new_key;
        sift_up(static_cast<size_t>(idx));
    }

    // UNION(H1, H2) cho Binary Heap: ghep mang + BUILD-MIN-HEAP -> Theta(n1 + n2) (Slide 2)
    void union_with(BinaryHeap& other) {
        stats_.num_unions++;
        if (other.data_.empty()) return;
        data_.insert(data_.end(), other.data_.begin(), other.data_.end());
        other.data_.clear();

        if (data_.size() > stats_.peak_nodes) {
            stats_.peak_nodes = data_.size();
        }
        // Floyd's Build-Heap O(n)
        for (size_t i = data_.size() / 2; i-- > 0;) {
            sift_down(i);
        }
        if (IndexedInt) {
            for (size_t i = 0; i < data_.size(); ++i) {
                set_pos(data_[i].value, static_cast<int>(i));
            }
        }
    }

private:
    std::vector<Entry> data_;
    std::vector<int> pos_;
    HeapStats stats_;

    void set_pos(const T& val, int idx) {
        set_pos_impl(val, idx, std::integral_constant<bool, IndexedInt>());
    }
    void set_pos_impl(int val, int idx, std::true_type) {
        if (val >= 0 && static_cast<size_t>(val) < pos_.size()) {
            pos_[static_cast<size_t>(val)] = idx;
        }
    }
    void set_pos_impl(const T&, int, std::false_type) {}

    void clear_pos(const T& val) {
        set_pos(val, -1);
    }

    void swap_nodes(size_t i, size_t j) {
        std::swap(data_[i], data_[j]);
        set_pos(data_[i].value, static_cast<int>(i));
        set_pos(data_[j].value, static_cast<int>(j));
        stats_.num_key_swaps++;
    }

    void sift_up(size_t idx) {
        while (idx > 0) {
            size_t parent = (idx - 1) / 2;
            stats_.num_comparisons++;
            if (data_[idx].key < data_[parent].key) {
                swap_nodes(idx, parent);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void sift_down(size_t idx) {
        size_t n = data_.size();
        while (true) {
            size_t left = 2 * idx + 1;
            size_t right = 2 * idx + 2;
            size_t smallest = idx;

            if (left < n) {
                stats_.num_comparisons++;
                if (data_[left].key < data_[smallest].key) {
                    smallest = left;
                }
            }
            if (right < n) {
                stats_.num_comparisons++;
                if (data_[right].key < data_[smallest].key) {
                    smallest = right;
                }
            }
            if (smallest != idx) {
                swap_nodes(idx, smallest);
                idx = smallest;
            } else {
                break;
            }
        }
    }
};

}  // namespace drone_mst
