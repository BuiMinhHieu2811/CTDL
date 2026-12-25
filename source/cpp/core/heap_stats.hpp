#pragma once

#include <cstdint>

namespace drone_mst {

struct HeapStats {
    uint64_t num_inserts = 0;
    uint64_t num_extract_mins = 0;
    uint64_t num_decrease_keys = 0;
    uint64_t num_deletes = 0;
    uint64_t num_unions = 0;
    uint64_t num_links = 0;
    uint64_t num_key_swaps = 0;
    uint64_t num_comparisons = 0;   // chi dem so sanh KHOA (khong tinh so sanh bac)
    uint64_t num_union_steps = 0;   // so vong lap while cua BINOMIAL-HEAP-UNION
    int max_root_list_len = 0;
    uint64_t peak_nodes = 0;

    void reset() {
        num_inserts = 0;
        num_extract_mins = 0;
        num_decrease_keys = 0;
        num_deletes = 0;
        num_unions = 0;
        num_links = 0;
        num_key_swaps = 0;
        num_comparisons = 0;
        num_union_steps = 0;
        max_root_list_len = 0;
        peak_nodes = 0;
    }

    void merge_from(const HeapStats& other) {
        num_inserts += other.num_inserts;
        num_extract_mins += other.num_extract_mins;
        num_decrease_keys += other.num_decrease_keys;
        num_deletes += other.num_deletes;
        num_unions += other.num_unions;
        num_links += other.num_links;
        num_key_swaps += other.num_key_swaps;
        num_comparisons += other.num_comparisons;
        num_union_steps += other.num_union_steps;
        if (other.max_root_list_len > max_root_list_len) {
            max_root_list_len = other.max_root_list_len;
        }
        if (other.peak_nodes > peak_nodes) {
            peak_nodes = other.peak_nodes;
        }
    }
};

}  // namespace drone_mst
