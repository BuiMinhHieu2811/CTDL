#include "heap_common.h"

void OpCount::add(const OpCount& other) {
    inserts += other.inserts;
    extract_mins += other.extract_mins;
    decrease_keys += other.decrease_keys;
    unions += other.unions;
    links += other.links;
    key_swaps += other.key_swaps;
    comparisons += other.comparisons;
    union_steps += other.union_steps;
    if (other.max_roots > max_roots) max_roots = other.max_roots;
}
