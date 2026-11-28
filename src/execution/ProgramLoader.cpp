#include "execution/ProgramLoader.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

extern char** environ;

namespace zipos {

static std::runtime_error sysError(const std::string& what) {
    return std::runtime_error(what + ": " + std::strerror(errno));
}

void ProgramLoader::exec(const std::string& name,
                         const std::vector<uint8_t>& image,
                         const std::vector<std::string>& args) {
    if (image.size() < 4 || std::memcmp(image.data(), "\x7f" "ELF", 4) != 0) {
        throw std::runtime_error(name + " is not an ELF executable");
    }

    // An anonymous file that lives only in RAM. MFD_CLOEXEC is fine for ELF:
    // the kernel has already opened the file when it closes the fd.
    int fd = memfd_create(name.c_str(), MFD_CLOEXEC | MFD_ALLOW_SEALING);
    if (fd < 0) throw sysError("memfd_create");

    size_t done = 0;
    while (done < image.size()) {
        ssize_t n = write(fd, image.data() + done, image.size() - done);
        if (n < 0) {
            if (errno == EINTR) continue;
            int saved = errno;
            close(fd);
            errno = saved;
            throw sysError("write to memfd");
        }
        done += static_cast<size_t>(n);
    }

    // Make the in-memory image read-only, like a file inside a mounted archive.
    fcntl(fd, F_ADD_SEALS, F_SEAL_SHRINK | F_SEAL_GROW | F_SEAL_WRITE | F_SEAL_SEAL);

    std::vector<char*> argv;
    argv.push_back(const_cast<char*>(name.c_str()));
    for (const auto& a : args) argv.push_back(const_cast<char*>(a.c_str()));
    argv.push_back(nullptr);

    fexecve(fd, argv.data(), environ);

    int saved = errno;  // only reached if fexecve failed
    close(fd);
    errno = saved;
    throw sysError("fexecve " + name);
}

}  // namespace zipos
