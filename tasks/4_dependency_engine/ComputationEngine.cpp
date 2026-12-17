// ComputationEngine.cpp

#include "ComputationEngine.hpp"

void ComputationEngine::set_constant(
    CellId id, Value value
) {
    set_formula(id, value, {});
}

bool ComputationEngine::set_formula(
    CellId id,
    Value offset,
    const std::vector<Term>& terms
) {
    const std::size_t k = traverse(id);
    for (const auto& [t, coeff] : terms) {
        if (t == id || C[t].count != 0) {
            traverse_clear(k);
            return false;
        }
    }

    try {
        // Phase 2: Prepare.
        ReverseList staged;
        ForwardList next;

        Value nv = offset;

        for (const auto& [t, coeff] : terms) {
            nv += coeff * V[t];

            staged.push_back({id, coeff});

            next.push_back({
                t,
                std::prev(staged.end())
            });
        }

        // All potentially throwing allocations
        // have completed.

        // Phase 3: Commit.
        for (const auto& [p, itr] : F[id]) {
            Ref[p].erase(itr);
        }

        for (const auto& [p, itr] : next) {
            Ref[p].splice(
                Ref[p].end(),
                staged,
                itr
            );
        }

        F[id].swap(next);
        offsets[id] = offset;

        C[id].diff = nv - V[id];
        V[id] = nv;

        // Phase 4: Propagate.
        propagate(id);

    } catch (...) {
        // Only preparation may throw.
        traverse_clear(k);
        throw;
    }

    traverse_clear(k);
    return true;
}

std::size_t ComputationEngine::traverse(CellId id) noexcept {
    std::size_t head = 0;
    std::size_t tail = 0;
    affected[tail++] = id;
    while (head < tail) {
        CellId t = affected[head++];
        for (const auto& [child, coeff] : Ref[t]) {
            if (C[child].count == 0) { affected[tail++] = child; }
            ++C[child].count;
        }
    }
    return tail;
}

void ComputationEngine::traverse_clear(
    std::size_t k
) noexcept {
    for (std::size_t i = 0; i < k; ++i) {
        C[affected[i]] = {};
    }
}

void ComputationEngine::propagate(
    CellId id
) noexcept {
    std::size_t head = 0;
    std::size_t tail = 0;

    Q[tail++] = id;

    while (head < tail) {
        CellId t = Q[head++];

        for (const auto& [child, coeff] : Ref[t]) {
            C[child].diff += coeff * C[t].diff;

            if (--C[child].count == 0) {
                V[child] += C[child].diff;
                Q[tail++] = child;
            }
        }
    }
}
