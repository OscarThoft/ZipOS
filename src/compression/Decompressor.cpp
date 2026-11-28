#include "compression/Decompressor.h"

#include <zlib.h>

#include <stdexcept>

namespace zipos {

static std::vector<uint8_t> inflateRaw(const std::vector<uint8_t>& in, uint64_t outSize) {
    std::vector<uint8_t> out(outSize);
    z_stream zs{};
    // Negative window bits = raw DEFLATE, which is what ZIP stores (no zlib header).
    if (inflateInit2(&zs, -MAX_WBITS) != Z_OK) {
        throw std::runtime_error("zlib init failed");
    }
    zs.next_in = const_cast<Bytef*>(in.data());
    zs.avail_in = static_cast<uInt>(in.size());
    zs.next_out = out.data();
    zs.avail_out = static_cast<uInt>(out.size());
    int rc = inflate(&zs, Z_FINISH);
    uint64_t produced = zs.total_out;
    inflateEnd(&zs);
    if (rc != Z_STREAM_END || produced != outSize) {
        throw std::runtime_error("DEFLATE data is corrupt");
    }
    return out;
}

std::vector<uint8_t> Decompressor::decompress(const Entry& entry,
                                              const std::vector<uint8_t>& compressed) {
    std::vector<uint8_t> out;
    switch (entry.method) {
        case Method::Stored:
            out = compressed;
            break;
        case Method::Deflate:
            out = inflateRaw(compressed, entry.size);
            break;
    }
    if (out.size() != entry.size) {
        throw std::runtime_error("size mismatch for " + entry.name);
    }
    uLong crc = crc32(0L, Z_NULL, 0);
    crc = crc32(crc, out.data(), static_cast<uInt>(out.size()));
    if (crc != entry.crc32) {
        throw std::runtime_error("CRC-32 mismatch for " + entry.name);
    }
    return out;
}

}  // namespace zipos
