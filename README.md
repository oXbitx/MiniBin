# MiniBin

MiniBin is a C11 command-line utility for offline inspection of binary files on Linux. It detects ELF and PE signatures and provides basic header inspection, hex viewing, printable ASCII string extraction, and Shannon entropy calculation.

## Build

```sh
make
```

## Usage

```sh
./minibin --help
./minibin --info /bin/ls
./minibin --hex /bin/ls
./minibin --strings /bin/ls
./minibin --entropy /bin/ls
./minibin --all /bin/ls
```

## Scope and limitations

- ELF32 and ELF64 little-endian identification/header display are supported.
- ELF64 program-header entries are displayed when the table bounds are plausible.
- PE DOS/PE signatures, COFF fields, and PE32/PE32+ optional-header magic are inspected.
- Hex, printable ASCII strings, and whole-file Shannon entropy are available.
- Big-endian ELF, full PE section/import/export parsing, ELF sections/symbols/relocations, cryptographic hashes, disassembly, JSON reports, and advanced security heuristics are not implemented in this initial build.
- The program never executes analyzed files.

Treat all input files as untrusted. This is an educational static-inspection tool, not a hardened forensic parser.
