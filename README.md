# Raspberry Pi Pico project framework

Build the same C or C++ project for the Pico (RP2040, Cortex-M0+) or Pico 2
(RP2350, Cortex-M33). Each project selects its own board in `CMakeLists.txt`.

## Setup

Install Git, Bash, CMake 3.13 or newer, Make or Ninja, Python 3, a native C/C++
compiler, and the Arm GNU Toolchain with newlib. Put `arm-none-eabi-gcc` and
`arm-none-eabi-g++` on `PATH`, or set `PICO_TOOLCHAIN_PATH` to the toolchain
directory containing `bin`. Both boards work with Arm GNU 12.3.Rel1.

From the framework root:

```bash
git submodule update --init --recursive
source ./export.sh
```

The recursive checkout includes TinyUSB, the RP2350 FreeRTOS port, and the
event loop's dependencies. No kernel patch is needed. The SDK can download and
build `picotool` on the first build if it isn't installed.

Source `export.sh` in each new Bash session. It resolves paths relative to the
script, so you can also source it from outside the framework.

## Create a project

```bash
pico-new sensor --template freertos
cd projects/sensor
```

| Template | Source | Behavior |
| --- | --- | --- |
| `bare` (default) | [example](projects/example) | Print a USB serial message every second. |
| `freertos` | [example_freertos](projects/example_freertos) | Print once per second from a FreeRTOS task. |
| `tev` | [example_tev](projects/example_tev) | Send a falling edge on GP2 to the event loop and print over USB. |

`pico-new` creates a sibling of the examples without copying build or editor
files. It never overwrites a project. The SDK import and TEV dependency are
relative links, so keep projects under `projects/`. New projects are ignored by
the framework's Git repository. The folder name becomes the firmware name.

## Build

Before the first build, choose the board near the top of your project's
`CMakeLists.txt`. Leave `pico` for RP2040 or change it to `pico2` for RP2350:

```cmake
set(PICO_BOARD pico CACHE STRING "Target board: pico (RP2040) or pico2 (RP2350)")
```

Run from the project directory:

```bash
cmake -S . -B build
cmake --build build --parallel
```

Use `build/sensor.elf` for debugging or copy `build/sensor.uf2` to the board's
BOOTSEL drive. For the TEV example, briefly connect GP2 to GND to trigger a
message. The input uses the internal pull-up.

CMake caches the board and toolchain. If you change boards, use a fresh build
directory. For an occasional override without editing the project, configure
with `cmake -S . -B build/pico2 -DPICO_BOARD=pico2`.

## Dependencies

The framework pins Pico SDK `2.3.1`, Pico Examples and Pico Extras `sdk-2.3.1`,
FreeRTOS-Kernel `V11.3.3`, and TEV `v1.2.0`. The `freertos` target uses the
upstream port selected by the SDK platform, one core, a 100 Hz tick, and Heap 3.

After pulling framework updates, rerun `git submodule update --init --recursive`
and configure fresh build directories. When upgrading the framework itself,
choose matching SDK, Examples and Extras release tags, update nested submodules,
and verify all three templates on both boards before recording new pins.