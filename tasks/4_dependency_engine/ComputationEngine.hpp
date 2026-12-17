// ComputationEngine.hpp

#ifndef __COMPUTATION_ENGINE_HPP__
#define __COMPUTATION_ENGINE_HPP__

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <list>
#include <vector>

class ComputationEngine {
public:
    using CellId = std::size_t;
    using Value = std::int64_t;

    struct Term {
        CellId cell;
        Value coefficient;
    };

    explicit ComputationEngine(std::size_t n)
        : V(n), F(n), Ref(n), C(n),
          offsets(n), affected(n), Q(n) {}

    ComputationEngine(const ComputationEngine&) = delete;
    ComputationEngine& operator=(
        const ComputationEngine&) = delete;

    void set_constant(CellId id, Value value);

    bool set_formula(
        CellId id,
        Value offset,
        const std::vector<Term>& terms
    );

    Value get(CellId id) const noexcept {
        return V[id];
    }

private:
    using ReverseList = std::list<Term>;
    using IterRef = ReverseList::iterator;

    struct Dependency {
        CellId parent;
        IterRef itr;
    };

    using ForwardList = std::list<Dependency>;

    struct Change {
        Value diff = 0;
        std::size_t count = 0;
    };

    std::vector<Value> V;
    std::vector<ForwardList> F;
    std::vector<ReverseList> Ref;
    std::vector<Change> C;
    std::vector<Value> offsets;

    // Preallocated workspaces.
    std::vector<CellId> affected;
    std::vector<CellId> Q;

    std::size_t traverse(CellId id) noexcept;

    void traverse_clear(std::size_t k) noexcept;

    void propagate(CellId id) noexcept;
};

#endif
