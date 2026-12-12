#include <iostream>
#include "BinaryHeap.hpp"

int main() {
    // Max Heap
    BinaryHeap<int> max_heap;

    max_heap.push(10);
    max_heap.push(30);
    max_heap.push(20);

    while (!max_heap.empty()) {
        std::cout << max_heap.top() << ' ';
        max_heap.pop();
    }

    std::cout << '\n';

    // Min Heap (bottom-up heapify)
    BinaryHeap<int, std::greater<int>> min_heap(
        {5, 3, 8, 1, 4}
    );

    while (!min_heap.empty()) {
        std::cout << min_heap.top() << ' ';
        min_heap.pop();
    }
}
