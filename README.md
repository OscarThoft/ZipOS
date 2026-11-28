# ZipOS
Operative system using Zip for optimal storage

## Milestone 1: `./zipos run hello.zip`

`zipos` opens a ZIP archive, decompresses the program inside it into RAM
(an anonymous `memfd`) and starts it with `fexecve()`. No unpacked copy is
ever written to disk.

### 1. Install the tools (once, in Ubuntu / WSL2)

```sh
sudo apt update
sudo apt install build-essential cmake git pkg-config zip libzip-dev
```

### 2. Build

Run these from the top folder of the repository:

```sh
cmake -S . -B build
cmake --build build
```

This makes three things in the `build/` folder:

- `zipos`, the launcher
- `hello`, a small test program (built statically)
- `hello.zip`, an archive that contains `hello`

### 3. Run

```sh
cd build
./zipos run hello.zip
```

You should see `Hello from ZipOS!`. Anything after the archive name is
passed to the program, and its exit code is passed back:

```sh
./zipos run hello.zip one two     # prints the arguments too
./zipos run hello.zip exit 7; echo $?   # prints 7
./zipos list hello.zip            # shows the files in the archive
```

To run the automatic test: `ctest --test-dir build` (from the top folder).

### How it works

| Part | File | Job |
| --- | --- | --- |
| ArchiveReader | `src/archive/` | Opens the ZIP with libzip and reads the still-compressed bytes of one file |
| Decompressor | `src/compression/` | Inflates DEFLATE data with zlib and checks the CRC-32 |
| ProgramLoader | `src/execution/` | Writes the ELF into a `memfd`, seals it read-only and calls `fexecve()` |
| MemoryCache | `src/cache/` | Placeholder for the RAM cache that arrives in milestone M3 |

`zipos run` picks the only file in the archive, or the file named like the
archive (`hello.zip` runs `hello`). For now the program must be a static
ELF binary, because shared libraries would still be loaded from disk.

To check that nothing is written to disk, run it under `strace`
(`sudo apt install strace`) and look for `memfd_create` and `execveat`:

```sh
strace -f -e trace=openat,memfd_create,execveat ./zipos run hello.zip
```
