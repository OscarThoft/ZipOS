#pragma once
// MemoryCache: keeps decompressed data in RAM so it does not have to be
// decompressed again. M1 only caches within one zipos process; the real
// cross-launch LRU cache of Zstd frames is milestone M3.

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace zipos {

class MemoryCache {
public:
    // Returns the cached bytes, or nullptr if `key` is not cached.
    const std::vector<uint8_t>* get(const std::string& key) const;
    const std::vector<uint8_t>& put(const std::string& key, std::vector<uint8_t> data);

    uint64_t hits() const { return hits_; }
    uint64_t misses() const { return misses_; }

private:
    std::map<std::string, std::vector<uint8_t>> items_;
    mutable uint64_t hits_ = 0;
    mutable uint64_t misses_ = 0;
};

}  // namespace zipos
