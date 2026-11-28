#pragma once
// ArchiveReader: opens an archive, lists its files and hands out the raw
// (still compressed) bytes of one file. M1 supports ZIP through libzip.

#include <cstdint>
#include <string>
#include <vector>

struct zip;

namespace zipos {

enum class Method { Stored, Deflate };

struct Entry {
    std::string name;
    uint64_t size = 0;             // size after decompression
    uint64_t compressedSize = 0;   // size inside the archive
    Method method = Method::Stored;
    uint32_t crc32 = 0;
};

class ArchiveReader {
public:
    explicit ArchiveReader(const std::string& path);  // throws on error
    ~ArchiveReader();
    ArchiveReader(const ArchiveReader&) = delete;
    ArchiveReader& operator=(const ArchiveReader&) = delete;

    // All regular files in the archive (directories are skipped).
    const std::vector<Entry>& entries() const { return entries_; }

    // Reads the bytes of one file exactly as stored in the archive,
    // without decompressing them. The Decompressor does that part.
    std::vector<uint8_t> readCompressed(const Entry& entry) const;

private:
    zip* zip_ = nullptr;
    std::vector<Entry> entries_;
};

}  // namespace zipos
