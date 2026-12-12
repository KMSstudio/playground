//VersionedStore.cpp

#include "VersionedStore.hpp"

void VersionedStore::set(const std::string& key, const std::string& value) {
    auto it = map_.find(key);
    if (it != map_.end()) {
        it->second.emplace_back(version_+1, value);
    } else {
        std::vector<Entry> history;
        history.emplace_back(version_+1, value);
        map_.emplace(key, std::move(history));
    }
    version_++;
}

bool VersionedStore::erase(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end()){ return false; }
    if (it->second.back().second == std::nullopt) { return false; }
    try { it->second.push_back(make_pair(version_+1, std::nullopt)); }
    catch (const std::exception& e) { return false; }
    version_++;
    return true;
}

std::optional<std::string> VersionedStore::get(const std::string& key) const {
    auto it = map_.find(key);
    if (it == map_.end()) { return std::nullopt; }
    if (it->second.empty()) { return std::nullopt; }
    return it->second.back().second;
}

std::optional<std::string> VersionedStore::getAt(const std::string& key, uint64_t version) const {
    if (version > version_) { throw std::out_of_range(""); }
    auto it = map_.find(key);
    if (it == map_.end()) { return std::nullopt; }
    if (it->second.empty()) { return std::nullopt; }
    const std::vector<Entry>& history = it->second;
    auto i = std::upper_bound(history.begin(), history.end(), version, [](uint64_t v, const Entry& b){ return v < b.first; });
    if (i == history.begin()) { return std::nullopt; }
    return (i - 1)->second;
}

uint64_t VersionedStore::currentVersion() const {
    return version_;
}
