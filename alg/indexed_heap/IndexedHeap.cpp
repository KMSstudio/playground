// IndexedHeap.cpp

#include "IndexedHeap.hpp"

template <typename Key, typename Value, typename Compare>
IndexedHeap<Key, Value, Compare>::IndexedHeap(Compare comp)
    : comp_(std::move(comp)) {}


template <typename Key, typename Value, typename Compare>
IndexedHeap<Key, Value, Compare>::IndexedHeap(std::map<Key, Value> data, Compare comp)
    : comp_(std::move(comp)) {
    heap_.reserve(data.size());
    for (auto& [key, value] : data) {
        auto it = map_.emplace_hint(map_.end(), key, Entry{std::move(value), heap_.size()});
        heap_.push_back(it);
    }
    heapify();
}

template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::swap_nodes(std::size_t i, std::size_t j) {
    std::swap(heap_[i], heap_[j]);
    heap_[i]->second.index = i;
    heap_[j]->second.index = j;
}

template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::sift_up(std::size_t i) {
    while (i > 0) {
        std::size_t p = (i-1) / 2;
        if (!comp_(heap_[p]->second.value, heap_[i]->second.value)) { break; }
        swap_nodes(p, i);
        i = p;
    }
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::sift_down(std::size_t i) {
    const std::size_t n = heap_.size();
    while (i < n/2) {
        std::size_t left = 2*i + 1;
        std::size_t right = 2*i + 2;
        std::size_t best = left;
        if (right < n && comp_(heap_[left]->second.value, heap_[right]->second.value)) { best = right; }
        if (!comp_(heap_[i]->second.value, heap_[best]->second.value)) { break; }
        swap_nodes(i, best);
        i = best;
    }
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::heapify() {
    for (std::size_t i = heap_.size() / 2; i > 0; --i)
        sift_down(i - 1);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::repair(std::size_t i) {
    sift_up(i);
    sift_down(i);
}


template <typename Key, typename Value, typename Compare>
bool IndexedHeap<Key, Value, Compare>::empty() const noexcept {
    return heap_.empty();
}


template <typename Key, typename Value, typename Compare>
std::size_t IndexedHeap<Key, Value, Compare>::size() const noexcept {
    return heap_.size();
}


template <typename Key, typename Value, typename Compare>
bool IndexedHeap<Key, Value, Compare>::contains(const Key& key) const {
    return map_.contains(key);
}


template <typename Key, typename Value, typename Compare>
const Key& IndexedHeap<Key, Value, Compare>::top_key() const {
    if (empty()) { throw std::out_of_range("IndexedHeap is empty"); }
    return heap_.front()->first;
}


template <typename Key, typename Value, typename Compare>
const Value& IndexedHeap<Key, Value, Compare>::top() const {
    if (empty()) { throw std::out_of_range("IndexedHeap is empty"); }
    return heap_.front()->second.value;
}


template <typename Key, typename Value, typename Compare>
const Value& IndexedHeap<Key, Value, Compare>::at(
    const Key& key) const {
    return map_.at(key).value;
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::push(const Key& key, const Value& value) {
    emplace(key, value);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::push(const Key& key, Value&& value) {
    emplace(key, std::move(value));
}


template <typename Key, typename Value, typename Compare>
template <typename... Args>
void IndexedHeap<Key, Value, Compare>::emplace(const Key& key, Args&&... args) {
    auto [it, inserted] = map_.try_emplace(
        key,
        Entry{
            Value(std::forward<Args>(args)...),
            heap_.size()
        }
    );

    if (!inserted) {
        throw std::invalid_argument("Key already exists");
    }

    try {
        heap_.push_back(it);
    } catch {
        map_.erase(it);
        throw;
    }

    sift_up(heap_.size() - 1);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::update(const Key& key, const Value& value) {
    auto& entry = map_.at(key);
    entry.value = value;
    repair(entry.index);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::update(const Key& key, Value&& value) {
    auto& entry = map_.at(key);
    entry.value = std::move(value);
    repair(entry.index);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::erase(const Key& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        throw std::out_of_range("Key does not exist");
    }
    std::size_t i = it->second.index;
    std::size_t last = heap_.size() - 1;

    if (i != last)
        swap_nodes(i, last);

    heap_.pop_back();
    map_.erase(it);

    if (i < heap_.size())
        repair(i);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::pop() {
    if (empty()) {
        throw std::out_of_range("IndexedHeap is empty");
    }
    auto it = heap_.front();
    if (heap_.size() > 1)
        swap_nodes(0, heap_.size() - 1);
    heap_.pop_back();
    map_.erase(it);
    if (!empty())
        sift_down(0);
}


template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::clear() noexcept {
    heap_.clear();
    map_.clear();
}

template <typename Key, typename Value, typename Compare>
void IndexedHeap<Key, Value, Compare>::reserve(std::size_t capacity) {
    heap_.reserve(capacity);
}
