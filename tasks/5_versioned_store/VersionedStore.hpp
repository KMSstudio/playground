// VersionedStore.hpp

#ifndef __VERSIONED_STORE_HPP__
#define __VERSIONED_STORE_HPP__

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

class VersionedStore {
public:
    VersionedStore();

    void set(
        const std::string& key,
        const std::string& value
    );

    bool erase(const std::string& key);

    struct Update{
        std::string key;
        std::optional<std::string> value;
    };

    bool applyBatch(const std::vector<Update>& updates);

    std::optional<std::string> get(
        const std::string& key
    ) const;

    std::optional<std::string> getAt(
        const std::string& key,
        std::uint64_t version
    ) const;

    std::uint64_t currentVersion() const;

private:
    using History = std::map<std::uint64_t, std::optional<std::string>>;
    using Element = History::value_type;
    std::map<std::string, History> map_;

    std::uint64_t version_;
};

#endif
