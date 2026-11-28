#pragma once
// Decompressor: turns the compressed bytes of one file into plain bytes.
// M1 handles ZIP's "stored" and DEFLATE methods with zlib. Zstd frames come in M2.

#include <cstdint>
#include <vector>

#include "archive/ArchiveReader.h"

namespace zipos {

class Decompressor {
public:
    // Decompresses `compressed` according to `entry.method` and checks
    // the result against the entry's size and CRC-32. Throws on error.
    static std::vector<uint8_t> decompress(const Entry& entry,
                                           const std::vector<uint8_t>& compressed);
};

}  // namespace zipos
