// BinaryHeap.hpp

#ifndef BINARY_HEAP_HPP
#define BINARY_HEAP_HPP

#include <vector>
#include <functional>
#include <utility>
#include <stdexcept>
#include <cstddef>

template <typename T, typename Compare = std::less<T>>
class BinaryHeap {
private:
    std::vector<T> heap_;
    [[no_unique_address]] Compare comp_;

    void sift_up(std::size_t i);
    void sift_down(std::size_t i);
    void heapify();

public:
    explicit BinaryHeap(Compare comp = Compare{});
    explicit BinaryHeap(std::vector<T> data,
                        Compare comp = Compare{});

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] const T& top() const;

    void push(const T& value);
    void push(T&& value);

    template <typename... Args>
    void emplace(Args&&... args);

    void pop();
    void clear() noexcept;
    void reserve(std::size_t capacity);
};

#endif
