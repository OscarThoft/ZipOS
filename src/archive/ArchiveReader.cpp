#include "archive/ArchiveReader.h"

#include <zip.h>

#include <stdexcept>

namespace zipos {

ArchiveReader::ArchiveReader(const std::string& path) {
    int err = 0;
    zip_ = zip_open(path.c_str(), ZIP_RDONLY, &err);
    if (!zip_) {
        zip_error_t ze;
        zip_error_init_with_code(&ze, err);
        std::string msg = "cannot open " + path + ": " + zip_error_strerror(&ze);
        zip_error_fini(&ze);
        throw std::runtime_error(msg);
    }

    zip_int64_t count = zip_get_num_entries(zip_, 0);
    for (zip_int64_t i = 0; i < count; ++i) {
        zip_stat_t st;
        if (zip_stat_index(zip_, i, 0, &st) != 0) continue;
        std::string name = st.name ? st.name : "";
        if (name.empty() || name.back() == '/') continue;  // directory

        Entry e;
        e.name = name;
        e.size = st.size;
        e.compressedSize = st.comp_size;
        e.crc32 = st.crc;
        if (st.comp_method == ZIP_CM_STORE) {
            e.method = Method::Stored;
        } else if (st.comp_method == ZIP_CM_DEFLATE) {
            e.method = Method::Deflate;
        } else {
            continue;  // other methods are not supported yet
        }
        entries_.push_back(e);
    }
}

ArchiveReader::~ArchiveReader() {
    if (zip_) zip_discard(zip_);  // read-only, so discard instead of close
}

std::vector<uint8_t> ArchiveReader::readCompressed(const Entry& entry) const {
    // ZIP_FL_COMPRESSED gives us the raw stored bytes, skipping libzip's
    // own decompression.
    zip_file_t* f = zip_fopen(zip_, entry.name.c_str(), ZIP_FL_COMPRESSED);
    if (!f) {
        throw std::runtime_error("cannot read " + entry.name + ": " + zip_strerror(zip_));
    }
    std::vector<uint8_t> data(entry.compressedSize);
    zip_int64_t got = zip_fread(f, data.data(), data.size());
    zip_fclose(f);
    if (got < 0 || static_cast<uint64_t>(got) != entry.compressedSize) {
        throw std::runtime_error("short read of " + entry.name);
    }
    return data;
}

}  // namespace zipos
