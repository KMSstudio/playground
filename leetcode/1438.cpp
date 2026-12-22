class Solution {
public:
    using Number = uint64_t;
    using Index = std::size_t;
    using Element = std::pair<Number, Index>

    class Compare{
        bool isMin;
        bool operator()(const Element& a, const Element& b) {
            if (a.first != b.first) { 
                return isMin
                        ? a.first < b.first
                        : a.first > b.first;
            }
            return a.second < b.second;
        }
    };

private:
    std::set<Element, Compare> minHeap({true});
    std::set<Element, Compaer> maxHeap({false});
    
public:
    int longestSubarray(vector<int>& nums, int limit) {
        minHeap.clear();
    }
};
