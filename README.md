# Pebble Watch Faces

A collection of Pebble watch faces. Each subdirectory is an independent Pebble project.

## Prerequisites

- [Pebble SDK](https://github.com/pebble-dev/rebble-tools) (community-maintained `rebble` / `pebble` toolchain)
- Python (for the build tooling)

## Quick start

```bash
# create a new watch face
pebble new-project my-face
cd my-face

# build and preview in the emulator
pebble build
pebble install --emulator basalt
```

## Projects

- **[elk](elk/)** — *Welcome to Elk* art as the background; the white sign shows the time + full day name in **Space Grotesk** (Bold 38 / Medium 22), basalt. UUID assigned by CloudPebble on import. Source art is copyrighted (Triple Topping) — personal use only, do not redistribute the `.pbw`.
