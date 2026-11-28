#pragma once
// ProgramLoader: runs an executable straight from RAM.
// M1: copy the ELF into an anonymous memfd and fexecve() it. Nothing is
// written to disk. Works for static ELF binaries.

#include <cstdint>
#include <string>
#include <vector>

namespace zipos {

class ProgramLoader {
public:
    // Replaces the current process with the program. Only returns by
    // throwing, if something went wrong before the program started.
    [[noreturn]] static void exec(const std::string& name,
                                  const std::vector<uint8_t>& image,
                                  const std::vector<std::string>& args);
};

}  // namespace zipos
