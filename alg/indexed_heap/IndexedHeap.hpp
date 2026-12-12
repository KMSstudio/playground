
#ifndef INDEXED_HEAP_HPP
#define INDEXED_HEAP_HPP

#include <map>
#include <vector>
#include <functional>
#include <utility>
#include <stdexcept>
#include <cstddef>

template <typename Key, typename Value, typename Compare = std::less<Value>>
class IndexedHeap {
private:
    struct Entry {
        Value value;
        std::size_t index;
    };

    using Map = std::map<Key, Entry>;
    using Iterator = typename Map::iterator;

    Map map_;
    std::vector<Iterator> heap_;
    [[no_unique_address]] Compare comp_;

    void swap_nodes(std::size_t i, std::size_t j);

    void sift_up(std::size_t i);
    void sift_down(std::size_t i);
    void heapify();
    void repair(std::size_t i);

public:
    explicit IndexedHeap(Compare comp = Compare{});
    explicit IndexedHeap(std::map<Key, Value> data,
                         Compare comp = Compare{});

    IndexedHeap(const IndexedHeap&) = delete;
    IndexedHeap& operator=(const IndexedHeap&) = delete;

    IndexedHeap(IndexedHeap&&) = delete;
    IndexedHeap& operator=(IndexedHeap&&) = delete;

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] bool contains(const Key& key) const;

    [[nodiscard]] const Key& top_key() const;
    [[nodiscard]] const Value& top() const;
    [[nodiscard]] const Value& at(const Key& key) const;

    void push(const Key& key, const Value& value);
    void push(const Key& key, Value&& value);

    template <typename... Args>
    void emplace(const Key& key, Args&&... args);

    void update(const Key& key, const Value& value);
    void update(const Key& key, Value&& value);

    void erase(const Key& key);
    void pop();
    void clear() noexcept;
    void reserve(std::size_t capacity);
};

#include "IndexedHeap.cpp"

#endif
