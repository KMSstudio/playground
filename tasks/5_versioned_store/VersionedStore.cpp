// VersionedStore.cpp

#include "VersionedStore.hpp"

VersionedStore::VersionedStore(): version_(0) {}

void VersionedStore::set(
    const std::string& key,
    const std::string& value
) {
    const auto& it = map_.find(key);
    if (it != map_.end()) {
        History& history = it->second;
        history.emplace_hint(history.end(), version_+1, value);
    }
    else {
        History history;
        history.emplace(version_+1, value);
        map_.emplace(key, std::move(history));
    }
    version_++;
}

bool VersionedStore::erase(const std::string& key) {
    const auto& it = map_.find(key);
    if (it == map_.end()) { return false; }
    History& history = it->second;
    if (std::prev(history.end())->second == std::nullopt) { return false; }
    history.emplace_hint(history.end(), version_+1, std::nullopt);
    version_++;
    return true;
}

bool VersionedStore::applyBatch(const std::vector<Update>& updates) {
    std::map< std::string, History > newcommers;
    std::size_t tail = 0;
    if (updates.empty()) { return true; }
    try {
        for (const Update& update: updates) {
            const auto& it = map_.find(update.key);
            if (it != map_.end()) {
                History& history = it->second;
                const Element& back = *std::prev(history.end());
                if (back.first == version_+1) { throw std::invalid_argument("Duplicated key"); }
                if (update.value == std::nullopt && back.second == std::nullopt) { throw std::invalid_argument("Erase nonexist value"); }
                history.emplace_hint(history.end(), version_+1, update.value); tail++;
            } else {
                History history{};
                if (newcommers.find(update.key) != newcommers.end()) { throw std::invalid_argument("Duplicated key"); }
                if (update.value == std::nullopt) { throw std::invalid_argument("Erase nonexist value"); }
                history.emplace_hint(history.end(), version_+1, update.value); tail++;
                newcommers.emplace(update.key, history);
            }
        }
        map_.merge(newcommers);
    } catch (const std::exception& e) {
        for(std::size_t idx = 0; idx < tail; idx++) {
            const Update& update = updates[idx];
            const auto& it = map_.find(update.key);
            if (it == map_.end()) { continue; }
            History& history = it->second;
            history.erase(std::prev(history.end()));
        }
        if (const auto* rt_err = dynamic_cast<const std::invalid_argument*>(&e)) { return false; }
        else { throw; }
    }
    version_++;
    return true;
}

std::optional<std::string> VersionedStore::get(
    const std::string& key
) const {
    const auto& it = map_.find(key);
    if (it == map_.end()) { return std::nullopt; }
    return std::prev(it->second.end())->second;
}

std::optional<std::string> VersionedStore::getAt(
    const std::string& key,
    std::uint64_t version
) const {
    const auto& it = map_.find(key);
    if (version > version_) { throw std::out_of_range("Version out of range"); }
    if (it == map_.end()) { return std::nullopt; }
    const History& history = it->second;
    const auto& hit = history.upper_bound(version);
    if (hit == history.begin()) { return std::nullopt; }
    return std::prev(hit)->second;
}

std::uint64_t VersionedStore::currentVersion() const {
    return version_;
}
