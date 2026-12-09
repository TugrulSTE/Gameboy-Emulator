# DMG-01 Game Boy Emulator (Modern C++20)

![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-yellow)
![Standard](https://img.shields.io/badge/C%2B%2B-C%2B%2B20-blue)
![Build](https://img.shields.io/badge/Build-CMake-green)

A systems programming project simulating the Nintendo Game Boy (DMG-01 / Sharp SM83 SoC) hardware architecture on a T-cycle basis, built with a zero-dependency core design.

> **Development Status (WIP):** The core memory bus (`Bus`), cartridge header validation, CPU register/flag management, and foundational ALU arithmetic unit are complete. Opcode set expansion, *Blargg* CPU validation tests, and PPU/SDL2 integration are currently in progress.

---

## Architecture & Operating Principle

To avoid nondeterministic scheduling jitter from OS thread schedulers and preserve the deterministic timing of the physical hardware oscillator (`4.194304 MHz`), the emulator is designed around a **single-threaded synchronous execution loop**.

```text
+-------------------------------------------------------------------+
|                        System Orchestrator                        |
|  +-------------+      16-bit Addr / 8-bit Data      +----------+  |
|  |  Sharp SM83 | <--------------------------------> |   Bus    |  |
|  |     CPU     |                                    |  (MMU)   |  |
|  +-------------+                                    +----+-----+  |
|                                                          |        |
|                   +------------------+-------------------+        |
|                   v                  v                   v        |
|             +-----------+      +-----------+       +-----------+  |
|             | Cartridge |      | WRAM/HRAM |       | PPU & I/O |  |
|             |   (ROM)   |      |  Memory   |       | (Planned) |  |
|             +-----------+      +-----------+       +-----------+  |
+-------------------------------------------------------------------+
```

### Core Components
* **Cartridge & ROM Loader:** Loads binary (`.gb`) cartridge dumps into a read-only memory region and verifies entry vector (`0x0100`) and cartridge header (`0x0134 - 0x0143`) integrity.
* **Memory Bus (`Bus`):** Handles address decoding and MMIO (Memory-Mapped I/O) routing between the processor and peripherals. The CPU has no direct visibility into memory arrays; all accesses flow strictly through the `Bus::read` and `Bus::write` interface.
* **Sharp SM83 CPU:** Executes the `Fetch-Decode-Execute` cycle, updating 8-bit general-purpose registers (`A, F, B, C, D, E, H, L`), 16-bit pointers (`SP, PC`), and ALU status flags (`Z, N, H, C`) in compliance with hardware specifications (Pan Docs).

---

## Modern C++20 Techniques Applied

Instead of C-style macros, raw pointers, and unsafe memory layouts, this codebase leverages Modern C++ features that enforce type safety with zero runtime overhead:

* **Zero-Copy Memory Views (`std::span` & `std::string_view`):** Provides bounds-safe slicing over cartridge headers and memory regions without heap allocations or data copying.
* **Undefined-Behavior-Free Register Management:** Avoids C-style bit-field `union` constructs (and their associated endianness/type-punning risks) by managing register pairs and status flags via explicit bitwise shifts and masks inside `inline` helper methods.
* **Type-Safe Constants (`enum class`):** ALU status flags (`Z, N, H, C`) are defined as scoped enumerations to prevent accidental implicit integer conversions.
* **Compile-Time & Static Storage (`constexpr` & `std::array`):** Fixed-size memory regions (WRAM, HRAM) and instruction metadata tables are structured statically without dynamic memory allocation.
* **Strict Type & Contract Enforcement (`explicit`, `const`, `[[nodiscard]]`, `noexcept`):** Prevents implicit constructor conversions, enforces immutability on read paths via `const`, and catches ignored critical return values at compile time.

---

## Roadmap

- [x] CMake C++20 build infrastructure and project skeleton
- [x] Binary `.gb` ROM loading and cartridge header validation (`sanity_check`)
- [x] Memory bus (`Bus`) address map routing (ROM, WRAM, HRAM)
- [x] CPU register file, `inline` flag helpers, and core ALU operations (`ADD`, `SUB`, `AND`, `OR`, `XOR`, `CP`, `INC`, `DEC`)
- [ ] Serial port (`0xFF01`/`0xFF02`) hook to pass *Blargg's* `01-special.gb` CPU test
- [ ] `0xCB`-prefixed bit manipulation instruction set and full *Blargg* `cpu_instrs` suite
- [ ] Timer (`DIV`, `TIMA`, `TMA`, `TAC`) and Interrupt Controller (`IE`, `IF`, `IME`) integration
- [ ] Scanline-based PPU (Tile Data, Tile Map, OAM Sprites) and SDL2 window/input layer

---

## Build & Run

### Prerequisites
* A C++20 compliant compiler (MSVC 19.29+, GCC 11+ or Clang 14+)
* CMake 3.20 or higher

### Build Instructions
```bash
# Configure build files
cmake -B build

# Compile the project
cmake --build build

# Run (Windows)
.\build\Debug\emulator.exe
```