// VersionedStore.hpp

#ifndef __VERSIONED_STORE_H__
#define __VERSIONED_STORE_H__

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class VersionedStore {
private:
    using Entry = std::pair<uint64_t, std::optional<std::string>>;

    std::unordered_map<std::string, std::vector<Entry>> map_;

    uint64_t version_;

public:
    void set(const std::string& key, const std::string& value);

    bool erase(const std::string& key);

    std::optional<std::string> get(const std::string& key) const;

    std::optional<std::string> getAt(
        const std::string& key,
        uint64_t version
    ) const;

    uint64_t currentVersion() const;
};

#endif
