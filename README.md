# Image Extension Converter / imgexc

Console utility for batch changing the extension (and/or format) of image files in a specified directory. Quickly convert all graphics to a single type, e.g., turn all `.jpg` into `.png`, or simply rename extensions without re-encoding. Supports recursive traversal of subdirectories.

## Features

- Recursive processing of all subfolders.
- Specify input and output directories (if no output is given, files are overwritten in place).
- Simple command‑line interface.

## Build Requirements

- C++23‑compatible compiler (GCC 7+, Clang 5+, MSVC 2019+)
- CMake 4.2 or higher

## Build Instructions

### Building with CMake

```bash
# 1. List of available presets
cmake --list-presets

# 2. Configure the project
cmake --preset {preset-name}

# 3. Build the project
cmake --build --preset {preset-name}
```
Use `-Dimgexc_build_tests=TRUE/FALSE` to configure tests building.

### Building via IDE

The project natively integrates with IDEs that support the CMake Presets specification.

- **Visual Studio** (2019/2022): both *C++ CMake tools for Windows* and *Linux Development with C++* workloads are required for cross‑platform CMake development. Open the project folder – the IDE will automatically detect the presets.
- **VS Code**: install the **CMake Tools** extension. After opening the folder, select the desired preset in the CMake panel and click "Build".

---
НЕАКТУАЛЬНО ↓

## Usage 

General syntax:

```bash
imgexc --extension <new_extension> --input <input_directory> [--output <output_directory>] [--recursive] [--convert] [--help]
```

Options:

| Argument               | Description |
|------------------------|-------------|
| `-e, --extension`      | New extension for files (e.g., `png`, `jpg`). Without a dot. |
| `-i, --input`          | Path to the input directory (required). |
| `-o, --output`         | Path to the output directory (optional). If omitted, files are changed in place. |
| `-r, --recursive`      | Process all subdirectories recursively. |
| `-c, --convert`        | Perform actual image re‑encoding (not just renaming). Requires appropriate libraries. |
| `-h, --help`           | Show help message. |

### Examples

1. **Simple extension rename in the current folder** (no recursion):

```bash
imgexc -e png -i ./images
```

All files in `./images` get the `.png` extension (e.g., `photo.jpg` → `photo.png`).

2. **Recursive extension change with saving to another folder**:

```bash
imgexc --extension webp --input ./originals --output ./converted --recursive
```

The subfolder structure in `./converted` will mirror that of `./originals`.

3. **Convert all JPEG files to PNG**:

```bash
imgexc -e png -i ./photos -o ./pngs -c
```

Files are re‑encoded to PNG format (if support is enabled).

## Contributions & Support

If you find a bug or have a feature request, please open an Issue or submit a Pull Request in the project repository. Any contributions are welcome!