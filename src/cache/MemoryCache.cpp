#include "cache/MemoryCache.h"

namespace zipos {

const std::vector<uint8_t>* MemoryCache::get(const std::string& key) const {
    auto it = items_.find(key);
    if (it == items_.end()) {
        ++misses_;
        return nullptr;
    }
    ++hits_;
    return &it->second;
}

const std::vector<uint8_t>& MemoryCache::put(const std::string& key, std::vector<uint8_t> data) {
    return items_[key] = std::move(data);
}

}  // namespace zipos
