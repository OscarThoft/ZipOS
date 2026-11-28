cmake_minimum_required(VERSION 3.16)
project(ZipOS VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBZIP REQUIRED IMPORTED_TARGET libzip)
find_package(ZLIB REQUIRED)

# --- zipos: the launcher -------------------------------------------------
add_executable(zipos
  src/main.cpp
  src/archive/ArchiveReader.cpp
  src/compression/Decompressor.cpp
  src/execution/ProgramLoader.cpp
  src/cache/MemoryCache.cpp
)
target_include_directories(zipos PRIVATE src)
target_compile_options(zipos PRIVATE -Wall -Wextra)
target_link_libraries(zipos PRIVATE PkgConfig::LIBZIP ZLIB::ZLIB)

# --- hello: the test app that goes inside hello.zip ----------------------
# Built statically so it needs no shared libraries from disk (see M1 plan).
add_executable(hello apps/hello/main.cpp)
target_link_options(hello PRIVATE -static)

# --- hello.zip: packs the hello binary into a ZIP next to zipos ----------
find_program(ZIP_EXECUTABLE zip REQUIRED)
add_custom_command(
  OUTPUT ${CMAKE_BINARY_DIR}/hello.zip
  COMMAND ${CMAKE_COMMAND} -E rm -f ${CMAKE_BINARY_DIR}/hello.zip
  COMMAND ${ZIP_EXECUTABLE} -j -9 ${CMAKE_BINARY_DIR}/hello.zip $<TARGET_FILE:hello>
  DEPENDS hello
  COMMENT "Packing hello into hello.zip"
)
add_custom_target(hello_zip ALL DEPENDS ${CMAKE_BINARY_DIR}/hello.zip)

# --- tests: run with `ctest --test-dir build` ----------------------------
enable_testing()
add_test(NAME run_hello_zip
  COMMAND ${CMAKE_SOURCE_DIR}/tests/run_hello_zip.sh $<TARGET_FILE:zipos> ${CMAKE_BINARY_DIR}/hello.zip)
