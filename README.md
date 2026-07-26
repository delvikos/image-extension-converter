# Image Extension Converter / imgexc

Console utility for batch changing the extension (and/or format) of image files in a specified directory. Quickly convert all graphics to a single type, e.g., turn all `.jpg` into `.png`, or simply rename extensions without re-encoding. Supports recursive traversal of subdirectories.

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
| `-i, --in`			 | Path to the input directory (required). |
| `-o, --out`			 | Path to the output directory (optional). If omitted, files are changed in place. |
| `-r, --remove`		 | Remove source file. |
| `-h, --help`           | Show help message. |

### Examples

```bash
imgexc -i ./image.png -o . -e png 
imgexc -i ./*.jpg -o . -e png 
```

## Contributions & Support

If you find a bug or have a feature request, please open an Issue or submit a Pull Request in the project repository. Any contributions are welcome!