// BinaryHeap.cpp

#include "BinaryHeap.hpp"

template <typename T, typename Compare>
BinaryHeap<T, Compare>::BinaryHeap(Compare comp)
    : comp_(std::move(comp)) {}

template <typename T, typename Compare>
BinaryHeap<T, Compare>::BinaryHeap(std::vector<T> data, Compare comp)
    : heap_(std::move(data)), comp_(std::move(comp)) {
    heapify();
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::sift_up(std::size_t i) {
    while (i > 0) {
        std::size_t p = (i-1) / 2;
        if (!comp(heap_[p], heap_[i])) { break; }
        std::swap(heap_[p], heap_[i]);
        i = p;
    }
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::sift_down(std::size_t i) {
    const std::size_t n = heap_.size();
    while (i < n/2) {
        std::size_t left = 2*i + 1;
        std::size_t right = 2*i + 2;
        std::size_t best = left;
        if (right < n && comp_(heap_[left], heap_[right])) { best = right; }
        if (!comp_(heap_[i], heap_[best])) { break; }
        swap(heap_[i], heap_[best]);
        i = best;
    }
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::heapify() {
    for (std::size_t i = heap_.size() / 2; i > 0; --i)
        sift_down(i - 1);
}

template <typename T, typename Compare>
bool BinaryHeap<T, Compare>::empty() const noexcept {
    return heap_.empty();
}

template <typename T, typename Compare>
std::size_t BinaryHeap<T, Compare>::size() const noexcept {
    return heap_.size();
}

template <typename T, typename Compare>
const T& BinaryHeap<T, Compare>::top() const {
    if (empty()) { throw std::out_of_range("BinaryHeap is empty"); }
    return heap_.front();
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::push(const T& value) {
    heap_.push_back(value);
    sift_up(heap_.size() - 1);
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::push(T&& value) {
    heap_.push_back(std::move(value));
    sift_up(heap_.size() - 1);
}

template <typename T, typename Compare>
template <typename... Args>
void BinaryHeap<T, Compare>::emplace(Args&&... args) {
    heap_.emplace_back(std::forward<Args>(args)...);
    sift_up(heap_.size() - 1);
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::pop() {
    if (empty())
        throw std::out_of_range("BinaryHeap is empty");
    if (heap_.size() > 1)
        std::swap(heap_.front(), heap_.back());
    heap_.pop_back();
    if (!empty())
        sift_down(0);
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::clear() noexcept {
    heap_.clear();
}

template <typename T, typename Compare>
void BinaryHeap<T, Compare>::reserve(std::size_t capacity) {
    heap_.reserve(capacity);
}
