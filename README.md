# Log Viewer

A modern desktop log viewer built with C++23 and Qt 6.

## Features

- Native macOS desktop application
- Log file parsing
- Log level classification
- Tabular log visualization
- Custom Qt Model/View architecture
- Large file processing (in progress)
- Asynchronous file reading (planned)
- Live log monitoring (planned)

## Tech Stack

- C++23
- Qt 6 Widgets
- CMake
- Ninja
- Clang

## Requirements

- macOS
- C++23 compatible compiler
- CMake 3.25+
- Qt 6
- Ninja

## Build

```bash
cmake -S . -B build \
  -G Ninja \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"

cmake --build build
```

## Run

```bash
./build/log-viewer
```

## Project Structure

```text
log-viewer/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── app/
│   ├── core/
│   ├── io/
│   ├── models/
│   └── ui/
└── tests/
```

## License

MIT