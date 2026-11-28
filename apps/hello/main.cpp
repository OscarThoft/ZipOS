// The first ZipOS app. It lives inside hello.zip and is started with
//   ./zipos run hello.zip [args...]
#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char** argv) {
    std::printf("Hello from ZipOS!\n");
    for (int i = 1; i < argc; ++i) {
        std::printf("arg %d: %s\n", i, argv[i]);
    }
    // `hello exit 7` exits with code 7, so tests can check exit codes pass through.
    if (argc == 3 && std::strcmp(argv[1], "exit") == 0) {
        return std::atoi(argv[2]);
    }
    return 0;
}
