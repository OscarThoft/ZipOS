# ZipOS -- Projektbeskrivelse

## Idéen

ZipOS er et operativsystemkoncept, hvor programmer og systemkomponenter
distribueres som komprimerede arkiver i stedet for at blive installeret
som almindelige, permanent udpakkede mapper.

Eksempler på programmer: - Browser.zip - Games.zip - Editor.zip -
Settings.zip

Når brugeren starter et program, læser ZipOS arkivet, finder de
nødvendige filer og dekomprimerer relevante data til RAM. Programmet
skal kunne køre uden at blive pakket permanent ud på SSD'en.

CPU'en kan ikke eksekvere komprimerede ZIP-data direkte. Eksekverbar
kode skal være dekomprimeret og tilgængelig i hukommelsen, før CPU'en
kan køre den. Den langsigtede idé er at indlæse data efter behov og
cache ofte brugte blokke i RAM.

## Foreløbig teknisk retning

Anbefalet start: - C++ - VS Code på Windows - Ubuntu via WSL2 som
Linux-udviklingsmiljø - CMake til build-system - Git til
versionsstyring - Zstandard (Zstd) som mulig komprimeringsteknologi -
QEMU senere til test af et bootbart OS

Ubuntu/WSL2 er ikke en virtuel maskine, som man behøver at arbejde i med
et separat skrivebord. Det er et Linux-miljø, som kan bruges fra
Windows-terminalen og VS Code. En egentlig virtuel maskine som QEMU
bliver relevant senere, når ZipOS skal boote og testes isoleret.

## Valg af OS-arkitektur

Den anbefalede vej er at starte med en prototype og derefter bygge et
Linux-baseret OS: - Linux-kernen håndterer hardware, processer,
hukommelse og drivere. - ZipOS udvikler sin egen programmanager,
arkivformat/arkivlæser, programloader, cache og brugeroplevelse. - På
sigt kan ZipOS blive et bootbart system med egen desktop og
softwareinstallation.

Et helt selvstændigt OS med egen kernel, bootloader, drivers, memory
management og process management er muligt, men væsentligt større og bør
ikke være første skridt.

## Foreslået udviklingsplan

1.  Installér WSL2 og Ubuntu på Windows.
2.  Installér VS Code og WSL-extension.
3.  Installér værktøjer: `sudo apt update`
    `sudo apt install build-essential cmake git`
4.  Opret et C++-projekt med CMake.
5.  Lav en ArchiveReader, der kan åbne et arkiv og finde filer.
6.  Lav en Decompressor, der kan dekomprimere filer til RAM.
7.  Lav en første ProgramLoader, der kan starte et simpelt Linux
    ELF-program uden permanent udpakning.
8.  Lav en MemoryCache for at undgå gentagen dekomprimering.
9.  Undersøg et virtuelt filsystem med FUSE.
10. Integrér teknologien i et Linux-baseret ZipOS med egen
    programmanager og desktop.
11. Test en bootbar version i QEMU.

## Første proof of concept

Start med et lille C++-program, der skriver:

`Hello from ZipOS!`

Kompilér det som en Linux ELF executable, pak det i et arkiv, og lav
kommandoen:

`./zipos run hello.zip`

Målet for første prototype er at læse programmet fra arkivet,
dekomprimere executable-filen til RAM og starte det uden at skrive en
udpakket kopi permanent til disken.

I første omgang er det fint at dekomprimere hele executable-filen til
RAM. Senere kan projektet undersøge demand paging og indlæsning af
individuelle blokke.

På Linux kan `memfd_create()` undersøges som en mulig måde at oprette en
anonym fil i RAM til den første prototype. Det er en proof of concept,
ikke den endelige arkitektur.

## Vigtige tekniske emner

-   ELF: hvordan Linux-programmer er opbygget.
-   Zstandard og eventuelt Seekable Zstandard: komprimering med adgang
    til bestemte blokke.
-   `mmap`: virtuel hukommelse og memory mapping.
-   FUSE: virtuelle filsystemer i userspace.
-   `memfd_create()`: anonyme filer i RAM.
-   CMake: organisering og kompilering af C++-projektet.
-   QEMU: virtuel maskine til senere OS-test.

ZIP er et fint format til den første prototype. Til den endelige løsning
kan et blokbaseret format med indeks og uafhængigt komprimerede frames
være mere velegnet end almindelig ZIP/DEFLATE.

## Foreslået projektstruktur

``` text
ZipOS/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── archive/
│   │   ├── ArchiveReader.cpp
│   │   └── ArchiveReader.h
│   ├── compression/
│   │   ├── Decompressor.cpp
│   │   └── Decompressor.h
│   ├── execution/
│   │   ├── ProgramLoader.cpp
│   │   └── ProgramLoader.h
│   └── cache/
│       ├── MemoryCache.cpp
│       └── MemoryCache.h
├── apps/
│   └── hello/
│       └── main.cpp
└── archives/
    └── hello.zip
```

## Relevante eksisterende projekter og ressourcer

Disse er nævnt som inspiration og udgangspunkt for videre
undersøgelse: - ZipRunner: https://github.com/OjasTalgaonkar/ZipRunner -
zipmount: https://github.com/fdegros/zipmount - SquashFS tools:
https://github.com/plougher/squashfs-tools - Zstandard:
https://github.com/facebook/zstd - QEMU: https://www.qemu.org/ - Ubuntu:
https://ubuntu.com/ - VS Code: https://code.visualstudio.com/ - CMake:
https://cmake.org/

## Foreløbig beslutning

Start med en C++-prototype i Ubuntu via WSL2. Første milepæl er at kunne
køre et simpelt ELF-program fra et komprimeret arkiv uden permanent
udpakning. Vent med egen kernel, desktop og bootbar OS-version, indtil
denne grundlæggende mekanisme virker.

## Åbne beslutninger

-   Skal første arkivformat være ZIP, Zstandard eller et senere
    specialdesignet format?
-   Skal ZipOS på lang sigt være Linux-baseret eller have sin egen
    kernel?
-   Hvordan skal programafhængigheder, opdateringer, skriveadgang og
    sikkerhed håndteres?
