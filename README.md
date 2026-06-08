# Image Extension Changer

[placeholder]

## Build Instructions

### Building with CMake

```bash
# 1. List available presets
cmake --list-presets

# 2. Configure the project (generate build files)
cmake --preset {preset-name}

# 3. Compile the project
cmake --build --preset {preset-name}
```

### Building via IDE

The project natively integrates with modern IDEs supporting the CMake Presets specification.

* **Visual Studio / CLion**: Automatically detects `CMakePresets.json` at the root. Select the target preset from the active configuration dropdown and trigger the **Build** target.
* **VS Code**: Requires the **CMake Tools** extension.
