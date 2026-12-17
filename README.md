# CHIP-8 Studio

A CHIP-8 emulator with a built-in debugger view, written as a portable **C** core and a **Qt 6** desktop frontend.

![Qt 6](https://img.shields.io/badge/Qt-6-41cd52?logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-%E2%89%A5%203.16-064f8c?logo=cmake&logoColor=white)
![Tested on](https://img.shields.io/badge/tested%20on-Linux%20%2F%20GCC-informational)

CHIP-8 is a tiny virtual machine from the 1970s, originally designed to make games easy to write for hobbyist computers. CHIP-8 Studio runs those programs and lets you watch the machine work while they do: registers, the full 4 KB of memory, single-stepping and adjustable clock speed.

![CHIP-8 Studio running Pong](docs/screenshot.png)

## Features

- **Complete classic CHIP-8 instruction set**: all 34 opcodes (the legacy `0NNN` machine-code call is intentionally ignored)
- **Run / Pause / Step / Reset** controls, with keyboard shortcuts
- **Live register view**: `V0`–`VF`, `PC`, `I`, `SP`, delay timer and sound timer
- **Live memory view**: all 4096 bytes in hex, 16 bytes per row
- **Adjustable CPU speed**: 100–1500 Hz (default 600 Hz); timers always run at a fixed 60 Hz
- **Sound**: looping buzzer while the sound timer is active, with a volume slider
- **Four display themes**: Midnight, Matrix, Amber and Ocean
- **Clean separation**: the emulator core is a plain C static library with no Qt dependency, so you can reuse it in other projects
- Clear error reporting when a ROM crashes (invalid opcode, stack overflow, etc.) instead of silently hanging

## Getting started

### Requirements

- A C and a C++ compiler (developed with GCC)
- [CMake](https://cmake.org/) 3.16 or newer
- Qt 6 with the **Widgets** and **Multimedia** modules

CHIP-8 Studio was developed and tested on Linux with GCC and Qt 6.12. It doesn't use any platform-specific code, but other platforms and Qt versions haven't been tried.

On Debian/Ubuntu you can install the dependencies from the package manager:

```bash
sudo apt install build-essential cmake qt6-base-dev qt6-multimedia-dev
```

Alternatively, use the Qt installer from [qt.io](https://www.qt.io/download-qt-installer-oss) and point CMake at it (see below).

### Build

```bash
git clone https://github.com/<your-username>/chip8-studio.git
cd chip8-studio

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

If you installed Qt with the official installer, tell CMake where to find it:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64
```

You can also open the top-level `CMakeLists.txt` directly in **Qt Creator** and build from there.

### Run

```bash
./build/chip8-qt/chip8-qt
```

Then:

1. **File → Open ROM…** (`Ctrl+O`) and pick a `.ch8` file, for example `roms/Pong.ch8`
2. Press **Run** (`F5`)
3. Play with the keyboard (see [Controls](#controls))

> The display needs keyboard focus to receive key presses. It gets focus automatically when a ROM loads; if you click elsewhere in the window, click the display again.

## Controls

### Keyboard

The original CHIP-8 has a 16-key hex keypad. It is mapped onto the left side of a QWERTY keyboard in the same physical layout:

```
CHIP-8 keypad        Your keyboard
┌───┬───┬───┬───┐    ┌───┬───┬───┬───┐
│ 1 │ 2 │ 3 │ C │    │ 1 │ 2 │ 3 │ 4 │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ 4 │ 5 │ 6 │ D │    │ Q │ W │ E │ R │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ 7 │ 8 │ 9 │ E │    │ A │ S │ D │ F │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ A │ 0 │ B │ F │    │ Z │ X │ C │ V │
└───┴───┴───┴───┘    └───┴───┴───┴───┘
```

Held keys are released automatically when the display loses focus, so you never get a "stuck" key.

### Emulation shortcuts

| Action        | Shortcut                | Notes                                       |
| ------------- | ----------------------- | ------------------------------------------- |
| Open ROM…     | `Ctrl+O` (`Cmd+O` on macOS) | Accepts `.ch8` / `.sc8`, or any file    |
| Run           | `F5`                    | Starts or resumes execution                 |
| Pause         | `F6`                    |                                             |
| Step          | `F10`                   | Executes one instruction; only while paused |
| Reset         | Emulation menu / toolbar | Reloads the current ROM from disk          |

### Other controls

- **CPU slider** (status bar): 100–1500 Hz in steps of 50
- **Volume slider** (status bar): 0–100 %
- **View → Display Theme**: switch the display colours

## How it works

### Project layout

```
chip8-studio/
├── CMakeLists.txt              # top-level project
├── chip8-emulator/             # emulator core: C static library, no Qt
│   ├── headers/
│   │   ├── core.h              # CHIP8 state struct, constants, status codes
│   │   ├── handlers.h          # public API
│   │   ├── instructions_registry.h
│   │   └── instructions/       # one header per instruction category
│   └── src/
│       ├── handlers.c          # init, ROM loader, fetch/decode/execute, timers, font
│       ├── instructions_registry.c   # opcode mask/pattern table
│       └── instructions/       # arithmetic, control, graphics, io, logical, memory
├── chip8-qt/                   # Qt 6 Widgets frontend
│   ├── include/ , src/
│   │   ├── MainWindow          # menus, toolbar, docks, status bar, audio
│   │   ├── EmulatorController  # owns the machine; run/pause/step/reset and timing
│   │   ├── FramebufferWidget   # 64×32 display + keyboard input
│   │   ├── RegisterModel       # table model for the register dock
│   │   └── MemoryModel         # table model for the memory dock
│   └── assets/beep.wav         # buzzer sound (compiled in via resources.qrc)
└── roms/                       # sample ROMs
```

### Architecture

```mermaid
flowchart LR
    subgraph core["chip8-emulator (C library)"]
        H["handlers.c: fetch, execute, timers, ROM loader"]
        R["instructions_registry.c: opcode table"]
        I["instructions: arithmetic, control, graphics, io, logical, memory"]
        H --> R --> I
    end
    subgraph ui["chip8-qt (Qt 6 app)"]
        W["MainWindow"]
        C["EmulatorController"]
        F["FramebufferWidget"]
        M["Register and Memory models"]
        W --> C
        F --> C
        M --> C
    end
    C --> H
```

**Core.** Instruction decoding is table-driven: each entry in the registry pairs a bit `mask` and `pattern` with a handler function, and `chip8_step()` fetches an opcode and runs the first entry that matches. Handlers receive a `next_pc` pointer, so jumps, calls and skips simply change where execution continues. Instructions are grouped by category into separate source files, which keeps each one short and easy to find.

**Frontend.** `EmulatorController` owns the machine state and a 16 ms `QTimer`. On every tick it converts elapsed wall-clock time into an instruction budget (at the selected CPU speed) and a 60 Hz timer budget, runs the core, and emits `machineStateChanged`. The display, the register and memory tables, the status bar and the buzzer all update from that one signal. The widgets only ever see a `const` view of the machine.

### Using the core in your own project

The emulator library has no dependencies beyond the C standard library and can be linked into any project (the headers have `extern "C"` guards for C++):

```c
#include "handlers.h"

CHIP8 chip8;
chip8_init(&chip8);                         // clears state, installs the font, PC = 0x200

if (!chip8_load_rom(&chip8, "roms/Pong.ch8"))
    return 1;

for (;;) {
    // Call about 500-700 times per second
    CHIP8_STATUS status = chip8_step(&chip8);
    if (status != CHIP8_OK && status != CHIP8_WAITING_FOR_KEY) {
        // CHIP8_INVALID_OPCODE, CHIP8_STACK_OVERFLOW, CHIP8_STACK_UNDERFLOW, CHIP8_MEMORY_ERROR
        break;
    }

    // Call exactly 60 times per second
    chip8_tick_timers(&chip8);

    // Feed input with chip8_set_key(&chip8, key /* 0x0-0xF */, pressed);
    // Draw chip8.display: 64x32 bytes, 0 = off, 1 = on
    // Beep while chip8.sound_timer > 0
}
```

`CHIP8_WAITING_FOR_KEY` is not an error: it means the program is blocked on `Fx0A` and the PC has not advanced.

## Emulation notes

CHIP-8 interpreters differ in a handful of well-known details, and some ROMs depend on them. This is what CHIP-8 Studio does:

| Area | Behaviour |
| ---- | --------- |
| Memory | 4 KB. Programs load at `0x200` (max 3584 bytes); the built-in font lives at `0x050`–`0x09F` |
| Display | 64×32, monochrome, XOR drawing. `VF` is set to 1 on pixel collision |
| Sprite edges | Sprites **wrap** around the screen edges rather than being clipped |
| `8xy6` / `8xyE` (shifts) | Shift the value of **VY** into VX (original COSMAC VIP behaviour) |
| `Fx55` / `Fx65` (store/load) | Increment `I` by `x + 1` afterwards (original COSMAC VIP behaviour) |
| `Bnnn` (jump) | Jumps to `nnn + V0` |
| `8xy1` / `8xy2` / `8xy3` | Leave `VF` unchanged |
| `Fx1E` | Does not touch `VF` |
| `Fx0A` (wait for key) | Completes as soon as any key is held; does not wait for release |
| Stack | Strictly 16 levels. Overflow and underflow are reported as errors |
| Errors | Invalid opcodes and out-of-range memory access stop execution with a dialog; press **Reset** to reload the ROM |

## Included ROMs

The `roms/` folder contains a few community-made programs for trying out the emulator: `Pong.ch8`, `RPS.ch8` (rock-paper-scissors), `br8kout.ch8` (a Breakout-style game) and `flightrunner.ch8`. They are not part of this project's source code and remain the property of their respective authors.

You can find many more at the [CHIP-8 Archive](https://github.com/JohnEarnest/chip8Archive).

## Known limitations

- **Original CHIP-8 only.** SUPER-CHIP and XO-CHIP extensions (128×64 mode, scrolling, extra opcodes) are not implemented. The file dialog lists `*.sc8`, but SUPER-CHIP programs will not run correctly.
- **Fixed quirks.** The behaviours in the table above can't be switched at runtime, so ROMs written for other interpreters may misbehave.
- **Strict stack limit.** `flightrunner.ch8` restarts the game after a game-over with a subroutine call that never returns, using up three stack slots each time. After about five game-overs the 16-level stack overflows and you get an execution error. Other interpreters that ignore stack overflow carry on silently.
- **Basic debugging only.** There are no breakpoints, disassembly view, memory editing or save states yet.
- **Unseeded randomness.** `Cxnn` uses the C library's `rand()` without seeding it, so a ROM sees the same random sequence on every launch.
- **No automated tests yet.** The [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite) is a good way to check an emulator's correctness.

## Further reading

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM): the classic instruction-set reference
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) by Tobias V. Langhoff: includes a thorough discussion of the quirks mentioned above
