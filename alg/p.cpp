#include <algorithm>
#include <cstdint>
#include <deque>
#include <vector>

class FenwickTree {
    std::vector<std::int64_t> tree_;

public:
    explicit FenwickTree(int n) : tree_(n + 1, 0) {}

    void add(int i, int delta) {
        for (++i; i < static_cast<int>(tree_.size());
             i += i & -i) {
            tree_[i] += delta;
        }
    }

    // Sum of frequencies in [0, end)
    std::int64_t prefix(int end) const {
        std::int64_t result = 0;

        for (; end > 0; end -= end & -end) {
            result += tree_[end];
        }

        return result;
    }
};

std::int64_t countValidSubarrays(
    const std::vector<int>& nums,
    std::int64_t D,
    std::int64_t L,
    std::int64_t R
) {
    const int n = static_cast<int>(nums.size());

    // 1. Prefix sums
    std::vector<std::int64_t> P(n + 1, 0);

    for (int i = 0; i < n; ++i) {
        P[i + 1] = P[i] + nums[i];
    }

    // 2. Coordinate compression
    auto values = P;

    std::sort(values.begin(), values.end());
    values.erase(
        std::unique(values.begin(), values.end()),
        values.end()
    );

    auto rank = [&](std::int64_t value) {
        return static_cast<int>(
            std::lower_bound(
                values.begin(), values.end(), value
            ) - values.begin()
        );
    };

    FenwickTree bit(static_cast<int>(values.size()));

    std::deque<int> minQ, maxQ;
    std::int64_t result = 0;
    int l = 0;

    for (int r = 0; r < n; ++r) {
        // 3. Insert the new candidate prefix sum
        bit.add(rank(P[r]), 1);

        // Maintain increasing minimum deque
        while (!minQ.empty() &&
               nums[minQ.back()] >= nums[r]) {
            minQ.pop_back();
        }
        minQ.push_back(r);

        // Maintain decreasing maximum deque
        while (!maxQ.empty() &&
               nums[maxQ.back()] <= nums[r]) {
            maxQ.pop_back();
        }
        maxQ.push_back(r);

        // 4. Shrink the window until it becomes valid
        while (
            static_cast<std::int64_t>(nums[maxQ.front()])
                - nums[minQ.front()] > D
        ) {
            bit.add(rank(P[l]), -1);

            if (minQ.front() == l)
                minQ.pop_front();

            if (maxQ.front() == l)
                maxQ.pop_front();

            ++l;
        }

        // 5. Count prefix sums satisfying the sum constraint
        auto lo = std::lower_bound(
            values.begin(), values.end(), P[r + 1] - R
        );

        auto hi = std::upper_bound(
            values.begin(), values.end(), P[r + 1] - L
        );

        result +=
            bit.prefix(static_cast<int>(hi - values.begin()))
            - bit.prefix(static_cast<int>(lo - values.begin()));
    }

    return result;
}
