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

## Usage 

General syntax:

```bash
imgexc --extension <new extension> --in <input files> --out <output directory>
```

Options:

| Argument               | Description |
|------------------------|-------------|
| `-h, --help`           | Print help message. |
| `-v, --version`        | Print version. |
| `-i, --in`			 | Select images to convert. |
| `-o, --out`			 | Folder to store converted images. |
| `-e, --extension`      | New extension for files (e.g., `png`, `jpg`). |
| `-r, --remove`		 | Remove source files. |
| `--remove-yes`         | Always agree with file removing. |
| `--replace-yes`        | Always replace the same filepaths. |
| `--replace-no`         | Never replace the same filepaths. |

### Supported extensions

| Extension | Support |
|-----------|---------|
| JPG/JPEG  | RW	  |
| PNG		| RW	  |
| TGA		| RW	  |
| BMP		| RW	  |
| PSD		| R		  |
| GIF		| R		  |
| PIC		| R		  |
| PNM		| R		  |
| WEBP		| R		  |

### Examples

```bash
imgexc -i ./image.png -o . -e jpg 
imgexc -i ./*.jpg -o . -e png 
imgexc -i './folder name/file.jpg' -o './out/' -e png 
```

## Contributions & Support

If you find a bug or have a feature request, please open an Issue or submit a Pull Request in the project repository. Any contributions are welcome!