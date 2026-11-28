// zipos: runs programs straight out of compressed archives.
//
//   zipos run  <archive.zip> [args...]   start the program inside the archive
//   zipos list <archive.zip>             show the files inside the archive

#include <cstdio>
#include <exception>
#include <stdexcept>
#include <string>
#include <vector>

#include "archive/ArchiveReader.h"
#include "cache/MemoryCache.h"
#include "compression/Decompressor.h"
#include "execution/ProgramLoader.h"

using namespace zipos;

static int usage() {
    std::fprintf(stderr,
                 "usage:\n"
                 "  zipos run  <archive.zip> [args...]\n"
                 "  zipos list <archive.zip>\n");
    return 2;
}

// "path/to/hello.zip" -> "hello"
static std::string stem(const std::string& path) {
    size_t slash = path.find_last_of('/');
    std::string base = slash == std::string::npos ? path : path.substr(slash + 1);
    size_t dot = base.find_last_of('.');
    return dot == std::string::npos ? base : base.substr(0, dot);
}

// Picks the program to run: the only file in the archive, or else the file
// named like the archive itself (hello.zip -> hello).
static const Entry& findProgram(const ArchiveReader& archive, const std::string& path) {
    const auto& entries = archive.entries();
    if (entries.size() == 1) return entries.front();
    const std::string want = stem(path);
    for (const auto& e : entries) {
        if (e.name == want) return e;
    }
    throw std::runtime_error(entries.empty()
                                 ? path + " contains no files"
                                 : "cannot tell which file to run in " + path +
                                       "; name it '" + want + "' or use an archive with one file");
}

static int cmdList(const std::string& path) {
    ArchiveReader archive(path);
    std::printf("%12s %12s  %-7s %s\n", "size", "compressed", "method", "name");
    for (const auto& e : archive.entries()) {
        std::printf("%12llu %12llu  %-7s %s\n", static_cast<unsigned long long>(e.size),
                    static_cast<unsigned long long>(e.compressedSize),
                    e.method == Method::Deflate ? "deflate" : "stored", e.name.c_str());
    }
    return 0;
}

static int cmdRun(const std::string& path, const std::vector<std::string>& args) {
    MemoryCache cache;
    ArchiveReader archive(path);
    const Entry& entry = findProgram(archive, path);

    const std::vector<uint8_t>* image = cache.get(entry.name);
    if (!image) {
        auto compressed = archive.readCompressed(entry);
        image = &cache.put(entry.name, Decompressor::decompress(entry, compressed));
    }
    ProgramLoader::exec(entry.name, *image, args);  // does not return
}

int main(int argc, char** argv) {
    if (argc < 3) return usage();
    const std::string cmd = argv[1];
    const std::string path = argv[2];
    try {
        if (cmd == "run") return cmdRun(path, std::vector<std::string>(argv + 3, argv + argc));
        if (cmd == "list" && argc == 3) return cmdList(path);
    } catch (const std::exception& e) {
        std::fprintf(stderr, "zipos: %s\n", e.what());
        return 1;
    }
    return usage();
}
