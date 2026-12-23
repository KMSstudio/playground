#include <vector>
#include <cstddef>

template <typename T = long long>
class FenwickTree {
private:
    std::size_t n_;
    std::vector<T> tree_;

    static constexpr std::size_t lowbit(
        std::size_t i
    ) noexcept {
        return i & -i;
    }

public:
    explicit FenwickTree(std::size_t n)
        : n_(n), tree_(n + 1, T{}) {}

    explicit FenwickTree(const std::vector<T>& data)
        : n_(data.size()), tree_(n_ + 1, T{}) {

        for (std::size_t i = 1; i <= n_; ++i) {
            tree_[i] += data[i - 1];

            std::size_t parent = i + (i&-i);

            if (parent <= n_) {
                tree_[parent] += tree_[i];
            }
        }
    }

    void add(std::size_t i, const T& delta) {
        for (; i <= n_; i += i & -i) {
            tree_[i] += delta;
        }
    }

    T prefix_sum(std::size_t i) const {
        T result{};
        for(; i>0; i -= i & -i) {
            result += tree_[i];
        }
        return result;
    }

    T range_sum(std::size_t l, std::size_t r) const {
        return prefix_sum(r) - prefix_sum(l - 1);
    }

    T get(std::size_t i) const {
        return range_sum(i, i);
    }

    void set(std::size_t i, const T& value) {
        add(i, value - get(i));
    }

    std::size_t size() const noexcept {
        return n_;
    }
};
